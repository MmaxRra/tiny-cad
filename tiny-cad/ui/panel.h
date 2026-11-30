#pragma once

#include <glm/glm.hpp>
#include <functional>
#include <vector>
#include <string>

#include "../render/batch2d.h"
#include "uiInput.h"
#include "element.h"
#include "theme.h"

class Font;
class Panel {

public:

	Panel() = default;
	Panel(float x, float y, float w, float h, const std::string& title);
	~Panel() = default;

	enum class Anchor {
		None,
		BottomCenter
	};

	Anchor    anchor = Anchor::None;		 // None = free-floating (positioned by dragging)
	glm::vec2 anchorOffset{ 0.0f };			 // distance from the anchored edge, in pixels
	
	void applyAnchor(glm::vec2 screenSize);  // moves the panel to its anchored spot
	std::function<glm::vec2(glm::vec2 screen)> sizeRule;

	bool hasHeader = true;					 // title strip (also the drag handle)
	bool isClosable = true;					 // close button in the header (needs hasHeader)
	bool isDraggable = true;				 // can be moved by dragging the header

	void addElement(glm::vec2 pos, glm::vec2 size, const std::string& label, std::function<void()> onClick);	// append element into the list of elements held by panel
	void clampTo(glm::vec2 screenSize);																			// ensures panels are not able to be dragged outside of window

	glm::vec2 getPosition() const;																				// gets the panels current position on screen
	void setPosition(glm::vec2 pos);																			// sets panels position on screen
	
	bool contains(glm::vec2 p) const;																			// is point p (mouse) within panel contents area (input events)
	bool headerContains(glm::vec2 p, const Theme& theme) const;													// is point p (mouse) within headers area (drag)
	bool headerButtonHovered() const { return m_hoveredHeader != -1; }											// don't start a drag on a header button

	void      setSize(glm::vec2 size) { m_size = size; }
	glm::vec2 getSize() const		  { return m_size; }

	bool wantsClose() const { return m_wantsClose; }															// close button was clicked
	void clearWantsClose() { m_wantsClose = false; }

	int update(const UIInput& input, bool mouseOver, const Theme& theme);										// checks for input events triggered in panel
	void draw(Batch2d& batch, const Font& font, const Theme& theme) const;										// draw panels content into batch (2d-overlay) shared buffer

	void setIcon(int element, const Icon& icon);																// binds an image to an element
	const std::function<void()>& getOnClick(int element) const { return m_elements[element].onClick; }			// triggered at clicked element, returns its callback function

private:

	std::string m_title;					// panel title

	glm::vec2 m_pos{ 0.0f };				// panels position (screen pos 0, 0 being top left)
	glm::vec2 m_size{ 0.0f };				// size of panel

	std::vector<Element> m_elements;
	int m_hoveredElement = -1;				// index of content element hovered within panel
	int m_pressedElement = -1;				// index of content element pressed within panel

	std::vector<Element> m_headerButtons;
	int  m_hoveredHeader = -1;				// index of header element hovered within panel
	int  m_pressedHeader = -1;				// index of header element pressed within panel
	bool m_wantsClose = false;

	void layoutHeader(const Theme& theme);

	static int updateElements(const std::vector<Element>& list, int& hovered, int& pressed, glm::vec2 localMouse, const UIInput& input, bool allowHover);
	void drawElement(const Element& e, bool hovered, bool pressed, Batch2d& batch, const Font& font, const Theme& theme) const;
};