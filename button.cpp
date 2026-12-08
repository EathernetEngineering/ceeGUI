/*
 * ceeGUI
 * Copyright (C) 2026 Chloe Eather
 *
 * This program is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <cee/gui/button.h>
#include <object_impl.h>

namespace cee::gui {
	Button::Button(float width, float height, ButtonCallback callback)
	 : m_Callback(callback) {
		m_Impl->Desired({ width, height });
	}
	Button::Button(float width, float height, const Color &color, ButtonCallback callback)
	 : m_Color(color), m_Callback(callback) {
		m_Impl->Desired({ width, height });
	}

	Button::Button(float width, float height, const Color &color, const Color &borderColor, ButtonCallback callback)
	 : m_Color(color), m_BorderColor(borderColor), m_Callback(callback) {
		m_Impl->Desired({ width, height });
	}

	void Button::AddChild(std::shared_ptr<Object> child) {
		if (HasChildren())
			throw GUIError(GetDebugName(), "Already has child, only one is allowed");
		Object::AddChild(child);
	}

	void Button::Resize(float width, float height) {
		m_Impl->Desired({ width, height });
	}

	Size Button::GetSize() const {
		return m_Impl->Desired();
	}

	Rect Button::Clip() const {
		return m_Impl->AbsRect();
	}

	Size Button::OnMeasure(const Constraints &c) {
		if (HasChildren())
			return GetImpl(m_Impl->Children().front().get())->Measure(c);
		return m_Impl->Desired();
	}

	void Button::OnArrange() {
		Rect childRect = {
			0.f, 0.f,
			m_Impl->AbsRect().w, m_Impl->AbsRect().h
		};
		auto child = m_Impl->Children().front();
		GetImpl(child.get())->Arrange(childRect, m_Impl->AbsRect());
	}

	void Button::OnRender() {
		m_Impl->Ctx().UseShader(Context::GuiShader::Flat);
		Color color = m_Color;
		if (m_Pressed) {
			color.r *= 0.8f;
			color.g *= 0.8f;
			color.b *= 0.8f;
		}
		m_Impl->Ctx().DrawRect(m_Impl->AbsRect(), color);
		if (m_Hovered || m_Pressed)
			m_Impl->Ctx().DrawBorders(m_Impl->AbsRect(), 2.0f, m_BorderColor);
	}

	EventResult Button::OnEvent(InputEvent &e) {
		if (e.GetType() == EventType::MouseButtonDown) {
			m_Pressed = true;
			m_Impl->Ctx().CaptureCursorFocus(shared_from_this());
			return EVENT_HANDLED;
		} else if (e.GetType() == EventType::MouseButtonUp) {
			auto buttonUpEvent = reinterpret_cast<MouseButtonUpEvent&>(e);
			if (m_Pressed) {
				m_Impl->Ctx().ReleaseCursorFocus();
				if (HitTest(buttonUpEvent.GetX(), buttonUpEvent.GetY())) {
					if (m_Callback)
						m_Callback(shared_from_this());
					m_Pressed = false;
					return EVENT_HANDLED;
				}
			}
			m_Pressed = false;
		}
		return Object::OnEvent(e);
	}

	EventResult Button::OnUIEvent(UIEvent &e) {
		if (e.GetType() == EventType::FocusGained) {
			m_Hovered = true;
		} else if (e.GetType() == EventType::FocusLost) {
			m_Hovered = false;
		}
		return Object::OnUIEvent(e);
	}
}

