#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <cmath>
#include <array>

#include "Game.h"
#include "AudioSystem.h"
#include "AudioSource.h"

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

void drawPixelText(const std::string& text, float centerX, float y, float pixelSize, float roomWidth, float roomHeight, GLint offsetLocation, GLint scaleLocation, GLint colorLocation)
{
	static const std::unordered_map<char, std::array<const char*, 7>> font = {
		{ 'A',{ "01110","10001","10001","11111","10001","10001","10001" } },
		{ 'D',{ "11110","10001","10001","10001","10001","10001","11110" } },
		{ 'E',{ "11111","10000","10000","11110","10000","10000","11111" } },
		{ 'G',{ "01111","10000","10000","10111","10001","10001","01111" } },
		{ 'I',{ "11111","00100","00100","00100","00100","00100","11111" } },
		{ 'L',{ "10000","10000","10000","10000","10000","10000","11111" } },
		{ 'M',{ "10001","11011","10101","10101","10001","10001","10001" } },
		{ 'N',{ "10001","11001","10101","10011","10001","10001","10001" } },
		{ 'O',{ "01110","10001","10001","10001","10001","10001","01110" } },
		{ 'R',{ "11110","10001","10001","11110","10100","10010","10001" } },
		{ 'U',{ "10001","10001","10001","10001","10001","10001","01110" } },
		{ 'V',{ "10001","10001","10001","10001","10001","01010","00100" } },
		{ 'Y',{ "10001","10001","01010","00100","00100","00100","00100" } },

		{ '0',{ "01110","10001","10011","10101","11001","10001","01110" } },
		{ '1',{ "00100","01100","00100","00100","00100","00100","01110" } },
		{ '2',{ "01110","10001","00001","00010","00100","01000","11111" } },
		{ '3',{ "11110","00001","00001","01110","00001","00001","11110" } },
		{ '4',{ "00010","00110","01010","10010","11111","00010","00010" } },
		{ '5',{ "11111","10000","10000","11110","00001","00001","11110" } },
		{ '6',{ "01110","10000","10000","11110","10001","10001","01110" } },
		{ '7',{ "11111","00001","00010","00100","01000","01000","01000" } },
		{ '8',{ "01110","10001","10001","01110","10001","10001","01110" } },
		{ '9',{ "01110","10001","10001","01111","00001","00001","01110" } }
	};

	float textWidth = (text.size() * 6 - 1) * pixelSize;
	float startX = centerX - textWidth / 2.0f;

	for (size_t i = 0; i < text.size(); ++i)
	{
		auto it = font.find(text[i]);

		if (it == font.end())
		{
			continue;
		}

		for (int row = 0; row < 7; ++row)
		{
			for (int col = 0; col < 5; ++col)
			{
				if (it->second[row][col] == '1')
				{
					drawRect(startX + (i * 6 + col) * pixelSize, y + row * pixelSize, pixelSize, pixelSize, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 1.0f, 0.0f, 0.0f);
				}
			}
		}
	}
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
	AudioSystem audio;
	AudioSource shot(audio, "resources/audio/shot.wav");
	AudioSource key(audio, "resources/audio/key.wav");
	AudioSource gate(audio, "resources/audio/gate.wav");
	AudioSource scream(audio, "resources/audio/scream.wav");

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

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glfwSetKeyCallback(window, keyboardCallback);

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	GLuint vertexShaderLight = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShaderLight = glCreateShader(GL_FRAGMENT_SHADER);

	std::string vertexCode = readShaderFile("basic.vert").c_str();
	std::string fragmentCode = readShaderFile("basic.frag").c_str();
	std::string vertexCodeLight = readShaderFile("light.vert").c_str();
	std::string fragmentCodeLight = readShaderFile("light.frag").c_str();

	const char* vertexSource = vertexCode.c_str();
	const char* fragmentSource = fragmentCode.c_str();
	const char* vertexSourceLight = vertexCodeLight.c_str();
	const char* fragmentSourceLight = fragmentCodeLight.c_str();

	glShaderSource(vertexShader, 1, &vertexSource, nullptr);
	glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
	glShaderSource(vertexShaderLight, 1, &vertexSourceLight, nullptr);
	glShaderSource(fragmentShaderLight, 1, &fragmentSourceLight, nullptr);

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
	glCompileShader(vertexShaderLight);
	glGetShaderiv(vertexShaderLight, GL_COMPILE_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetShaderInfoLog(vertexShaderLight, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}
	glCompileShader(fragmentShaderLight);
	glGetShaderiv(fragmentShaderLight, GL_COMPILE_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetShaderInfoLog(fragmentShaderLight, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}

	GLuint shaderProgram = glCreateProgram();
	GLuint shaderProgramLight = glCreateProgram();

	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glAttachShader(shaderProgramLight, vertexShaderLight);
	glAttachShader(shaderProgramLight, fragmentShaderLight);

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

	glLinkProgram(shaderProgramLight);
	glGetProgramiv(shaderProgramLight, GL_LINK_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetProgramInfoLog(shaderProgramLight, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}
	glDeleteShader(vertexShaderLight);
	glDeleteShader(fragmentShaderLight);

	GLint offsetLocation = glGetUniformLocation(shaderProgram, "uOffset");
	GLint scaleLocation = glGetUniformLocation(shaderProgram, "uScale");
	GLint colorLocation = glGetUniformLocation(shaderProgram, "uColor");
	GLint textureLocation = glGetUniformLocation(shaderProgram, "uTexture");
	GLint useTextureLocation = glGetUniformLocation(shaderProgram, "uUseTexture");
	GLint rotationLocation = glGetUniformLocation(shaderProgram, "uRotation");
	GLint roomSizeLocation = glGetUniformLocation(shaderProgram, "uRoomSize");

	GLint lightOffsetLocation = glGetUniformLocation(shaderProgramLight, "uOffset");
	GLint lightScaleLocation = glGetUniformLocation(shaderProgramLight, "uScale");
	GLint lightPlayerPosLocation = glGetUniformLocation(shaderProgramLight, "uPlayerPos");
	GLint lightRoomSizeLocation = glGetUniformLocation(shaderProgramLight, "uRoomSize");
	GLint lightInnerRadiusLocation = glGetUniformLocation(shaderProgramLight, "uInnerRadius");
	GLint lightOuterRadiusLocation = glGetUniformLocation(shaderProgramLight, "uOuterRadius");
	GLint lightTimeLocation = glGetUniformLocation(shaderProgramLight, "uTime");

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
	std::array<std::array<GLuint, 5>, 5> playerTextures{};
	AnimationState states[] = { AnimationState::Idle, AnimationState::Walk, AnimationState::Run, AnimationState::Grab, AnimationState::Attack };
	for (int i = 0; i < 5; ++i)
	{
		for (int j = 0; j < 5; ++j)
		{
			playerTextures[i][j] = uploadTexture(game.getPlayerFrame(states[i], j));
		}
	}
	std::array<GLuint, 24> keyTextures{};
	for (size_t i = 0; i < 24; ++i)
	{
		keyTextures[i] = uploadTexture(game.getKeyFrame(i));
	}
	std::array<std::array<GLuint, 5>, 5> exitDoorTextures{};
	AnimationState exitDoorStates[] = { AnimationState::Idle, AnimationState::Run, AnimationState::Grab };
	for (AnimationState state : exitDoorStates)
	{
		for (int j = 0; j < 5; ++j)
		{
			exitDoorTextures[static_cast<int>(state)][j] = uploadTexture(game.getExitDoorFrame(state, j));
		}
	}
	std::array<std::vector<GLuint>, 6> enemyTextures{};
	std::array<int, 6> enemyFrameCounts = std::array<int, 6>{ 1, 16, 10, 16, 16, 14};
	AnimationState enemyStates[] = { AnimationState::Idle, AnimationState::Walk, AnimationState::Run, AnimationState::Grab, AnimationState::Attack, AnimationState::Death };
	for (int i = 0; i < 6; ++i)
	{
		for (int j = 0; j < enemyFrameCounts[i]; ++j)
		{
			enemyTextures[i].push_back(uploadTexture(game.getEnemyFrame(enemyStates[i], j)));
		}
	}

	glClearColor(0.3f, 0.0f, 0.0f, 1.0f);
	glfwSwapInterval(1);
	double lastTime = glfwGetTime();
	bool wasLeftPressed = false;
	float shotCooldown = 0.0f;
	const float shotInterval = 0.4f;
	float renderSize;
	bool gameOver = false;
	bool screamPlayed = false;
	double gameOverTime = 0.0;
	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();

		if (gameOver)
		{
			glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);

			if (glfwGetTime() - gameOverTime >= 2.0)
			{
				if (!screamPlayed)
				{
					scream.play();
					screamPlayed = true;
				}

				glUseProgram(shaderProgram);
				glBindVertexArray(VAO);

				glUniform2f(roomSizeLocation, roomWidth, roomHeight);
				glUniform1f(rotationLocation, 0.0f);
				glUniform1i(useTextureLocation, 0);

				drawPixelText("GAME OVER", roomWidth / 2.0f, 6.5f, 0.22f, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation);
				std::string message = "YOU DIED ON LEVEL " + std::to_string(game.getLevel() + 1);
				drawPixelText(message, roomWidth / 2.0f, 10.0f, 0.12f, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation);
			}

			glfwSwapBuffers(window);
			continue;
		}

		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);

		glUniform2f(roomSizeLocation, roomWidth, roomHeight);
		glUniform1f(rotationLocation, 0.0f);

		glUniform1i(textureLocation, 0);
		glActiveTexture(GL_TEXTURE0);
		glUniform1i(useTextureLocation, 1);

		double currentTime = glfwGetTime();
		float deltaTime = static_cast<float>(currentTime - lastTime);
		lastTime = currentTime;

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

		float speed = 4.0f;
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

		bool collectedKey = false;
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		{
			if (!game.keyCollected())
			{
				if (game.CollectKey())
				{
					dx = 0;
					dy = 0;
					collectedKey = true;

					key.play();
					gate.play();
				}
			}
		}
		if (game.getPlayer().getAnimator().getState() == AnimationState::Grab || game.getPlayer().getAnimator().getState() == AnimationState::Attack)
		{
			dx = 0;
			dy = 0;
		}

		shotCooldown -= deltaTime;
		bool leftPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
		bool newClick = leftPressed && !wasLeftPressed;
		wasLeftPressed = leftPressed;
		bool justShot = false;
		if (newClick && shotCooldown <= 0.0f)
		{
			if (game.getPlayer().getAnimator().getState() != AnimationState::Grab && game.getPlayer().getAnimator().getState() != AnimationState::Attack)
			{
				game.Shoot();
				shot.play();

				shotCooldown = shotInterval;
				justShot = true;
			}
		}

		float newX = game.getPlayer().getX() + dx * game.getPlayer().getSpeed() * deltaTime;
		float newY = game.getPlayer().getY() + dy * game.getPlayer().getSpeed() * deltaTime;
		bool exited = game.PlayerCollision(newX, newY);
		if (exited)
		{
			glDeleteTextures(1, &floorTexture);
			glDeleteTextures(1, &doorTexture);
			glDeleteTextures(static_cast<GLsizei>(wallTextures.size()), wallTextures.data());
			for (auto& frames : exitDoorTextures)
			{
				glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());
			}

			floorTexture = uploadTexture(game.getFloorTexture());
			doorTexture = uploadTexture(game.getDoorTexture());
			wallTextures.clear();
			for (size_t i = 0; i < game.getWalls().size(); i++)
			{
				wallTextures.push_back(uploadTexture(game.getWallTextures()[i]));
			}
			for (AnimationState state : exitDoorStates)
			{
				for (int j = 0; j < 5; ++j)
				{
					exitDoorTextures[static_cast<int>(state)][j] = uploadTexture(game.getExitDoorFrame(state, j));
				}
			}
		}
		else
		{
			game.getPlayer().Move(newX, newY);
		}

		game.UpdateEnemies(deltaTime);
		if (game.getPlayer().getHealth() <= 0)
		{
			gameOver = true;
			gameOverTime = glfwGetTime();

			glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);

			glfwSwapBuffers(window);
			continue;
		}
		game.UpdateBullets(deltaTime);

		bool moving = (dx != 0 || dy != 0);
		if (moving)
		{
			game.getPlayer().setRotation(std::atan2(-dy, dx));
		}
		bool running = (speed == 4.0f * 1.5f);
		AnimationState state;
		AnimationState exitDoorsState;
		if (game.keyCollected())
		{
			exitDoorsState = AnimationState::Idle;
		}
		else
		{
			exitDoorsState = AnimationState::Run;
		}
		if (collectedKey)
		{
			state = AnimationState::Grab;
			exitDoorsState = AnimationState::Grab;
		}
		else if (justShot)
		{
			state = AnimationState::Attack;
		}
		else if (!moving)
		{
			state = AnimationState::Idle;
		}
		else if (running)
		{
			state = AnimationState::Run;
		}
		else
		{
			state = AnimationState::Walk;
		}

		game.getPlayer().getAnimator().update(state, deltaTime);
		game.getKey().getAnimator().update(AnimationState::Run, deltaTime);
		for (ExitDoor& exitDoor : game.getExitDoorObjects())
		{
			exitDoor.getAnimator().update(exitDoorsState, deltaTime);
		}

		glBindTexture(GL_TEXTURE_2D, floorTexture);
		drawRect(0, 0, roomWidth, roomHeight, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.5f, 0.5f, 0.5f);

		glBindTexture(GL_TEXTURE_2D, doorTexture);
		float rotation;
		if (game.getEntranceDoor().getX() == 0)
		{
			rotation = std::atan2(1, 0);
		}
		else if (game.getEntranceDoor().getX() == roomWidth - 1)
		{
			rotation = std::atan2(-1, 0);
		}
		else if (game.getEntranceDoor().getY() == 0)
		{
			rotation = std::atan2(0, 1);
		}
		else
		{
			rotation = std::atan2(0, -1);
		}
		glUniform1f(rotationLocation, rotation);
		drawRect(game.getEntranceDoor().getX(), game.getEntranceDoor().getY(), 1, 1, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 1.0f, 0.0f, 0.0f);
		glUniform1f(rotationLocation, 0.0f);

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

		if (!game.keyCollected())
		{
			GLuint keyTexture = keyTextures[game.getKey().getAnimator().getCurrentFrame()];
			glBindTexture(GL_TEXTURE_2D, keyTexture);
			glUniform1f(rotationLocation, 0.0f);
			renderSize = 0.5f;
			drawRect(game.getKey().getX() + renderSize / 2, game.getKey().getY(), renderSize, renderSize, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.0f, 0.0f, 1.0f);
		}

		for (ExitDoor& exitDoor : game.getExitDoorObjects())
		{
			GLuint exitDoorTexture = exitDoorTextures[static_cast<int>(exitDoor.getAnimator().getState())][exitDoor.getAnimator().getCurrentFrame()];
			glBindTexture(GL_TEXTURE_2D, exitDoorTexture);
			glUniform1f(rotationLocation, exitDoor.getRotation());
			drawRect(exitDoor.getX(), exitDoor.getY(), 1, 1, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 1.0f, 0.0f, 0.0f);
		}

		for (Enemy& enemy : game.getEnemies())
		{
			GLuint enemyTexture = enemyTextures[static_cast<int>(enemy.getAnimator().getState())][enemy.getAnimator().getCurrentFrame()];
			glBindTexture(GL_TEXTURE_2D, enemyTexture);
			glUniform1f(rotationLocation, enemy.getRotation());
			float renderSize = 2.0f;
			drawRect(enemy.getX() - renderSize / 2, enemy.getY() - renderSize / 2, renderSize, renderSize, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.0f, 0.0f, 1.0f);
		}

		GLuint playerTexture = playerTextures[static_cast<int>(game.getPlayer().getAnimator().getState())][game.getPlayer().getAnimator().getCurrentFrame()];
		glBindTexture(GL_TEXTURE_2D, playerTexture);
		glUniform1f(rotationLocation, game.getPlayer().getRotation());
		renderSize = 1.2f;
		drawRect(game.getPlayer().getX() - renderSize / 2, game.getPlayer().getY() - renderSize / 2, renderSize, renderSize, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 0.0f, 0.0f, 1.0f);

		glUniform1i(useTextureLocation, 0);
		for (const Bullet& bullet : game.getBullets())
		{
			float angle = std::atan2(-bullet.dy, bullet.dx);
			glUniform1f(rotationLocation, angle);
			drawRect(bullet.x - 0.15f, bullet.y - 0.04f, 0.30f, 0.08f, roomWidth, roomHeight, offsetLocation, scaleLocation, colorLocation, 1.0f, 0.85f, 0.2f);
		}

		glUniform1f(rotationLocation, 0.0f);

		glUseProgram(shaderProgramLight);
		glBindVertexArray(VAO);

		glUniform2f(lightOffsetLocation, -1.0f, -1.0f);
		glUniform2f(lightScaleLocation, 2.0f, 2.0f);

		glUniform2f(lightPlayerPosLocation, game.getPlayer().getX(), game.getPlayer().getY());
		glUniform2f(lightRoomSizeLocation, roomWidth, roomHeight);
		glUniform1f(lightInnerRadiusLocation, 2.5f);
		glUniform1f(lightOuterRadiusLocation, 6.0f);
		glUniform1f(lightTimeLocation, static_cast<float>(glfwGetTime()));

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

		for (AudioEvent event : game.getAudioEvents())
		{
			switch (event)
			{
			case AudioEvent::EnemyHit:
				audio.playOneShot("resources/audio/enemy_hit.wav");
				break;

			case AudioEvent::WallHit:
				audio.playOneShot("resources/audio/wall_hit.wav");
				break;

			case AudioEvent::EnemyAlert:
				audio.playOneShot("resources/audio/enemy_alert.wav");
				break;

			case AudioEvent::EnemySwing:
				audio.playOneShot("resources/audio/enemy_swing.wav");
				break;

			case AudioEvent::PlayerHit:
				audio.playOneShot("resources/audio/player_hit.wav");
				break;

			case AudioEvent::EnemyDeath:
				audio.playOneShot("resources/audio/enemy_death.wav");
				break;
			}
		}

		game.clearAudioEvents();

		glfwSwapBuffers(window);
	}

	glDeleteTextures(1, &floorTexture);
	glDeleteTextures(1, &doorTexture);
	glDeleteTextures(static_cast<GLsizei>(wallTextures.size()), wallTextures.data());
	for (auto& frames : playerTextures)
	{
		glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());
	}
	for (auto& frames : enemyTextures)
	{
		glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());
	}
	for (auto& frames : exitDoorTextures)
	{
		glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());
	}
	glDeleteTextures(static_cast<GLsizei>(keyTextures.size()), keyTextures.data());
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(shaderProgram);
	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}