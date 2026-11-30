
#include "panel.h"
#include "../render/font.h"

Panel::Panel(float x, float y, float w, float h, const std::string& title)
	: m_title(title), m_pos(x, y), m_size(w, h) {}

void Panel::addElement(glm::vec2 pos, glm::vec2 size, const std::string& label, std::function<void()> onClick) {

	Element e;

	e.pos = pos;
	e.size = size;
	e.label = label;

	e.onClick = std::move(onClick);
	m_elements.push_back(std::move(e));
}

void Panel::clampTo(glm::vec2 screenSize) {

	glm::vec2 maxPos = glm::max(screenSize - m_size, glm::vec2(0.0f));
	m_pos = glm::clamp(m_pos, glm::vec2(0.0f), maxPos);
}

glm::vec2 Panel::getPosition() const { return m_pos; }
void Panel::setPosition(glm::vec2 pos) { m_pos = pos; }

void Panel::applyAnchor(glm::vec2 screenSize) {
	
	switch (anchor) {
		
		case Anchor::None: break;   
		case Anchor::BottomCenter:
		
			m_pos.x = (screenSize.x - m_size.x) * 0.5f + anchorOffset.x;
			m_pos.y = screenSize.y - m_size.y - anchorOffset.y;
			break;
	}
}

bool Panel::contains(glm::vec2 p) const {

	return p.x >= m_pos.x && p.x < m_pos.x + m_size.x
		&& p.y >= m_pos.y && p.y < m_pos.y + m_size.y;
}

bool Panel::headerContains(glm::vec2 p, const Theme& theme) const {

	return p.x >= m_pos.x && p.x < m_pos.x + m_size.x
		&& p.y >= m_pos.y && p.y < m_pos.y + theme.headerHeight;
}

void Panel::layoutHeader(const Theme& theme) {

	m_headerButtons.clear();
	if (!hasHeader) return;

	const float s = theme.headerHeight;   // header buttons are squares the height of the header

	if (isClosable) {

		Element close;
		close.pos = { m_size.x - s, 0.0f };			// right end of the header
		close.size = { s, s };
		close.icon.texture = theme.closeIcon;
		close.label = theme.closeIcon ? "" : "x";   // font fallback without an icon
		close.style = ElementStyle::Danger;
		close.drawBackground = false;
		m_headerButtons.push_back(close);
	}

	// more header buttons later go here, placed further to the left (m_size.x - 2*s, ...)
}

int Panel::updateElements(const std::vector<Element>& list, int& hovered, int& pressed, glm::vec2 localMouse, const UIInput& input, bool allowHover) {

	hovered = -1;
	if (allowHover) {
		for (int i = 0; i < (int)list.size(); ++i)
			if (list[i].contains(localMouse)) { hovered = i; break; }
	}

	if (input.pressed && hovered != -1)
		pressed = hovered;

	int clicked = -1;
	if (input.released) {
		if (pressed != -1 && pressed == hovered) clicked = pressed;
		pressed = -1;
	}
	return clicked;
}


int Panel::update(const UIInput& input, bool mouseOver, const Theme& theme) {

	layoutHeader(theme);

	glm::vec2 local = input.mouse - m_pos;
	bool      inHeader = headerContains(input.mouse, theme);

	int headerClicked = updateElements(m_headerButtons, m_hoveredHeader, m_pressedHeader, local, input, mouseOver && inHeader);
	if (headerClicked == 0 && isClosable) m_wantsClose = true;   

	return updateElements(m_elements, m_hoveredElement, m_pressedElement, local, input, mouseOver && !inHeader);
}

void Panel::setIcon(int element, const Icon& icon) { m_elements[element].icon = icon; }

void Panel::drawElement(const Element& e, bool hovered, bool pressed, Batch2d& batch, const Font& font, const Theme& theme) const {

	// colors for this style and state
	glm::vec4 bg = theme.button;
	glm::vec4 icon = theme.icon;
	glm::vec4 text = theme.text;

	if (hovered && pressed) {
		
		bg = theme.buttonPressed;
		icon = theme.iconPressed;
	}
	else if (hovered) {
		
		bg = theme.buttonHover;
		icon = (e.style == ElementStyle::Danger) ? theme.danger : theme.iconHover;
		if (e.style == ElementStyle::Danger) text = theme.danger;
	}

	float ex = m_pos.x + e.pos.x;
	float ey = m_pos.y + e.pos.y;

	if (e.drawBackground) batch.rect(ex, ey, e.size.x, e.size.y, bg);

	bool hasIcon = e.icon.texture != 0;
	bool hasLabel = !e.label.empty();

	glm::vec2 iconSize = (e.icon.size.x > 0.0f) ? e.icon.size : glm::vec2(theme.iconSize);

	// icon: centered if alone, on the left if there's a label
	float iconRight = ex;
	if (hasIcon) {

		float ix = hasLabel ? ex + theme.padding : ex + (e.size.x - iconSize.x) * 0.5f;
		float iy = ey + (e.size.y - iconSize.y) * 0.5f;
		batch.texturedRect(ix, iy, iconSize.x, iconSize.y, e.icon.texture, e.icon.uvMin, e.icon.uvMax, icon);
		iconRight = ix + iconSize.x;
	}

	// label: centered if alone, right after the icon if there is one
	if (hasLabel) {

		float tx = hasIcon ? iconRight + theme.iconLabelGap : ex + (e.size.x - font.textWidth(e.label)) * 0.5f;
		float ty = ey + (e.size.y + font.size() * 0.7f) * 0.5f;
		font.drawText(batch, tx, ty, e.label, text);
	}
}

void Panel::draw(Batch2d& batch, const Font& font, const Theme& theme) const {

	// background
	batch.rect(m_pos.x, m_pos.y, m_size.x, m_size.y, theme.panelBg);

	batch.rect(m_pos.x - 1, m_pos.y - 1, m_size.x + 2, m_size.y + 2, theme.panelBorder);   // outline
	batch.rect(m_pos.x, m_pos.y, m_size.x, m_size.y, theme.panelBg);					   // body on top

	// header: strip, title, header buttons
	if (hasHeader) {

		batch.rect(m_pos.x, m_pos.y, m_size.x, theme.headerHeight, theme.panelHeader);

		float titleBaseline = m_pos.y + (theme.headerHeight + font.size() * 0.7f) * 0.5f;
		font.drawText(batch, m_pos.x + theme.padding, titleBaseline, m_title, theme.text);

		for (int i = 0; i < (int)m_headerButtons.size(); ++i) drawElement(m_headerButtons[i], i == m_hoveredHeader, i == m_pressedHeader, batch, font, theme);
	}

	// content elements
	for (int i = 0; i < (int)m_elements.size(); ++i) drawElement(m_elements[i], i == m_hoveredElement, i == m_pressedElement, batch, font, theme);
}
