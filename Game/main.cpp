#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <cmath>
#include <array>
#include <algorithm>
#include <filesystem>
#include <random>

#include "Game.h"
#include "AudioSystem.h"
#include "AudioSource.h"
#include "Model3D.h"
#include "DimensionTransitionEffect.h"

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

GLuint uploadRepeatingTexture(const Image& image)
{
	GLuint texture = uploadTexture(image);

	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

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
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);

	DimensionTransitionEffect dimensionEffect;
	dimensionEffect.init(width, height);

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

	GLuint vertexShader3D = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShader3D = glCreateShader(GL_FRAGMENT_SHADER);

	std::string vertexCode3D = readShaderFile("basic3d.vert");
	const char* vertexSource3D = vertexCode3D.c_str();
	std::string fragmentCode3D = readShaderFile("basic3d.frag");
	const char* fragmentSource3D = fragmentCode3D.c_str();

	glShaderSource(vertexShader3D, 1, &vertexSource3D, nullptr);
	glCompileShader(vertexShader3D);
	glGetShaderiv(vertexShader3D, GL_COMPILE_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetShaderInfoLog(vertexShader3D, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}

	glShaderSource(fragmentShader3D, 1, &fragmentSource3D, nullptr);
	glCompileShader(fragmentShader3D);
	glGetShaderiv(fragmentShader3D, GL_COMPILE_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetShaderInfoLog(fragmentShader3D, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}
	GLuint shaderProgram3D = glCreateProgram();

	glAttachShader(shaderProgram3D, vertexShader3D);
	glAttachShader(shaderProgram3D, fragmentShader3D);
	glLinkProgram(shaderProgram3D);
	glGetProgramiv(shaderProgram3D, GL_LINK_STATUS, &success);
	if (success == GL_FALSE)
	{
		char infoLog[1024];
		glGetProgramInfoLog(shaderProgram3D, 1024, nullptr, infoLog);
		std::cerr << infoLog << std::endl;
	}

	glDeleteShader(vertexShader3D);
	glDeleteShader(fragmentShader3D);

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
	GLint damageFlashLocation = glGetUniformLocation(shaderProgramLight, "uDamageFlash");
	GLint damageOnlyLocation = glGetUniformLocation(shaderProgramLight, "uDamageOnly");

	GLint model3DLoc = glGetUniformLocation(shaderProgram3D, "uM");
	GLint view3DLoc = glGetUniformLocation(shaderProgram3D, "uV");
	GLint projection3DLoc = glGetUniformLocation(shaderProgram3D, "uP");
	GLint texture3DLoc = glGetUniformLocation(shaderProgram3D, "uTexture");
	GLint useTexture3DLoc = glGetUniformLocation(shaderProgram3D, "uUseTexture");
	GLint lightCameraPosLoc = glGetUniformLocation(shaderProgram3D, "uCameraPos");
	GLint innerRadius3DLoc = glGetUniformLocation(shaderProgram3D, "uInnerRadius");
	GLint outerRadius3DLoc = glGetUniformLocation(shaderProgram3D, "uOuterRadius");
	GLint lightFactor3DLoc = glGetUniformLocation(shaderProgram3D, "uLightFactor");
	GLint time3DLoc = glGetUniformLocation(shaderProgram3D, "uTime");
	GLint color3DLoc = glGetUniformLocation(shaderProgram3D, "uColor");

	float roomWidth=32;
	float roomHeight=18;
	Game game(roomWidth, roomHeight);
	game.PrintRoom();

	// 2d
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

	// 3d

	float floorVertices[] =
	{
		0.0f,       0.0f, 0.0f,         0.0f, 0.0f,
		roomWidth,  0.0f, 0.0f,         1.0f, 0.0f,
		roomWidth,  0.0f, roomHeight,   1.0f, 1.0f,
		0.0f,       0.0f, roomHeight,   0.0f, 1.0f
	};

	unsigned int floorIndices[] =
	{
		0, 2, 1,
		0, 3, 2
	};

	GLuint floorVAO, floorVBO, floorEBO;
	glGenVertexArrays(1, &floorVAO);
	glGenBuffers(1, &floorVBO);
	glGenBuffers(1, &floorEBO);

	glBindVertexArray(floorVAO);
	glBindBuffer(GL_ARRAY_BUFFER, floorVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(floorVertices), floorVertices, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, floorEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(floorIndices), floorIndices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);

	GLuint wallVAO, wallVBO, wallEBO;

	unsigned int wallIndices[] =
	{
		0, 1, 2,
		0, 2, 3
	};

	glGenVertexArrays(1, &wallVAO);
	glGenBuffers(1, &wallVBO);
	glGenBuffers(1, &wallEBO);

	glBindVertexArray(wallVAO);
	glBindBuffer(GL_ARRAY_BUFFER, wallVBO);
	glBufferData(GL_ARRAY_BUFFER, 4 * 5 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, wallEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(wallIndices), wallIndices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);

	auto draw3DQuad = [&](const std::array<float, 20>& vertices, GLuint texture)
	{
		glBindVertexArray(wallVAO);
		glBindBuffer(GL_ARRAY_BUFFER, wallVBO);

		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());

		glBindTexture(GL_TEXTURE_2D, texture);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
	};


	auto makeVerticalQuad = [](const glm::vec3& a, const glm::vec3& b, float bottom, float top, float uMax, float vBottom)
	{
		return std::array<float, 20>
		{
			a.x, bottom, a.z, 0.0f, vBottom,
			b.x, bottom, b.z, uMax, vBottom,
			b.x, top, b.z, uMax, 0.0f,
			a.x, top, a.z, 0.0f, 0.0f
		};
	};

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
	std::array<std::vector<GLuint>, 6> enemyTextures3D{};
	const std::array<int, 6> enemyFrameCounts3D = {0, 0, 10, 16, 16, 14};
	for (int i = 2; i < 6; ++i)
	{
		AnimationState state = static_cast<AnimationState>(i);
		for (int j = 0; j < enemyFrameCounts3D[i]; ++j)
		{
			const Image& frame = game.getEnemyFrame3D(state, j);
			enemyTextures3D[i].push_back(uploadTexture(frame));
		}
	}

	GLuint wallTexture3D = uploadRepeatingTexture(game.get3DWallTexture());

	// gun

	Model3D gunModel;
	bool gunLoaded = gunModel.load("resources/models/glock/glock.obj");

	GLuint gunTexture = 0;
	if (gunLoaded)
	{
		std::string texturePath = "resources/models/glock/glock.png";

		Image gunImage(texturePath);
		gunTexture = uploadTexture(gunImage);
	}
	std::string muzzlePath = "resources/effects/muzzle_01.png";
	Image muzzleImage(muzzlePath);
	GLuint muzzleTexture = uploadTexture(muzzleImage);

	auto drawDoor3D = [&](int tileX, int tileY, float openingProgress)
	{
		const float doorHeight = 3.0f;
		const float wallHeight = 12.0f;

		glm::vec3 a, b;

		if (tileX == 0 || tileX == roomWidth - 1)
		{
			float x = tileX == 0 ? 0.0f : roomWidth;

			a = glm::vec3(x, 0.0f, tileY);
			b = glm::vec3(x, 0.0f, tileY + 1.0f);
		}
		else
		{
			float z = tileY == 0 ? 0.0f : roomHeight;

			a = glm::vec3(tileX, 0.0f, z);
			b = glm::vec3(tileX + 1.0f, 0.0f, z);
		}

		auto upperWall = makeVerticalQuad(a, b, doorHeight, wallHeight, 1.0f, wallHeight - doorHeight);
		draw3DQuad(upperWall, wallTexture3D);

		if (openingProgress >= 1.0f)
			return;

		float bottom = doorHeight * openingProgress;
		auto doorQuad = makeVerticalQuad(a, b, bottom, doorHeight, 1.0f, 1.0f - openingProgress);
		draw3DQuad(doorQuad, doorTexture);
	};

	auto reloadRoomTextures = [&]()
	{
		glDeleteTextures(1, &floorTexture);
		glDeleteTextures(1, &doorTexture);

		if (!wallTextures.empty())
		{
			glDeleteTextures(static_cast<GLsizei>(wallTextures.size()), wallTextures.data());
		}

		floorTexture = uploadTexture(game.getFloorTexture());
		doorTexture = uploadTexture(game.getDoorTexture());

		wallTextures.clear();
		for (size_t i = 0; i < game.getWalls().size(); ++i)
		{
			wallTextures.push_back(uploadTexture(game.getWallTextures()[i]));
		}

		for (AnimationState state : exitDoorStates)
		{
			auto& frames = exitDoorTextures[static_cast<int>(state)];

			glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());

			for (int j = 0; j < 5; ++j)
			{
				frames[j] = uploadTexture(game.getExitDoorFrame(state, j));
			}
		}

		glDeleteTextures(1, &wallTexture3D);
		wallTexture3D = uploadRepeatingTexture(game.get3DWallTexture());
	};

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
	/////////////////
	bool preview3D = false;
	/////////////////
	float cameraYaw = 0.0f;
	float cameraPitch = 0.0f;
	double lastMouseX = 0.0;
	double lastMouseY = 0.0;
	const float mouseSensitivity = 0.0025f;
	enum class RoomTransition
	{
		None,
		FadeOut,
		Black,
		FadeIn
	};
	RoomTransition roomTransition = RoomTransition::None;
	float transitionTime = 0.0f;
	float lightFactor3D = 1.0f;
	float pendingExitX = 0.0f;
	float pendingExitY = 0.0f;
	float aimBlend = 0.0f;
	float gunRecoil = 0.0f;
	float muzzleFlashTime = 0.0f;
	float damageFlash = 0.0f;
	const float damageFlashDuration = 0.85f;
	std::mt19937 gunRandom(std::random_device{}());
	std::mt19937 dimensionRandom(std::random_device{}());
	std::uniform_real_distribution<float> dimensionDelay(45.0f, 150.0f);
	float dimensionElapsed = 0.0f;
	float nextDimensionDelay = dimensionDelay(dimensionRandom);
    bool targetDimension3D = false;
    float frozenSceneTime = 0.0f;
	auto makeGunMatrix = [&]()
	{
		glm::vec3 normalPos(0.25f, -0.30f, -0.60f);
		glm::vec3 aimPos(0.0f, -0.29f, -0.69f);
		glm::vec3 position = glm::mix(normalPos, aimPos, aimBlend);

		position.y += gunRecoil * 0.12f;
		position.z += gunRecoil * 0.24f;

		glm::mat4 matrix(1.0f);
		matrix = glm::translate(matrix, position);
		matrix = glm::rotate(matrix, gunRecoil * 0.30f, glm::vec3(1.0f, 0.0f, 0.0f));
		matrix = glm::rotate(matrix, glm::radians(3.0f * aimBlend), glm::vec3(1.0f, 0.0f, 0.0f));
		matrix = glm::rotate(matrix, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		matrix = glm::scale(matrix, glm::vec3(gunModel.getScale()));
		matrix = glm::translate(matrix, -gunModel.getCenter());

		return matrix;
	};
	auto playGameAudioEvents = [&]()
	{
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

            case AudioEvent::TransitionDistortion:
                    audio.playOneShot("resources/audio/transition_distortion.wav");
                break;

            case AudioEvent::TransitionEye:
                    audio.playOneShot("resources/audio/transition_eye.wav");
                break;
			}
		}

		game.clearAudioEvents();
	};
	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();

        const double frameNow = glfwGetTime();
        const float frameDt = std::clamp(static_cast<float>(frameNow - lastTime), 0.0f, 0.05f);
        lastTime = frameNow;

		damageFlash = std::max(0.0f, damageFlash - frameDt / damageFlashDuration);

        if (!gameOver && roomTransition == RoomTransition::None)
        {
            if (game.IsDimensionTransitionActive())
            {
                const bool oldView3D = preview3D;
                game.UpdateDimensionTransition(frameDt, preview3D);

                if (oldView3D != preview3D)
                {
                    if (preview3D)
                    {
                        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                        glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
                    }
                    else
                    {
                        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
                    }
                    wasLeftPressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
                }

                if (!game.IsDimensionTransitionActive())
                {
                    dimensionElapsed = 0.0f;
                    nextDimensionDelay = dimensionDelay(dimensionRandom);
                }
            }
            else if(game.getLevel() >= 3)
            {
                dimensionElapsed += frameDt;
                if (dimensionElapsed >= nextDimensionDelay)
                {
                    targetDimension3D = !preview3D;
                    if (targetDimension3D)
                    {
                        cameraYaw = game.getPlayer().getRotation();
                        cameraPitch = 0.0f;
                        aimBlend = 0.0f;
                    }
                    frozenSceneTime = static_cast<float>(frameNow);
                    game.StartDimensionTransition(preview3D, targetDimension3D);
                }
            }
        }

        const bool dimensionActive = game.IsDimensionTransitionActive();

        const bool render3D = (dimensionActive && game.GetTransitionIrisRadius() > 0.0f) ? targetDimension3D : preview3D;

        dimensionEffect.begin(dimensionActive);

		/////////////////////////////

		if (render3D)
		{
			// camera

			double mouseX, mouseY;
			glfwGetCursorPos(window, &mouseX, &mouseY);

			float deltaMouseX = static_cast<float>(mouseX - lastMouseX);
			float deltaMouseY = static_cast<float>(mouseY - lastMouseY);

			lastMouseX = mouseX;
			lastMouseY = mouseY;

			if (roomTransition == RoomTransition::None && !dimensionActive)
			{

				cameraYaw -= deltaMouseX * mouseSensitivity;
				cameraPitch -= deltaMouseY * mouseSensitivity;

				cameraPitch = glm::clamp(cameraPitch, glm::radians(-85.0f), glm::radians(85.0f));
			}

			float deltaTime3D = frameDt;

			// gun animation

			bool aiming = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
            if (!dimensionActive)
            {
                float aimTarget = (aiming && roomTransition == RoomTransition::None) ? 1.0f : 0.0f;
                aimBlend += (aimTarget - aimBlend) * std::min(1.0f, deltaTime3D * 12.0f);
                gunRecoil = std::max(0.0f, gunRecoil - deltaTime3D * 1.7f);
                muzzleFlashTime = std::max(0.0f, muzzleFlashTime - deltaTime3D);
            }

			// exit animation

			if (roomTransition == RoomTransition::FadeOut)
			{
				transitionTime += deltaTime3D;
				float t = glm::clamp(transitionTime / 0.35f, 0.0f, 1.0f);
				lightFactor3D = 1.0f - t;

				if (t >= 1.0f)
				{
					float x = pendingExitX;
					float y = pendingExitY;

					bool exited = game.PlayerCollision(x, y);
					if (exited)
					{
						reloadRoomTextures();

						cameraYaw = game.getPlayer().getRotation();
						cameraPitch = 0.0f;
					}

					roomTransition = RoomTransition::Black;
					transitionTime = 0.0f;
					lightFactor3D = 0.0f;
				}
			}
			else if (roomTransition == RoomTransition::Black)
			{
				transitionTime += deltaTime3D;
				lightFactor3D = 0.0f;

				if (transitionTime >= 0.2f)
				{
					roomTransition = RoomTransition::FadeIn;
					transitionTime = 0.0f;
				}
			}
			else if (roomTransition == RoomTransition::FadeIn)
			{
				transitionTime += deltaTime3D;
				lightFactor3D = glm::clamp(transitionTime / 0.45f, 0.0f, 1.0f);
				if (lightFactor3D >= 1.0f)
				{
					roomTransition = RoomTransition::None;
					transitionTime = 0.0f;
				}
			}

			if (roomTransition == RoomTransition::None && !dimensionActive)
			{
				// shooting

				shotCooldown -= deltaTime3D;

				bool leftPressed3D = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

				bool newClick3D = leftPressed3D && !wasLeftPressed;
				wasLeftPressed = leftPressed3D;

				if (newClick3D && shotCooldown <= 0.0f)
				{
					float spread = aiming ? glm::radians(0.2f) : glm::radians(2.0f);
					std::uniform_real_distribution<float> distribution(-spread, spread);

					float shotYaw = cameraYaw + distribution(gunRandom);
					float shotPitch = glm::clamp(cameraPitch + distribution(gunRandom), glm::radians(-85.0f), glm::radians(85.0f));

					glm::vec3 cameraPos(game.getPlayer().getX(), 1.6f, game.getPlayer().getY());
					glm::vec3 cameraDirection(std::cos(cameraPitch) * std::cos(cameraYaw), std::sin(cameraPitch), -std::cos(cameraPitch) * std::sin(cameraYaw));
					glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraDirection, glm::vec3(0.0f, 1.0f, 0.0f));

					glm::vec3 muzzleCamera = glm::vec3(makeGunMatrix() * glm::vec4(1.913f, 1.04f, 0.0f, 1.0f));
					glm::vec3 muzzleWorld = glm::vec3(glm::inverse(view) * glm::vec4(muzzleCamera, 1.0f));

					glm::vec3 aimDirection(std::cos(shotPitch) * std::cos(shotYaw), std::sin(shotPitch), -std::cos(shotPitch) * std::sin(shotYaw));
					glm::vec3 target = cameraPos + aimDirection * 18.0f;
					glm::vec3 bulletDirection = glm::normalize(target - muzzleWorld);

					game.Shoot3D(muzzleWorld, bulletDirection);
					shot.play();

					shotCooldown = shotInterval;
					gunRecoil = 0.13f;
					muzzleFlashTime = 0.07f;
				}

				game.UpdateBullets(deltaTime3D);

				// key

				bool justCollectedKey3D = false;
				if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
				{
					if (!game.keyCollected() && game.CollectKey())
					{
						justCollectedKey3D = true;
						key.play();
						gate.play();
					}
				}

				game.getKey().getAnimator().update(AnimationState::Run, deltaTime3D);

				for (ExitDoor& door : game.getExitDoorObjects())
				{
					AnimationState state;
					if (justCollectedKey3D)
						state = AnimationState::Grab;
					else if (game.keyCollected())
						state = AnimationState::Idle;
					else
						state = AnimationState::Run;

					door.getAnimator().update(state, deltaTime3D);
				}

				// movement

				glm::vec3 forward(std::cos(cameraYaw), 0.0f, -std::sin(cameraYaw));
				glm::vec3 right = glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f));

				glm::vec3 movement(0.0f);

				if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
					movement += forward;

				if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
					movement -= forward;

				if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
					movement += right;

				if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
					movement -= right;

				if (glm::length(movement) > 0.0f)
				{
					movement = glm::normalize(movement);
				}

				float speed = 4.0f;
				if (aiming)
				{
					speed = 2.2f;
				}
				else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
				{
					speed = 6.0f;
				}

				if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_W) != GLFW_PRESS)
				{
					speed *= 0.8f;
				}

				float newX = game.getPlayer().getX() + movement.x * speed * deltaTime3D;
				float newY = game.getPlayer().getY() + movement.z * speed * deltaTime3D;

				game.getPlayer().setRotation(cameraYaw);

				// check if exited

				float halfSize = game.getPlayer().getSize() / 2.0f;
				bool crossesBoundary = newX - halfSize < 0.0f || newY - halfSize < 0.0f || newX + halfSize > roomWidth || newY + halfSize > roomHeight;
				if (crossesBoundary)
				{
					bool validExit = false;
					int playerTileX = static_cast<int>(std::floor(game.getPlayer().getX()));
					int playerTileY = static_cast<int>(std::floor(game.getPlayer().getY()));

					if (game.keyCollected())
					{
						for (Tile& door : game.getExitDoors())
						{
							if (newX - halfSize < 0.0f && door.getX() == 0 && door.getY() == playerTileY)
							{
								validExit = true;
							}
							else if (newY - halfSize < 0.0f && door.getY() == 0 && door.getX() == playerTileX)
							{
								validExit = true;
							}
							else if (newX + halfSize > roomWidth && door.getX() == roomWidth - 1 && door.getY() == playerTileY)
							{
								validExit = true;
							}
							else if (newY + halfSize > roomHeight && door.getY() == roomHeight - 1 && door.getX() == playerTileX)
							{
								validExit = true;
							}
						}
					}

					if (validExit)
					{
						pendingExitX = newX;
						pendingExitY = newY;

						roomTransition = RoomTransition::FadeOut;
						transitionTime = 0.0f;
					}
				}
				else
				{
					game.PlayerCollision(newX, newY);
					game.getPlayer().Move(newX, newY);
				}

				// enemies

				int previousHealth3D = game.getPlayer().getHealth();
				game.UpdateEnemies(deltaTime3D, true);
				if (game.getPlayer().getHealth() < previousHealth3D)
				{
					damageFlash = 1.0f;
				}

				// end screen

				if (game.getPlayer().getHealth() <= 0)
				{
					gameOver = true;
					gameOverTime = glfwGetTime();

					preview3D = false;
					glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
					playGameAudioEvents();

					glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
					glClear(GL_COLOR_BUFFER_BIT);

					glfwSwapBuffers(window);
					continue;
				}
			}

			glEnable(GL_DEPTH_TEST);
			glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			glUseProgram(shaderProgram3D);
			glBindVertexArray(floorVAO);

			glm::mat4 model(1.0f);

			glm::vec3 cameraPos(game.getPlayer().getX(), 1.6f, game.getPlayer().getY());
			glm::vec3 cameraDirection(std::cos(cameraPitch) * std::cos(cameraYaw), std::sin(cameraPitch), -std::cos(cameraPitch) * std::sin(cameraYaw));
			glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraDirection, glm::vec3(0.0f, 1.0f, 0.0f));
			float fov = glm::mix(70.0f, 55.0f, aimBlend);
			glm::mat4 projection = glm::perspective(glm::radians(fov), static_cast<float>(width) / height, 0.1f, 100.0f);

			glUniformMatrix4fv(model3DLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniformMatrix4fv(view3DLoc, 1, GL_FALSE, glm::value_ptr(view));
			glUniformMatrix4fv(projection3DLoc, 1, GL_FALSE, glm::value_ptr(projection));

			glUseProgram(shaderProgram3D);

			glUniform3f(lightCameraPosLoc, cameraPos.x, cameraPos.y, cameraPos.z);
			glUniform1f(innerRadius3DLoc, 2.5f);
			glUniform1f(outerRadius3DLoc, 6.0f);
			glUniform1f(lightFactor3DLoc, lightFactor3D);
			glUniform1f(time3DLoc, dimensionActive ? frozenSceneTime : static_cast<float>(glfwGetTime()));

			// floor draw

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, floorTexture);

			glUniform1i(texture3DLoc, 0);
			glUniform1i(useTexture3DLoc, 1);

			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

			// wall draw

			glBindVertexArray(wallVAO);
			const float wallHeight = 12.0f;
			for (size_t i = 0; i < game.getWalls().size(); ++i)
			{
				Wall& wall = game.getWalls()[i];

				std::array<float, 20> vertices{};

				if (wall.getWallType() == WallType::Horizontal)
				{
					float x0 = wall.getStartTile().getX();
					float x1 = wall.getEndTile().getX() + 1.0f;

					float z = wall.getStartTile().getY() == 0 ? 0.0f : roomHeight;

					float length = x1 - x0;

					vertices =
					{
						x0, 0.0f,       z, 0.0f,    wallHeight,
						x1, 0.0f,       z, length,  wallHeight,
						x1, wallHeight, z, length,  0.0f,
						x0, wallHeight, z, 0.0f,    0.0f
					};
				}
				else if (wall.getWallType() == WallType::Vertical)
				{
					float z0 = wall.getStartTile().getY();
					float z1 = wall.getEndTile().getY() + 1.0f;

					float x = wall.getStartTile().getX() == 0 ? 0.0f : roomWidth;

					float length = z1 - z0;

					vertices =
					{
						x, 0.0f,       z0, 0.0f,    wallHeight,
						x, 0.0f,       z1, length,  wallHeight,
						x, wallHeight, z1, length,  0.0f,
						x, wallHeight, z0, 0.0f,    0.0f
					};
				}
				else
				{
					continue;
				}

				glBindBuffer(GL_ARRAY_BUFFER, wallVBO);
				glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices.data());

				glBindTexture(GL_TEXTURE_2D, wallTexture3D);

				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
			}

			// doors draw

			Tile entrance = game.getEntranceDoor();
			drawDoor3D(entrance.getX(), entrance.getY(), 0.0f);

			for (ExitDoor& door : game.getExitDoorObjects())
			{
				Animator& animator = door.getAnimator();
				float progress = 0.0f;
				if (animator.getState() == AnimationState::Idle)
				{
					progress = 1.0f;
				}
				else if (animator.getState() == AnimationState::Grab)
				{
					progress = animator.getCurrentFrame() / 4.0f;
				}

				drawDoor3D(door.getX(), door.getY(), progress);
			}

			// key draw
			if (!game.keyCollected())
			{
				float keyX = game.getKey().getX() + 0.5f;
				float keyZ = game.getKey().getY() + 0.5f;

				glm::vec3 center(keyX, 1.0f, keyZ);
				glm::vec3 right(std::sin(cameraYaw), 0.0f, std::cos(cameraYaw));
				glm::vec3 up(0.0f, 1.0f, 0.0f);

				float halfSize = 0.4f;

				glm::vec3 bottomLeft = center - right * halfSize - up * halfSize;
				glm::vec3 bottomRight = center + right * halfSize - up * halfSize;
				glm::vec3 topRight = center + right * halfSize + up * halfSize;
				glm::vec3 topLeft = center - right * halfSize + up * halfSize;

				std::array<float, 20> vertices =
				{
					bottomLeft.x,  bottomLeft.y,  bottomLeft.z,  0.0f, 1.0f,
					bottomRight.x, bottomRight.y, bottomRight.z, 1.0f, 1.0f,
					topRight.x,    topRight.y,    topRight.z,    1.0f, 0.0f,
					topLeft.x,     topLeft.y,     topLeft.z,     0.0f, 0.0f
				};

				int frame = game.getKey().getAnimator().getCurrentFrame();

				draw3DQuad(vertices, keyTextures[frame]);
			}

			// enemy draw

			glUseProgram(shaderProgram3D);

			glm::mat4 enemyModel(1.0f);

			glUniformMatrix4fv(model3DLoc, 1, GL_FALSE, glm::value_ptr(enemyModel));
			glUniform1i(useTexture3DLoc, 1);
			glActiveTexture(GL_TEXTURE0);

			const float enemyWidth3D = 2.5f;
			const float enemyHeight3D = 3.2f;

			const glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

			for (Enemy& enemy : game.getEnemies())
			{
				const Animator& animator = enemy.getAnimator();
				AnimationState state = animator.getState();
				int stateIndex = static_cast<int>(state);
				int frameIndex = animator.getCurrentFrame();

				if (state == AnimationState::Idle || state == AnimationState::Walk)
				{
					stateIndex = static_cast<int>(AnimationState::Run);
					frameIndex = 0;
				}

				const auto& frames = enemyTextures3D[stateIndex];

				if (frames.empty())
					continue;

				if (frameIndex < 0 || frameIndex >= static_cast<int>(frames.size()))
				{
					frameIndex = 0;
				}

				GLuint enemyTexture = frames[frameIndex];
				glm::vec3 center(enemy.getX(), enemyHeight3D * 0.5f, enemy.getY());

				glm::vec3 toCamera(cameraPos.x - center.x, 0.0f, cameraPos.z - center.z);
				glm::vec3 right;

				if (glm::dot(toCamera, toCamera) > 0.00001f)
				{
					right = glm::normalize(glm::cross(worldUp, toCamera));
				}
				else
				{
					right = glm::vec3(std::sin(cameraYaw), 0.0f, std::cos(cameraYaw));
				}

				float halfWidth = enemyWidth3D * 0.5f;
				float halfHeight = enemyHeight3D * 0.5f;

				glm::vec3 a = center - right * halfWidth - worldUp * halfHeight;
				glm::vec3 b = center + right * halfWidth - worldUp * halfHeight;
				glm::vec3 c = center + right * halfWidth + worldUp * halfHeight;
				glm::vec3 d = center - right * halfWidth + worldUp * halfHeight;

				std::array<float, 20> vertices =
				{
					a.x, a.y, a.z, 0.0f, 1.0f,
					b.x, b.y, b.z, 1.0f, 1.0f,
					c.x, c.y, c.z, 1.0f, 0.0f,
					d.x, d.y, d.z, 0.0f, 0.0f
				};

				draw3DQuad(vertices, enemyTexture);
			}

			// bullet impact draw

			glUniform1i(useTexture3DLoc, 0);

			for (const BulletImpact& impact : game.getImpacts())
			{
				glm::vec3 up(0.0f, 1.0f, 0.0f);

				glm::vec3 right;
				glm::vec3 vertical;

				if (impact.normal.y > 0.5f)
				{
					right = glm::vec3(1.0f, 0.0f, 0.0f);
					vertical = glm::vec3(0.0f, 0.0f, -1.0f);
				}
				else
				{
					right = glm::normalize(glm::cross(up, impact.normal));
					vertical = up;
				}

				for (int layer = 0; layer < 2; ++layer)
				{
					float size = layer == 0 ? 0.065f : 0.035f;
					float offset = layer == 0 ? 0.025f : 0.029f;

					glm::vec3 center = impact.position + impact.normal * offset;

					glm::vec3 a = center - right * size - vertical * size;
					glm::vec3 b = center + right * size - vertical * size;
					glm::vec3 c = center + right * size + vertical * size;
					glm::vec3 d = center - right * size + vertical * size;

					std::array<float, 20> vertices =
					{
						a.x, a.y, a.z, 0.0f, 1.0f,
						b.x, b.y, b.z, 1.0f, 1.0f,
						c.x, c.y, c.z, 1.0f, 0.0f,
						d.x, d.y, d.z, 0.0f, 0.0f
					};

					float color = layer == 0 ? 0.22f : 0.025f;
					glUniform3f(color3DLoc, color, color, color);

					draw3DQuad(vertices, 0);
				}
			}

			glUniform1i(useTexture3DLoc, 1);

			// bullets draw

			glUniform1i(useTexture3DLoc, 0);
			glUniform3f(color3DLoc, 0.95f, 0.75f, 0.35f);

			glm::vec3 cameraRight = glm::normalize(glm::cross(cameraDirection, glm::vec3(0.0f, 1.0f, 0.0f)));

			for (const Bullet& bullet : game.getBullets())
			{
				glm::vec3 center(bullet.x, bullet.height, bullet.y);
				glm::vec3 direction = glm::normalize(glm::vec3(bullet.dx, bullet.dHeight, bullet.dy));

				glm::vec3 back = center - direction * 0.22f;
				glm::vec3 front = center + direction * 0.03f;

				glm::vec3 side = cameraRight * 0.008f;

				glm::vec3 a = back - side;
				glm::vec3 b = back + side;
				glm::vec3 c = front + side;
				glm::vec3 d = front - side;

				std::array<float, 20> vertices =
				{
					a.x, a.y, a.z, 0.0f, 1.0f,
					b.x, b.y, b.z, 1.0f, 1.0f,
					c.x, c.y, c.z, 1.0f, 0.0f,
					d.x, d.y, d.z, 0.0f, 0.0f
				};

				draw3DQuad(vertices, 0);
			}

			glUniform1i(useTexture3DLoc, 1);

			// gun draw

			if (gunLoaded && gunTexture != 0)
			{
				glClear(GL_DEPTH_BUFFER_BIT);

				glm::mat4 gunView(1.0f);
				glm::mat4 gunMatrix = makeGunMatrix();
				glm::mat4 gunProjection = glm::perspective(glm::radians(glm::mix(70.0f, 67.0f, aimBlend)), static_cast<float>(width) / height, 0.1f, 100.0f);

				glUseProgram(shaderProgram3D);
				glUniformMatrix4fv(model3DLoc, 1, GL_FALSE, glm::value_ptr(gunMatrix));
				glUniformMatrix4fv(view3DLoc, 1, GL_FALSE, glm::value_ptr(gunView));
				glUniformMatrix4fv(projection3DLoc, 1, GL_FALSE, glm::value_ptr(gunProjection));
				glUniform3f(lightCameraPosLoc, 0.0f, 0.0f, 0.0f);
				glUniform1f(innerRadius3DLoc, 100.0f);
				glUniform1f(outerRadius3DLoc, 101.0f);
				glUniform1f(lightFactor3DLoc, lightFactor3D);
				glUniform1i(texture3DLoc, 0);
				glUniform1i(useTexture3DLoc, 1);

				glActiveTexture(GL_TEXTURE0);

				if (muzzleFlashTime > 0.0f && muzzleTexture != 0)
				{
					glm::vec3 muzzlePos = glm::vec3(gunMatrix * glm::vec4(1.913f, 1.04f, 0.0f, 1.0f));

					muzzlePos.z -= 0.05f;
					const float size = 0.16f;

					std::array<float, 20> flashVertices =
					{
						muzzlePos.x - size, muzzlePos.y - size,
						muzzlePos.z, 0.0f, 1.0f,

						muzzlePos.x + size, muzzlePos.y - size,
						muzzlePos.z, 1.0f, 1.0f,

						muzzlePos.x + size, muzzlePos.y + size,
						muzzlePos.z, 1.0f, 0.0f,

						muzzlePos.x - size, muzzlePos.y + size,
						muzzlePos.z, 0.0f, 0.0f
					};

					glm::mat4 identity(1.0f);
					glUniformMatrix4fv(model3DLoc, 1, GL_FALSE, glm::value_ptr(identity));
					glUniform1i(useTexture3DLoc, 1);

					glDisable(GL_DEPTH_TEST);
					draw3DQuad(flashVertices, muzzleTexture);
					glEnable(GL_DEPTH_TEST);
				}

				glUniformMatrix4fv(model3DLoc, 1, GL_FALSE, glm::value_ptr(gunMatrix));
				glUniform1i(useTexture3DLoc, 1);

				glBindTexture(GL_TEXTURE_2D, gunTexture);

				gunModel.draw();
			}

			glBindVertexArray(0);
			glDisable(GL_DEPTH_TEST);

			if (damageFlash > 0.0f)
			{
				glEnable(GL_BLEND);

				glUseProgram(shaderProgramLight);
				glBindVertexArray(VAO);

				glUniform2f(lightOffsetLocation, -1.0f, -1.0f);
				glUniform2f(lightScaleLocation, 2.0f, 2.0f);

				glUniform1f(damageFlashLocation, damageFlash);
				glUniform1i(damageOnlyLocation, 1);

				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

				glBindVertexArray(0);
			}

			playGameAudioEvents();

			dimensionEffect.present(dimensionActive, game.GetTransitionDistortionStrength(), game.GetTransitionEyeScale(), game.GetTransitionEyeOpenAmount(), game.GetTransitionIrisRadius(), static_cast<float>(glfwGetTime()));

			glfwSwapBuffers(window);
			continue;
		}

		glClearColor(0.3f, 0.0f, 0.0f, 1.0f);
		///////////////////////////////////////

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

		float deltaTime = frameDt;

        if (!dimensionActive)
        {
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
				reloadRoomTextures();
			}
			else
			{
				game.getPlayer().Move(newX, newY);
			}

			int previousHealth2D = game.getPlayer().getHealth();
			game.UpdateEnemies(deltaTime);
			if (game.getPlayer().getHealth() < previousHealth2D)
			{
				damageFlash = 1.0f;
			}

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
		glUniform1f(lightTimeLocation, dimensionActive ? frozenSceneTime : static_cast<float>(glfwGetTime()));
		glUniform1f(damageFlashLocation, damageFlash);
		glUniform1i(damageOnlyLocation, 0);

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

		playGameAudioEvents();

        dimensionEffect.present(dimensionActive, game.GetTransitionDistortionStrength(), game.GetTransitionEyeScale(), game.GetTransitionEyeOpenAmount(), game.GetTransitionIrisRadius(), static_cast<float>(glfwGetTime()));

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
	for (auto& frames : enemyTextures3D)
	{
		glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());
	}
	for (auto& frames : exitDoorTextures)
	{
		glDeleteTextures(static_cast<GLsizei>(frames.size()), frames.data());
	}
	glDeleteTextures(static_cast<GLsizei>(keyTextures.size()), keyTextures.data());
	glDeleteTextures(1, &wallTexture3D);
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(shaderProgram);
	glDeleteVertexArrays(1, &floorVAO);
	glDeleteBuffers(1, &floorVBO);
	glDeleteBuffers(1, &floorEBO);
	glDeleteProgram(shaderProgram3D);
	glDeleteVertexArrays(1, &wallVAO);
	glDeleteBuffers(1, &wallVBO);
	glDeleteBuffers(1, &wallEBO);
	dimensionEffect.destroy();
	gunModel.destroy();
	glDeleteTextures(1, &gunTexture);
	glDeleteTextures(1, &muzzleTexture);
	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}