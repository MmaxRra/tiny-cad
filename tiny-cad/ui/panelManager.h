#pragma once

#include <array>
#include <vector>

#include "../render/batch2d.h"
#include "panelType.h"
#include "panel.h"
#include "theme.h"

// TODO: Add isOpen, toggle, open, close .. to the panels and handle thru Entry.isOpen.. 
// TODO: Add only updating / drawing to a panel if its open,, skip all: isOpen = false..

class Font;
class PanelManager {

public:

	// takes a theme defining the style for all panels held by the manager
	explicit PanelManager(const Theme& theme) : m_theme(theme) {}
	~PanelManager() = default;

	// adds a panel onto the vector of panels handled by manager
	void setPanel(PanelType type, Panel panel, bool open);

	bool update(const UIInput& input);						// update all panels (read polled i/o events)
	void draw(Batch2d& batch, const Font& font) const;		// draw all panels onto shared buffer batch stored in Batch2d object (2d-overlay)

	void openPanel(PanelType type);
	void closePanel(PanelType type);
	void togglePanel(PanelType type);

	bool isOpen(PanelType type) const { return drawOrderIndex(type) != -1; }

private:

	std::array<Panel, (size_t)PanelType::count> m_panels;   // panels
	std::vector<PanelType> m_drawOrder;						// panel draw order
	const Theme& m_theme;									// theme defined for panels

	PanelType  m_interactiveType = PanelType::count;		// index of panel last interacted with
	bool m_isDragging = false;								// is panel being draged by its header?
	// bool m_isFocused  = false;   

	glm::vec2 m_dragOffset{ 0.0f };							// related to mouse_dt


	Panel& panel(PanelType t)			  { return m_panels[(size_t)t]; }
	const Panel& panel(PanelType t) const { return m_panels[(size_t)t]; }

	int drawOrderIndex(PanelType type) const;
};