#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>
#include <iostream>

#include "FlythroughCamera.h"
#include "ModelViewerCamera.h"
#include "camera.h"
#include "shader.h"
#include "window.h"
#include "STLLoader.h"
#include "makeShape.h"
#include "hierarchy.h"
#include "texture.h"
#include "OBJLoader.h"

glm::vec3 boat_pos = glm::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 land_pos = glm::vec3(0.0f, -0.5f, -8.50f);
float boat_dir = 0.f;
float localTemp = 0.f;
glm::vec3 lightPos = glm::vec3(-6.0f, 20.0f, 10.0f);
float timeOfDay = 0.0f;				// 0 -> 24 hours
bool modelViewerMode = true;		// true = Orbit camera, false = FPS camera
bool simpleBoatMeshMode = true;		// true = Orbit camera, false = FPS camera
glm::vec3 directionalLightDirection = glm::vec3(0.1f, -.81f, -.61f);
SCamera FlyThroughCamera;
SCamera ModelViewerCamera;

std::vector<float> body_vertices = loadOBJWithVertexColor("assets/human_gray_scale.obj");

float textureOcean[] =
{

	//original task
	//t1				
	//pos					//tex				// normal
	-10.0f, 0.f, 10.0f,		0.0f, 1.0f,			0.0f, 1.0f, 0.0f,		//tl
	10.0f, 0.f, 10.0f,		1.0f, 1.0f,			0.0f, 1.0f, 0.0f,		//tr
	10.0f, 0.f, -10.0f,		1.0f, 0.0f,			0.0f, 1.0f, 0.0f,		//br
	//t2					
	//pos					//tex
	-10.0f, 0.f, 10.0f,		0.0f, 1.0f,			0.0f, 1.0f, 0.0f,		//tl
	10.0f, 0.f,  -10.0f,	1.0f, 0.0f,			0.0f, 1.0f, 0.0f,		//br
	-10.0f, 0.f, -10.0f,	0.0f, 0.0f,			0.0f, 1.0f, 0.0f,		//bl
};



void processKeyboard(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	static bool tabPressed = false;
	if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS && !tabPressed)
	{
		modelViewerMode = !modelViewerMode;
		tabPressed = true;
		std::cout << "Camera mode: " << (modelViewerMode ? "Model Viewer" : "Fly-through") << std::endl;
	}
	if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_RELEASE)
		tabPressed = false;

	if (modelViewerMode)
	{
		float x = 0, y = 0;
		bool cam_changed = false;

		if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) { x = 1; cam_changed = true; }
		if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) { x = -1; cam_changed = true; }
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) { y = 1; cam_changed = true; }
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) { y = -1; cam_changed = true; }

		if (cam_changed)
			MoveAndOrientCamera(ModelViewerCamera, boat_pos, cam_dist, x, y);
	}

	else  // FlyThroughCamera MODE
	{
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) MoveCamera(FlyThroughCamera, SCamera::FORWARD);
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) MoveCamera(FlyThroughCamera, SCamera::BACKWARD);
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) MoveCamera(FlyThroughCamera, SCamera::LEFT);
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) MoveCamera(FlyThroughCamera, SCamera::RIGHT);

		if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) { OrientCamera(FlyThroughCamera, 1, 0); }
		if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) { OrientCamera(FlyThroughCamera, -1, 0); }
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) { OrientCamera(FlyThroughCamera, 0, 1); }
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) { OrientCamera(FlyThroughCamera, 0, -1); }
	}

	UpdateOrbitCameraPosition(ModelViewerCamera, boat_pos, cam_dist);

	// Move the chimney
	if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
	{
		localTemp += 0.0001f;
		if (localTemp > 1.f)
			localTemp = 1.f;
	}

	if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
	{
		localTemp -= 0.0001f;

		if (localTemp < 0.f)
			localTemp = 0.f;
	}

}

void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
	// yoffset > 0 : scroll up
	// yoffset < 0 : scroll down
	if (!modelViewerMode)
	{
		if (yoffset > 0)
			MoveCamera(FlyThroughCamera, SCamera::SCROLL_FORWARD);
		else if (yoffset < 0)
			MoveCamera(FlyThroughCamera, SCamera::SCROLL_BACKWARD);
		//std::cout << "scroll" << yoffset << std::endl;
	}
	else
	{
		if (yoffset > 0)
			cam_dist += 1.f;   // zoom out
		else if (yoffset < 0)
			cam_dist -= 1.f;   // zoom out
	}
}

bool firstMouse = true;
float prevMouseX;
float prevMouseY;
bool dragging = false;

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
	if (button == GLFW_MOUSE_BUTTON_LEFT) {
		if (action == GLFW_PRESS)
			dragging = true;
		else if (action == GLFW_RELEASE)
			dragging = false;
	}
}

void processMouse(GLFWwindow* window, double x, double y)
{
	if (!dragging) {       // ← Not dragging → do nothing
		firstMouse = true; // reset so next drag won't jump
		return;
	}

	if (firstMouse) {
		prevMouseX = x;
		prevMouseY = y;
		firstMouse = false;
	}

	float dX = x - prevMouseX;
	float dY = prevMouseY - y;

	prevMouseX = x;
	prevMouseY = y;

	if (modelViewerMode)
		MoveAndOrientCamera(ModelViewerCamera, boat_pos, cam_dist, dX * 0.4f, dY * 0.4f);
	else
		OrientCamera(FlyThroughCamera, dX, dY);
}

int main(int argc, char** argv)
{
	GLFWwindow* window = CreateGLFWWindow(800, 600, "Demo Xinyi Chen");
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	int numMultiSamples;
	glGetIntegerv(GL_MAX_SAMPLES, &numMultiSamples);
	printf("numMultiSamples %d\n", numMultiSamples);
	glfwSetCursorPosCallback(window, processMouse);
	glfwSetMouseButtonCallback(window, mouseButtonCallback); 
	glfwSetScrollCallback(window, ScrollCallback);

	// Scene shader
	unsigned int shaderProgram = LoadShader("mvp.vert", "col.frag");

	// Sky shader
	unsigned int skyShader = LoadShader("sky.vert", "sky.frag");

	InitCamera(ModelViewerCamera);
	InitCamera(FlyThroughCamera);
	MoveAndOrientCamera(ModelViewerCamera, boat_pos, cam_dist, 1800.f, -300.f);
	SetCameraAboveLookingDown(FlyThroughCamera, 30.0f);
	// -------------------------------
	// Create model hierarchy
	// -------------------------------
	// Human body VAO
	unsigned int humanVAO;
	glGenVertexArrays(1, &humanVAO);
	unsigned int humanVBO;
	glGenBuffers(1, &humanVBO);

	glBindVertexArray(humanVAO);
	glBindBuffer(GL_ARRAY_BUFFER, humanVBO);
	glBufferData(GL_ARRAY_BUFFER, body_vertices.size() * sizeof(float), body_vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);
	// ROOT = Boat Body
	ModelPart humanBody;
	humanBody.VAO = humanVAO;
	humanBody.vertexCount = body_vertices.size() / 10;
	humanBody.scale = glm::vec3(1.f);
	const float WORLD_BASE_X_ROT = -0.0f;
	humanBody.rot = glm::vec3(WORLD_BASE_X_ROT, 0, 0);

	glBindVertexArray(0);


	//land VAO
	//unsigned int landVAO;
	//glGenVertexArrays(1, &landVAO);
	//unsigned int landVBO;
	//glGenBuffers(1, &landVBO);

	//glBindVertexArray(landVAO);
	//glBindBuffer(GL_ARRAY_BUFFER, landVBO);
	//glBufferData(GL_ARRAY_BUFFER, land_vertices.size() * sizeof(float), land_vertices.data(), GL_STATIC_DRAW);

	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)0);
	//glEnableVertexAttribArray(0);

	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(3 * sizeof(float)));
	//glEnableVertexAttribArray(1);

	//glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(6 * sizeof(float)));
	//glEnableVertexAttribArray(2);

	//glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	// ================== BOAT BODY==================
	auto body = makeCube(
		0.0f,							// radius
		glm::vec3(0.565, 0.933, 0.565)	// color
	);

	unsigned int bodyVAO, bodyVBO;
	glGenVertexArrays(1, &bodyVAO);
	glGenBuffers(1, &bodyVBO);

	glBindVertexArray(bodyVAO);
	glBindBuffer(GL_ARRAY_BUFFER, bodyVBO);
	glBufferData(GL_ARRAY_BUFFER, body.size() * sizeof(float), body.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, 10 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	// Sky fullscreen triangle VAO
	unsigned int skyVAO, skyVBO;
	glGenVertexArrays(1, &skyVAO);
	glGenBuffers(1, &skyVBO);

	float skyQuad[] = {
		-1.f, -1.f,
		 3.f, -1.f,
		-1.f,  3.f
	};

	glBindVertexArray(skyVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyQuad), skyQuad, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glEnable(GL_DEPTH_TEST);

	while (!glfwWindowShouldClose(window))
	{
		processKeyboard(window);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glm::mat4 view;
		// View & Projection
		if (modelViewerMode == true)
		{
			view = glm::lookAt(ModelViewerCamera.Position, ModelViewerCamera.Position + ModelViewerCamera.Front, ModelViewerCamera.Up);
		}
		else {
			view = glm::lookAt(FlyThroughCamera.Position, FlyThroughCamera.Position + FlyThroughCamera.Front, FlyThroughCamera.Up);
		}
		glm::mat4 projection = glm::perspective(glm::radians(50.f), 800.f / 600.f, 0.1f, 500.f);

		// ---------------------------
		// SKY RENDERING (FIRST)
		// ---------------------------
		glDepthMask(GL_FALSE);
		glUseProgram(skyShader);

		// --- TIME FROM GLFW ---
		float seconds = (float)glfwGetTime();

		// 1 real minute = 24h cycle (adjustable)
		float secondsPerDay = 60.0f;

		timeOfDay = fmod(seconds / secondsPerDay * 24.0f, 24.0f);

		// Sun angle and direction
		float angle = glm::radians((timeOfDay / 24.0f) * 360.0f);
		directionalLightDirection = glm::normalize(glm::vec3(sin(angle), cos(angle), -0.0f));

		// Compute dusk factor (strong near horizon, weak at zenith)
		float sunY = - directionalLightDirection.y;
		float duskFactor = glm::clamp(1.0f - sunY * sunY, 0.0f, 1.0f);		// smooth curve
		// Compute night factor: 0 = day, 1 = night
		float nightFactor = glm::clamp(-glm::asin(sunY), 0.0f, 1.0f);
		bool isNight = (sunY < -0.3f);

		float sunElevation = directionalLightDirection.y; // -1..1
		float sunFactor = glm::clamp(glm::asin(sunY), -1.57f, 1.57f);
		sunFactor = (sunFactor + 1.57)/3.14;

		// Send uniforms to sky shader
		glm::mat4 invView = glm::inverse(view);
		glm::mat4 invProj = glm::inverse(projection);

		glUniform3fv(glGetUniformLocation(skyShader, "lightDirection"), 1, glm::value_ptr(directionalLightDirection));

		glUniformMatrix4fv(glGetUniformLocation(skyShader, "invView"), 1, GL_FALSE, glm::value_ptr(invView));
		glUniformMatrix4fv(glGetUniformLocation(skyShader, "invProjection"), 1, GL_FALSE, glm::value_ptr(invProj));
		glUniform1f(glGetUniformLocation(skyShader, "duskFactor"), duskFactor);
		glUniform1f(glGetUniformLocation(skyShader, "nightFactor"), nightFactor);

		glBindVertexArray(skyVAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);
		glDepthMask(GL_TRUE);

		// ---------------------------
		// OBJECTS RENDERING
		// ---------------------------
		glUseProgram(shaderProgram);
		glm::vec3 baseDir = glm::vec3(0.0f, -1.0f, 1.0f);

		glUniform1f(glGetUniformLocation(shaderProgram, "isNight"), isNight);
		glUniform1f(glGetUniformLocation(shaderProgram, "sunFactor"), sunFactor);
		glUniform1f(glGetUniformLocation(shaderProgram, "baseTemperature"), localTemp);
		glUniform3fv(glGetUniformLocation(shaderProgram, "directionalLightDirection"), 1, glm::value_ptr(directionalLightDirection));
		glUniform3f(glGetUniformLocation(shaderProgram, "directionalLightColour"), 1.00f, 0.97f, 0.92f);
		glUniform3f(glGetUniformLocation(shaderProgram, "positionalLightColour"), 1.00f, 0.88f, 0.65f);
		glUniform3f(glGetUniformLocation(shaderProgram, "spotLightColour"), 0.90f, 0.95f, 1.00f);

		if (modelViewerMode == true)
		{
			glUniform3fv(glGetUniformLocation(shaderProgram, "camPos"), 1, glm::value_ptr(ModelViewerCamera.Position));
		}
		else
		{
			glUniform3fv(glGetUniformLocation(shaderProgram, "camPos"), 1, glm::value_ptr(FlyThroughCamera.Position));
		}

		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		glUseProgram(shaderProgram);
		humanBody.pos = boat_pos;

		DrawPart(&humanBody, shaderProgram);

		// Land
		//glm::mat4 landModel = glm::mat4(1.0f);
		//landModel = glm::scale(landModel, glm::vec3(10.f));
		//landModel = glm::translate(landModel, land_pos);
		//glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(landModel));
		//glBindVertexArray(landVAO);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}
