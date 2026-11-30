
#include "panelManager.h"
#include <algorithm>

void PanelManager::setPanel(PanelType type, Panel panel, bool open) {

	m_panels[(size_t)type] = std::move(panel);
	if (open) m_drawOrder.push_back(type);
}

void PanelManager::openPanel(PanelType type) {

	m_drawOrder.erase(std::remove(m_drawOrder.begin(), m_drawOrder.end(), type), m_drawOrder.end());
	m_drawOrder.push_back(type);
}

void PanelManager::closePanel(PanelType type)	{

	m_drawOrder.erase(std::remove(m_drawOrder.begin(), m_drawOrder.end(), type), m_drawOrder.end());
	if (m_isDragging && m_interactiveType == type) m_isDragging = false;
}

void PanelManager::togglePanel(PanelType type) {

	if (isOpen(type)) closePanel(type);
	else              openPanel(type);
}

int PanelManager::drawOrderIndex(PanelType type) const {

	auto it = std::find(m_drawOrder.begin(), m_drawOrder.end(), type);
	if (it == m_drawOrder.end()) return -1;
	return (int)(it - m_drawOrder.begin());
}

bool PanelManager::update(const UIInput& input) {

	int hovered = -1;
	for (int i = (int)m_drawOrder.size() - 1; i >= 0; --i) {

		PanelType t = m_drawOrder[i];
		if (panel(t).wantsClose()) {

			panel(t).clearWantsClose();
			closePanel(t);
		}
		
		if (panel(t).contains(input.mouse)) {
			
			hovered = i;
			break;
		}
	}

	if (input.pressed && hovered != -1) {
		
		std::rotate(m_drawOrder.begin() + hovered, m_drawOrder.begin() + hovered + 1, m_drawOrder.end());
		
		hovered = (int)m_drawOrder.size() - 1;
		m_interactiveType = m_drawOrder[hovered];
		
		Panel& p = panel(m_interactiveType);
		if (p.isDraggable && !p.headerButtonHovered() && p.headerContains(input.mouse, m_theme)) {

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

	for (PanelType t : m_drawOrder) {

		if (panel(t).sizeRule) panel(t).setSize(panel(t).sizeRule(input.screenSize));
		panel(t).applyAnchor(input.screenSize);
		panel(t).clampTo(input.screenSize);
	}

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

void PanelManager::draw(Batch2d& batch, const Font& font) const { 
	
	for (PanelType t : m_drawOrder) {

		if (drawOrderIndex(t) == -1) continue;
		panel(t).draw(batch, font, m_theme);
	}
}