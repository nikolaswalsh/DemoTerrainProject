// main.cpp : Defines the entry point for the application.
//

#include "main.h"
#include "loadShader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION 
#include "stb_image.h"

using namespace std;

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
	glViewport(0, 0, width, height);
}

int main() {
	// Initialize the Graphic Library Framework
	if (!glfwInit()) {
		cerr << "Error initializing GLFW\n";
		return -1;
	}

	// Target OpenGL 3.3 Core
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Create window and context
	GLFWwindow* window = glfwCreateWindow(1280, 720, "DemoTerrainProject", nullptr, nullptr);
	if (!window) {
		cerr << "Error creating window\n";
		glfwTerminate();
		return -1;
	}
	// Bind the OpenGL context to the thread
	glfwMakeContextCurrent(window);
	// Register the callback function (invoked whenever the windows framebuffer is resized)
	glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

	// Loads OpenGL function pointers at runtime (after context is set) 
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		cerr << "Error loading GLAD\n";
		return -1;
	}

	cout << "OpenGL Version: " << glGetString(GL_VERSION) << "\n";

	// Enable depth comparisons and updates so farther objects are occluded by closer
	glEnable(GL_DEPTH_TEST);

	int width, height, channels;
	unsigned char* img = stbi_load("assets/TerrainHeightMap.png", &width, &height, &channels, 0);
	if (img == nullptr) {
		cerr << "Error loading image " << stbi_failure_reason() << "\n";
		return -1;
	}
	cout << "Loaded " << width << "x" << height << " with " << channels << " channels\n";
	stbi_image_free(img);

	float vertices[] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.0f, 0.5f, 0.0f
	};

	unsigned int VBO;
	glGenBuffers(1, &VBO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	unsigned int shaderProgram = loadShaders("VertexShader.glsl", "FragmentShader.glsl");

	unsigned int VAO;
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// Loop until the window is closed
	while (!glfwWindowShouldClose(window)) {
		// Close window if the escape key is pressed
		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			glfwSetWindowShouldClose(window, true);
		}

		// Set RGBA color that OpenGL uses when glClear is called
		glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
		// Resets color and depth framebuffers to preset clear values
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Draw Triangle
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		// Swap front and back buffers to display on window
		glfwSwapBuffers(window);
		// Processors all pending window and input evens in queue
		// Non-blocking and good for loops that draw every frame
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}
