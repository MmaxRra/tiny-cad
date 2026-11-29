#pragma once

#include <glad/glad.h>

// all app specific headers used
#include "../render/partRenderer.h"
#include "../render/axisLines.h"
#include "../core/frameTimer.h"
#include "../cad/primitives.h"
#include "../render/camera.h"
#include "../render/shader.h"
#include "../render/grid.h"
#include "../render/mesh.h"
#include "../core/input.h"

#include "../ui/panelManager.h"
#include "../render/batch2d.h"
#include "../render/texture.h"
#include "../render/font.h"
#include "../ui/theme.h"
#include "views.h"

class Window;
class App {

public:

	// NOTE: No deconstruction is handled specificly by App, 
	//		 instead deconstruction should where needed be implemented
	//       in the h/cpp files directly 
	explicit App(Window& window);
	~App() = default;

	App(const App&) = delete;
	App& operator=(const App&) = delete;

	// main app entry,, called by main() after 
	// initalisation of app
	void run();

private:

	void update(float dt);
	void render(int width, int height);
	void everySecond();

	static constexpr glm::vec3 BoxSize{ 40.0f, 20.0f, 30.0f };

	Font    m_font{ "Inter-Regular.ttf", 18.0f };
	Texture m_iconReset{ "icons/test.png" };

	Window&      m_window;					// the window created using Window class in main()
	Camera	     m_camera;					// camera with specified controlls defined in its class

	FrameTimer	 m_timer;					// frame counter, derives dt for later animating / simulating
	Input		 m_input;					// input callbacks / retriver 

	AxisLines    m_axes;					// class used for drawing axis lines (not in use)
	GridRenderer m_grid;					// class used for drawing grids

	Batch2d      m_overlay;					// overlay inwhich all 2d is drawn upon
	Theme		 m_theme = ThemeDark();		// gui theme (stores gui styling as a struct) 
	PanelManager m_panels{ m_theme };		// panelmanager storing/updating and handling all gui panel views
	
	PartRenderer m_part;					// class used for drawing the part (not its creation)
	Mesh         m_partMesh;				// class used for drawing the part as an mesh derived from part 
	glm::mat4    m_partModel;				// in world position for the part

	void testCallbackA();
	void testCallbackB();
};