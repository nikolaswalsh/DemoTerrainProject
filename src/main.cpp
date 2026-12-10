// main.cpp : Defines the entry point for the application.
//

#include "main.h"
#include "Shader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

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

	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width, height, channels;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* img = stbi_load("assets/TerrainHeightMap.jpg", &width, &height, &channels, 0);
	if (img) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, img);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		cerr << "Error loading image " << stbi_failure_reason() << "\n";
		return -1;
	}
	std::cout << "Loaded " << width << "x" << height << " with " << channels << " channels\n";
	stbi_image_free(img);

	//float vertices[] = {
	// 0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f, // top right
	// 0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f, // bottom right
	//-0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, // bottom left
	//-0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f // top left 
	//};
	//unsigned int indices[] = {  // note that we start from 0!
	//	0, 1, 3,   // first triangle
	//	1, 2, 3    // second triangle
	//};

	int vertsInSqaure = 30;
	int vertsInRow = 300;
	int numColumns = 10;
	float vertices[3000] = {};

	for (int j = 0; j < numColumns; j++) {
		for (int i = 0; i < vertsInRow; i += 30) {
			// Square vertices
			// First Triangle
			vertices[i + (j * vertsInRow)] = -0.5f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 1 + (j * vertsInRow)] = 0.0f;
			vertices[i + 2 + (j * vertsInRow)] = -0.5f + j * 0.1f;

			vertices[i + 3 + (j * vertsInRow)] = 0.0f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 4 + (j * vertsInRow)] = 0.0f + j * 0.1f;

			vertices[i + 5 + (j * vertsInRow)] = -0.4f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 6 + (j * vertsInRow)] = 0.0f;
			vertices[i + 7 + (j * vertsInRow)] = -0.5f + j * 0.1f;

			vertices[i + 8 + (j * vertsInRow)] = 0.1f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 9 + (j * vertsInRow)] = 0.0f + j * 0.1f;

			vertices[i + 10 + (j * vertsInRow)] = -0.5f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 11 + (j * vertsInRow)] = 0.0f;
			vertices[i + 12 + (j * vertsInRow)] = -0.4f + j * 0.1f;

			vertices[i + 13 + (j * vertsInRow)] = 0.0f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 14 + (j * vertsInRow)] = 0.1f + j * 0.1f;

			// Second Triangle
			vertices[i + 15 + (j * vertsInRow)] = -0.5f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 16 + (j * vertsInRow)] = 0.0f;
			vertices[i + 17 + (j * vertsInRow)] = -0.4f + j * 0.1f;

			vertices[i + 18 + (j * vertsInRow)] = 0.0f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 19 + (j * vertsInRow)] = 0.1f + j * 0.1f;

			vertices[i + 20 + (j * vertsInRow)] = -0.4f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 21 + (j * vertsInRow)] = 0.0f;
			vertices[i + 22 + (j * vertsInRow)] = -0.5f + j * 0.1f;

			vertices[i + 23 + (j * vertsInRow)] = 0.1f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 24 + (j * vertsInRow)] = 0.0f + j * 0.1f;

			vertices[i + 25 + (j * vertsInRow)] = -0.4f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 26 + (j * vertsInRow)] = 0.0f;
			vertices[i + 27 + (j * vertsInRow)] = -0.4f + j * 0.1f;

			vertices[i + 28 + (j * vertsInRow)] = 0.1f + (i / vertsInSqaure) * 0.1f;
			vertices[i + 29 + (j * vertsInRow)] = 0.1f + j * 0.1f;
		}
	}

	//float vertices[] = {
	//-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	// 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	// 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	// 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	//-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	//-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	//-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	// 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	// 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	// 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	//-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	//-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	//-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	//-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	//-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	//-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	//-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	//-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	// 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	// 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	// 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	// 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	// 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	// 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	//-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	// 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	// 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	// 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	//-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	//-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

	//-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	// 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	// 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	// 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	//-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	//-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
	//};

	unsigned int VBO;
	glGenBuffers(1, &VBO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	Shader shader("shaders/VertexShader.glsl", "shaders/FragmentShader.glsl");

	unsigned int VAO;
	glGenVertexArrays(1, &VAO);

	unsigned int EBO;
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// texture coordinate attribute
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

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

		// For wireframe mode, uncomment the following line
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture);

		// Draw Triangle
		shader.use();

		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);
		model = glm::rotate(model, glm::radians(45.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
		projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 100.0f);
		int modelLoc = glGetUniformLocation(shader.shaderProgram, "model");
		int viewLoc = glGetUniformLocation(shader.shaderProgram, "view");
		int projectionLoc = glGetUniformLocation(shader.shaderProgram, "projection");
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
		
		//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 600);

		// Swap front and back buffers to display on window
		glfwSwapBuffers(window);
		// Processors all pending window and input evens in queue
		// Non-blocking and good for loops that draw every frame
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}
