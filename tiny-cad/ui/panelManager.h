#pragma once

#include <vector>

#include "../render/batch2d.h"
#include "theme.h"
#include "panel.h"

class Font;
class PanelManager {

public:

	// takes a theme defining the style for all panels held by the manager
	explicit  PanelManager(const Theme& theme) : m_theme(theme) {}
	~PanelManager() = default;

	// adds a panel onto the vector of panels handled by manager
	Panel& addPanel(float x, float y, float w, float h, const std::string& title);

	bool update(const UIInput& input);					// update all panels (read polled i/o events)
	void draw(Batch2d& batch, const Font& font) const;	// draw all panels onto shared buffer batch stored in Batch2d object (2d-overlay)

private:

	std::vector<Panel> m_panels;		// panels
	const Theme& m_theme;				// theme defined for panels

	int  m_interactiveIndex = -1;		// index of panel last interacted with
	bool m_isDragging = false;			// is panel being draged by its header?
	// bool m_isFocused  = false;   

	glm::vec2 m_dragOffset{ 0.0f };		// related to mouse_dt
};