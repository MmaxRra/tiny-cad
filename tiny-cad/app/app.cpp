
#include "app.h"
#include "../core/window.h"

#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <string>
#include <cstdio>

// TODO: 
// move glfwGetWindowSize into a public function owned by the Window class
// move most events into a InputEventManager class
// look into the parts needed for making app able to handle multiple window (store windows as Vector?)

// setting standard values to 
// internal dependencies..
App::App(Window& window) 
	: m_window(window), 
	  m_input(window), 
	  m_axes{ 2.0f }, 
	  m_overlay(),
	  m_partMesh(makeBox(BoxSize)),
	  m_partModel(glm::translate(glm::mat4(1.0f), BoxSize * 0.5f + glm::vec3(0.0f, 0.0f, -BoxSize.z)))
{
	
	// necessary for depth perception
	glEnable(GL_DEPTH_TEST);

	Panel& testPanel = m_panels.addPanel(20.0f, 60.0f, 280.0f, 200.0f, "Test panel");
	testPanel.addElement({ 16.0f, 44.0f }, { 248.0f, 32.0f }, "Button A", [this]() { testCallbackA(); });
	testPanel.addElement({ 16.0f, 86.0f }, { 248.0f, 32.0f }, "Reset view", [this]() { testCallbackB(); });
	
	testPanel.addElement({ 16.0f, 128.0f }, { 36.0f, 36.0f }, "", [this]() { testCallbackB(); });
	testPanel.setIcon(2, { m_iconReset.id(), { 0.0f, 0.0f }, { 1.0f, 1.0f }, { 20.0f, 20.0f } });

	m_panels.addPanel(340.0f, 120.0f, 240.0f, 180.0f, "Second panel");
}

// main window loop
void App::run() {

	while (!m_window.shouldClose()) {

		m_timer.frameTick();
		m_input.beginFrame();
		m_window.pollEvents();

		FramebufferSize fb = m_window.framebufferSize();

		if (fb.isZero()) { // avoids drawing if window is not currently opened in OS
			m_window.waitEvents(); 
			continue;
		}

		// NOTE: remove this line (used for debug title setting)
		if (m_timer.secondTicked()) everySecond();

		update(m_timer.dt());
		render(fb.w, fb.h);

		m_window.swapBuffers();
	}
}

// checks i/o inputs executes on predfined conditions
void App::update(float dt) {

	glm::vec2 md = m_input.mouseDelta();

	int winW = 0, winH = 0;
	glfwGetWindowSize(m_window.handle(), &winW, &winH);

	// checks if gui panels wants the mouse..
	bool wantsMouse = m_panels.update({
		m_input.mousePosition(),
		{ (float)winW, (float)winH },
		m_input.mousePressed(GLFW_MOUSE_BUTTON_LEFT),
		m_input.mouseDown(GLFW_MOUSE_BUTTON_LEFT),
		m_input.mouseReleased(GLFW_MOUSE_BUTTON_LEFT)
	});

	// mouse needed by gui..
	if (wantsMouse) return;

	// else if mouse is not needed by gui..
	if (m_input.mouseDown(GLFW_MOUSE_BUTTON_MIDDLE)) {

		if (m_input.shift()) {

			m_camera.pan(md.x, md.y, (float)winH);
		}

		else {

			const float sensitivity = 0.3f;
			m_camera.orbit(-md.x * sensitivity, md.y * sensitivity);
		}
	}

	float scroll = m_input.scrollDelta().y;
	if (scroll != 0.0f) m_camera.zoom(std::pow(0.9f, scroll));

	if (m_input.keyPressed(GLFW_KEY_HOME) || m_input.keyPressed(GLFW_KEY_KP_7)) m_camera.resetView();
	if (m_input.keyPressed(GLFW_KEY_F))										    m_camera.frameBounds({ -1, -1, -1 }, { 1, 1, 1 });
	if (m_input.keyPressed(GLFW_KEY_O))										    m_camera.setOrthographic(!m_camera.isOrthographic());
}

// renders defined window, calls draw() on gui along with parts..
void App::render(int width, int height) {

	// clear window
	glViewport(0, 0, width, height);
	glClearColor(0.15f, 0.16f, 0.18f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	m_camera.setAspect((float)width / (float)height);

	// draw part
	m_grid.draw(m_camera);
	m_part.draw(m_camera, m_partMesh, m_partModel, glm::vec3(0.70f, 0.72f, 0.75f));
	
	int winW = 0, winH = 0;
	glfwGetWindowSize(m_window.handle(), &winW, &winH);
	
	m_overlay.begin((float)winW, (float)winH);   // clear overlay, resize to current window size
	m_panels.draw(m_overlay, m_font);		     // draw all gui panels into overlay buffer
	m_overlay.drawFrame();						 // flush overlay buffer and draw all of gui simultaneously
}

// NOTE: debug fps counter (remove at later phase)
void App::everySecond() {

	char title[128];
	std::snprintf(title, sizeof(title), "tiny-cad | %d fps (%.2f ms)", m_timer.fps(), m_timer.frameMs());

	m_window.setTitle(title);
}

// NOTE: should move all the gui callbacks into an 
//		 new class: guiEventManager.. owned by app?
void App::testCallbackA() { std::printf("button A clicked\n"); }
void App::testCallbackB() { m_camera.resetView(); std::printf("button B clicked: view reset\n"); }