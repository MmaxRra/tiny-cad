
#include "window.h"

#include <glad/glad.h>
#include "../debug/gl_debug.h"

Window::Window(const WindowConfig& config) {

	// start from default so previous window hints dont leak in
	glfwDefaultWindowHints();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, config.debugContext ? GLFW_TRUE : GLFW_FALSE);
	glfwWindowHint(GLFW_SAMPLES, config.samples);

	// NOTE: last parameter of create window could be good to look into when handling multiple windows..
	m_window = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
	
	if (!m_window) {
		std::printf("[window] failed to create window with a GL 4.6 core context\n");
		return;
	}

	// NOTE: need an glfwMakeCurrent caller to the Window public functions
	//		 for when opening new windows becomes necessary..
	glfwMakeContextCurrent(m_window);
	
	static bool gladLoaded = false;
	
	// load a new instant of 
	// glad for new window
	if (!gladLoaded) {

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			
			std::printf("[window] failed to load OpenGL functions (glad)\n");
			glfwDestroyWindow(m_window);
			
			m_window = nullptr;
			return;
		}

		gladLoaded = true;
	}

	if (config.debugContext) enableGLDebugOutput();
	if (config.samples > 0) glEnable(GL_MULTISAMPLE); // MSAA
	setVsync(config.vsync);
}

Window::~Window() { if (m_window) glfwDestroyWindow(m_window); }
bool Window::shouldClose() const { return glfwWindowShouldClose(m_window); }

void Window::pollEvents()  { glfwPollEvents(); }			// poll for i/o (keyboard, mouse, cursor), window (closing, size, state/pos)
void Window::waitEvents()  { glfwWaitEvents(); }		    // is blocking to calling thread until one OS/window event arrives in the queue polled by glfwPollEvents
void Window::swapBuffers() { glfwSwapBuffers(m_window); }	// swaps back buffer (filled by glDraw functions using VAO, VBO) with front buffer currently displayed

FramebufferSize Window::framebufferSize() const {

	FramebufferSize s;
	glfwGetFramebufferSize(m_window, &s.w, &s.h);
	return s;
}

void Window::setTitle(const std::string& title) 
{ glfwSetWindowTitle(m_window, title.c_str()); }

void Window::setVsync(bool enabled) {

	m_vsync = enabled;
	glfwSwapInterval(enabled ? 1 : 0);
}