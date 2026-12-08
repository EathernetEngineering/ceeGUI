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

#ifndef CEE_GUI_BUTTON_H_
#define CEE_GUI_BUTTON_H_

#include <cee/gui/widget.h>

#include <functional>

namespace cee::gui {
	using ButtonCallback = std::function<void(std::shared_ptr<Object> obj)>;

	class Button : public Widget {
	protected:
		Button(float width, float height, ButtonCallback callback = {});
		Button(float width, float height, const Color &color, ButtonCallback callback = {});
		Button(float width, float height, const Color &color, const Color &borderColor, ButtonCallback callback = {});

	public:
		virtual ~Button() = default;

		virtual void AddChild(std::shared_ptr<Object> child) override;

		virtual EventResult OnEvent(InputEvent &e) override;

		void Resize(float width, float height);
		Size GetSize() const;
		void SetColor(const Color& color) { m_Color = color; }
		void SetBorderColor(const Color& color) { m_BorderColor = color; }
		void SetCallback(ButtonCallback cb) { m_Callback = cb; }

	protected:
		virtual bool HasClip() const override { return true; }
		virtual Rect Clip() const override;

		virtual Size OnMeasure(const Constraints &c) override;
		virtual void OnArrange() override;
		virtual void OnRender() override;
		virtual EventResult OnUIEvent(UIEvent &e) override;

		virtual bool CanHaveChildren() const override { return true; }

	private:
		Color m_Color{ 0.8f, 0.8f, 0.8f, 1.0f };
		Color m_BorderColor{ 1.0f, 1.0f, 1.0f, 1.0f };
		ButtonCallback m_Callback;
		bool m_Hovered = false;
		bool m_Pressed = false;

	public:
		friend class Object;
	};
}

#endif

