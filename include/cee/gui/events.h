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

#ifndef CEE_GUI_EVENTS_H_
#define CEE_GUI_EVENTS_H_

#include <cee/gui/keycodes.h>

namespace cee::gui {
	enum EventCategory {
		INPUT_EVENT    = (1 << 1),
		MOUSE_EVENT    = (1 << 2),
		KEYBOARD_EVENT = (1 << 3),
	};

	enum class EventType {
		MouseMoved = 0, MouseButtonDown, MouseButtonUp, MouseScroll,
		KeyDown, KeyTyped, KeyUp, KeyRepeat,
	};

	class InputEvent {
	public:
		virtual EventCategory GetCategory() const = 0;
		virtual EventType GetType() const = 0;

		bool IsHandled() const { return m_Handled; }
		void SetHandled(bool handled) { m_Handled = handled; }

	private:
		bool m_Handled = false;
	};

	class UIEvent {
	public:
		virtual EventCategory GetCategory() = 0;
		virtual EventType GetType() = 0;

		bool IsHandled() const { return m_Handled; }
		void SetHandled(bool handled) { m_Handled = handled; }

	private:
		bool m_Handled = false;
	};

	class MouseMovedEvent : public InputEvent {
	public:
		MouseMovedEvent(float x, float y)
		 : m_X(x), m_Y(y) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::MouseMoved;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::MouseMoved;
		}

		float GetX() const { return m_X; }
		float GetY() const { return m_Y; }

	private:
		const float m_X, m_Y;
	};

	class MouseButtonDownEvent : public InputEvent {
	public:
		MouseButtonDownEvent(MouseButton button)
		 : m_Button(button) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::MouseButtonDown;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::MouseButtonDown;
		}

		MouseButton GetButton() const { return m_Button; }

	private:
		const MouseButton m_Button;
	};

	class MouseButtonUpEvent : public InputEvent {
	public:
		MouseButtonUpEvent(MouseButton button)
		 : m_Button(button) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::MouseButtonUp;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::MouseButtonUp;
		}

		MouseButton GetButton() const { return m_Button; }

	private:
		const MouseButton m_Button;
	};

	class MouseScrolledEvent : public InputEvent {
	public:
		MouseScrolledEvent(float x, float y)
		 : m_X(x), m_Y(y) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::MouseScroll;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::MOUSE_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::MouseScroll;
		}

		float GetX() const { return m_X; }
		float GetY() const { return m_Y; }

	private:
		const float m_X, m_Y;
	};

	class KeyDownEvent : public InputEvent {
	public:
		KeyDownEvent(Key button)
		 : m_Button(button) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::KeyDown;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::KeyDown;
		}

		Key GetButton() const { return m_Button; }

	private:
		const Key m_Button;
	};

	class KeyTypedEvent : public InputEvent {
	public:
		KeyTypedEvent(Key button)
		 : m_Button(button) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::KeyTyped;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::KeyTyped;
		}

		Key GetButton() const { return m_Button; }

	private:
		const Key m_Button;
	};

	class KeyUpEvent : public InputEvent {
	public:
		KeyUpEvent(Key button)
		 : m_Button(button) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::KeyUp;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::KeyUp;
		}

		Key GetButton() const { return m_Button; }

	private:
		const Key m_Button;
	};

	class KeyRepeatEvent : public InputEvent {
	public:
		KeyRepeatEvent(Key button, int count)
		 : m_Button(button), m_Count(count) {
		}

	public:
		virtual EventCategory GetCategory() const override {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		virtual EventType GetType() const override {
			return EventType::KeyRepeat;
		}

		static EventCategory StaticGetCategory() {
			return EventCategory(EventCategory::INPUT_EVENT | EventCategory::KEYBOARD_EVENT);
		}

		static EventType StaticGetType() {
			return EventType::KeyRepeat;
		}

		Key GetButton() const { return m_Button; }
		int GetCount() const { return m_Count; }

	private:
		const Key m_Button;
		const int m_Count;
	};
}

#endif

