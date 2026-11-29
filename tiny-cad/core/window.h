#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <string>

// root window configuration
struct WindowConfig {
	int width		  = 1280;
	int height		  = 720;
	std::string title = "tiny-cad";
	int samples		  = 4;		    // MSAA samples, 0 = off
	bool vsync		  = true;		
	bool debugContext = true;		// gl debug output
};

struct FramebufferSize {
	int w = 0, h = 0;

	bool isZero() const { return w == 0 || h == 0; }
	float aspect() const { return h > 0 ? (float)w / (float)h : 1.0f; }
};

// One OS window with its own OpenGL core context.
// Requires a live Platform (glfw instance) for its whole lifetime.

class Window {

public:

	// setting as const tells constructor not to modify the parameter (config)
	// passing WindowConfig as a references lets us not copy the whole structure at construction
	// default argument allows us to either pass a config or use the default intialised WindowConfig.
	// explicit makes sure a window isn't created in the background its only constructed directly it.
	explicit Window(const WindowConfig& config = {});
	~Window();

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;
	Window(Window&&) = delete;
	Window& operator=(Window&&) = delete;

	bool isValid() const { return m_window != nullptr; }

	bool shouldClose() const;
	void pollEvents();
	void waitEvents();
	void swapBuffers();

	FramebufferSize framebufferSize() const;

	void setTitle(const std::string& title);
	void setVsync(bool enabled);
	bool vsync() const { return m_vsync; }

	GLFWwindow* handle() const { return m_window; }

private:

	GLFWwindow* m_window = nullptr;
	bool		m_vsync  = true;
};