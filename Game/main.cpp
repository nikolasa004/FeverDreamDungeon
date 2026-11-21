#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <cmath>

#include "Game.h"

void drawRect(float x, float y, float rectWidth, float rectHeight, float roomWidth, float roomHeight, GLint offsetLocation, GLint scaleLocation, GLint colorLocation, float r, float g, float b)
{
	float scaleX = (2 / roomWidth) * rectWidth;
	float scaleY = (2 / roomHeight) * rectHeight;

	float offsetX = -1.0f + (2 / roomWidth) * x;
	float offsetY = 1.0f - (2 / roomHeight) * (y + rectHeight);

	glUniform2f(scaleLocation, scaleX, scaleY);
	glUniform2f(offsetLocation, offsetX, offsetY);
	glUniform3f(colorLocation, r, g, b);

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

std::string readShaderFile(std::string fileName)
{
	std::ifstream file(fileName);

	if (!file.is_open())
	{
		std::cerr << "Error opening the shader file!";
		return "";
	}

	std::stringstream buffer;
	buffer << file.rdbuf();

	return buffer.str();
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}
}

GLuint uploadTexture(const Image& image)
{
	GLuint texture;

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, image.width, image.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image.pixels.data());

	glBindTexture(GL_TEXTURE_2D, 0);

	return texture;
}

int main()
{
	if (!glfwInit())
	{
		std::cerr << "GLFW initialization failed!" << std::endl;
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(monitor);
	GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Fever dream dungeon", monitor, nullptr);

	if (!window)
	{
		std::cerr << "Window initialization failed!" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	glewExperimental = GL_TRUE;
	GLenum result = glewInit();
	if (result != GLEW_OK)
	{
		std::cerr << "GLEW initialzation failed!" << std::endl;
		std::cerr << glewGetErrorString(result) << std::endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

	std::cout << glGetString(GL_VERSION) << std::endl;

	glfwSetKeyCallback(window, keyboardCallback);

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	std::string vertexCode = readShaderFile("basic.vert").c_str();
	std::string fragmentCode = readShaderFile("basic.frag").c_str();

	const char* vertexSource = vertexCode.c_str();
	const char* fragmentSource = fragmentCode.c_str();

	glShaderSource(vertexShader, 1, &vertexSource, nullptr);
	glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);

	glCompileShader(vertexShader);
	GLint success;
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetShaderInfoLog(vertexShader, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}
	glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetShaderInfoLog(fragmentShader, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}

	GLuint shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);

	glLinkProgram(shaderProgram);

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetProgramInfoLog(shaderProgram, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	GLint offsetLocation = glGetUniformLocation(shaderProgram, "uOffset");
	GLint scaleLocation = glGetUniformLocation(shaderProgram, "uScale");
	GLint colorLocation = glGetUniformLocation(shaderProgram, "uColor");
	GLint textureLocation = glGetUniformLocation(shaderProgram, "uTex");
	GLint useTextureLocation = glGetUniformLocation(shaderProgram, "uUseTexture");

	float roomWidth=32;
	float roomHeight=18;
	Game game(roomWidth, roomHeight);
	game.PrintRoom();

	float vertices[] =
	{
		0.0, 0.0,	0.0f, 1.0f,
		1.0, 0.0,	1.0f, 1.0f,
		1.0, 1.0,	1.0f, 0.0f,
		0.0, 1.0,	0.0f, 0.0f
	};

	unsigned int indices[] =
	{
		0, 1, 2,
		2, 3, 0
	};

	GLuint VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2*sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);

	GLuint floorTexture = uploadTexture(game.getFloorTexture());
	GLuint doorTexture = uploadTexture(game.getDoorTexture());
	std::vector<GLuint> wallTextures;
	for (size_t i = 0; i < game.getWalls().size(); i++)
	{
		wallTextures.push_back(uploadTexture(game.getWallTextures()[i]));
	}

	glClearColor(0.3f, 0.0f, 0.0f, 1.0f);
	glfwSwapInterval(1);
	double lastTime = glfwGetTime();
	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();

		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);

		glUniform1i(textureLocation, 0);
		glActiveTexture(GL_TEXTURE0);
		glUniform1i(useTextureLocation, 1);

		glBindTexture(GL_TEXTURE_2D, floorTexture);
		drawRect(0, 0, roomWidth, roomHeight, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.5f, 0.5f, 0.5f);

		glBindTexture(GL_TEXTURE_2D, doorTexture);
		drawRect(game.getEntranceDoor().getX(), game.getEntranceDoor().getY(), 1, 1, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 1.0f, 0.0f, 0.0f);

		for (size_t i = 0; i < game.getWalls().size(); ++i)
		{
			Wall& wall = game.getWalls()[i];
			float width, height;
			if (wall.getWallType() == WallType::Horizontal)
			{
				height = 1;
				width = wall.getEndTile().getX() - wall.getStartTile().getX() + 1;
			}
			else
			{
				height = wall.getEndTile().getY() - wall.getStartTile().getY() + 1;
				width = 1;
			}
			glBindTexture(GL_TEXTURE_2D, wallTextures[i]);
			drawRect(wall.getStartTile().getX(), wall.getStartTile().getY(), width, height, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.25f, 0.25f, 0.25f);
		}

		glUniform1i(useTextureLocation, 0);
		drawRect(game.getPlayer().getX()-game.getPlayer().getSize()/2, game.getPlayer().getY() - game.getPlayer().getSize() / 2, game.getPlayer().getSize(), game.getPlayer().getSize(), roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.0f, 0.0f, 1.0f);

		float dx = 0.0f;
		float dy = 0.0f;
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		{
			dy -= 1.0f;
		}
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		{
			dy += 1.0f;
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		{
			dx -= 1.0f;
		}
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		{
			dx += 1.0f;
		}

		float speed=4.0f;
		if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		{
			speed *= 1.5f;
		}
		game.setSpeed(speed);

		float length = std::sqrt(dx * dx + dy * dy);
		if (length > 0.0f)
		{
			dx /= length;
			dy /= length;
		}

		double currentTime = glfwGetTime();
		float deltaTime = static_cast<float>(currentTime - lastTime);
		lastTime = currentTime;

		float newX = game.getPlayer().getX() + dx * game.getPlayer().getSpeed() * deltaTime;
		float newY = game.getPlayer().getY() + dy * game.getPlayer().getSpeed() * deltaTime;
		bool exited = game.PlayerCollision(newX, newY);
		if (exited)
		{
			glDeleteTextures(1, &floorTexture);
			glDeleteTextures(1, &doorTexture);

			glDeleteTextures(static_cast<GLsizei>(wallTextures.size()), wallTextures.data());

			floorTexture = uploadTexture(game.getFloorTexture());
			doorTexture = uploadTexture(game.getDoorTexture());
			wallTextures.clear();
			for (size_t i = 0; i < game.getWalls().size(); i++)
			{
				wallTextures.push_back(uploadTexture(game.getWallTextures()[i]));
			}
		}
		else
		{
			game.getPlayer().Move(newX, newY);
		}

		glfwSwapBuffers(window);
	}

	glDeleteTextures(1, &floorTexture);
	glDeleteTextures(1, &doorTexture);
	glDeleteTextures(static_cast<GLsizei>(wallTextures.size()), wallTextures.data());
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(shaderProgram);
	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}