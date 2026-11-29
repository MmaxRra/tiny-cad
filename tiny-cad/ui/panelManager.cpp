
#include "panelManager.h"
#include <algorithm>

void PanelManager::setPanel(PanelType type, Panel panel) {

	m_panels[(size_t)type].panel = std::move(panel);
	m_drawOrder.push_back(type);
}

bool PanelManager::update(const UIInput& input) {

	int hovered = -1;
	for (int i = (int)m_drawOrder.size() - 1; i >= 0; --i) {
		
		if (panel(m_drawOrder[i]).contains(input.mouse)) {
			
			hovered = i;
			break;
		}
	}

	if (input.pressed && hovered != -1) {
		
		std::rotate(m_panels.begin() + hovered, m_panels.begin() + hovered + 1, m_panels.end());
		
		hovered = (int)m_drawOrder.size() - 1;
		m_interactiveType = m_drawOrder[hovered];
		
		Panel& p = panel(m_interactiveType);
		if (p.headerContains(input.mouse, m_theme)) {

			m_isDragging = true;
			m_dragOffset = p.getPosition() - input.mouse;
		}
	}

	if (m_isDragging && input.held) {
		
		panel(m_interactiveType).setPosition(input.mouse + m_dragOffset);
	}

	if (input.released) {

		m_isDragging = false;
	}

	for (PanelType t : m_drawOrder) panel(t).clampTo(input.screenSize);

	bool      clicked = false;
	PanelType clickedType{};
	int       clickedElement = -1;

	for (int i = 0; i < (int)m_drawOrder.size(); ++i) {

		bool mouseOver = (i == hovered) && !m_isDragging;
		int e = panel(m_drawOrder[i]).update(input, mouseOver, m_theme);
		if (e != -1) { clicked = true; clickedType = m_drawOrder[i]; clickedElement = e; }
	}

	if (clicked) {

		std::function<void()> onClick = panel(clickedType).getOnClick(clickedElement);
		if (onClick) onClick();
	}

	return hovered != -1 || m_isDragging;
}

void PanelManager::draw(Batch2d& batch, const Font& font) const { for (PanelType t : m_drawOrder) panel(t).draw(batch, font, m_theme); }