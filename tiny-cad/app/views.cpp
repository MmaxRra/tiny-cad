
#include "views.h"
#include <cstdio>

//Panel& testPanel = m_panels.addPanel(20.0f, 60.0f, 280.0f, 200.0f, "Test panel");
//testPanel.addElement({ 16.0f, 44.0f }, { 248.0f, 32.0f }, "Button A", [this]() { testCallbackA(); });
//testPanel.addElement({ 16.0f, 86.0f }, { 248.0f, 32.0f }, "Reset view", [this]() { testCallbackB(); });
//
//testPanel.addElement({ 16.0f, 128.0f }, { 36.0f, 36.0f }, "", [this]() { testCallbackB(); });
//testPanel.setIcon(2, { m_iconReset.id(),{ 0.0f, 0.0f },{ 1.0f, 1.0f },{ 20.0f, 20.0f } });
//
//m_panels.addPanel(340.0f, 120.0f, 240.0f, 180.0f, "Second panel");

namespace views {

	Panel buildTestPanel() {
		
		Panel p(20.0f, 60.0f, 280.0f, 200.0f, "test panel");
		p.addElement({ 16.0f, 44.0f }, { 248.0f, 32.0f }, "Button A", []() { std::printf("button A clicked\n"); });
		p.addElement({ 16.0f, 86.0f }, { 248.0f, 32.0f }, "Button B", []() { std::printf("button B clicked\n"); });

		return p;
	}
	
	Panel buildToolBarPanel(PanelManager& panels) {

		Panel p(0.0f, 0.0f, 0.0f, 62.0f, "ToolBar");

		p.hasHeader    = false;
		p.isDraggable  = false;
		p.anchor	   = Panel::Anchor::BottomCenter;
		p.anchorOffset = { 0.0f, 8.0f };
		p.sizeRule     = [](glm::vec2 screen) { return glm::vec2(glm::min(screen.x - 50.0f, 850.0f), 62.0f); };

		p.addElement({ 8.0f, 8.0f }, { 120.0f, 28.0f }, "Test panel", [&panels]() { panels.togglePanel(PanelType::TestPanel); });

		return p;
	}

	void buildAll(PanelManager& panels) {

		panels.setPanel(PanelType::ToolBar, buildToolBarPanel(panels), true);
		panels.setPanel(PanelType::TestPanel, buildTestPanel(), false);
	}
}