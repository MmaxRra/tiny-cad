#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdio>

// inits glfw and handels its termination 
// along with opening glfw error callbacks
class Platform {

public:

	Platform() {

		glfwSetErrorCallback(errorCallback);
		m_valid = glfwInit() == GLFW_TRUE;

		if (!m_valid) std::printf("[platform] glfwInit failed \n");
	}

	~Platform() {

		if (m_valid) glfwTerminate();
	}

	// Platform is non-copyable and non-moveable:
	// - cant create a new object from an existing one (constructors
	// - cant overwrite an existing object with another one (assignment
	// applies both to copying and to moving (ownership transfer

	Platform(const Platform&) = delete;             // copy constructor:  Platform b = a;            won't compile
	Platform& operator=(const Platform&) = delete;  // copy assignment:   b = a;                     won't compile
	Platform(Platform&&) = delete;                  // move constructor:  Platform b = std::move(a); won't compile
	Platform& operator=(Platform&&) = delete;       // move assignment:   b = std::move(a);          won't compile

	bool isValid() const { return m_valid; }

private:

	bool m_valid = false;

	static void errorCallback(int code, const char* description) 
	{ std::printf("[glfw] error %d: %s\n", code, description); }
};