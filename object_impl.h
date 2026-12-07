/*
 * ceeGUI
 * Copyright (C) 2025 2026 Chloe Eather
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

#ifndef CEE_GUI_OBJECT_IMPL_H_
#define CEE_GUI_OBJECT_IMPL_H_

#include <cee/gui/object.h>
#include <context/context.h>

namespace cee::gui {
	class Object::Impl {
	public:
		Impl(Object &obj);

		Size Measure(const Constraints &c);
		void Arrange(const Rect &rect, const Rect &parentAbsRect);
		void RenderTree();

		Size GetDesired() const { return m_Desired; }
		Rect GetRect() const { return m_Rect; }
		Rect GetAbsoluteRect() const { return m_AbsoluteRect; }

		Context &Ctx() {
			if (s_Context == nullptr)
				throw GUIError(m_Object.GetDebugName(), "Context not set");
			return *s_Context;
		};

		const Context &Ctx() const {
			if (s_Context == nullptr)
				throw GUIError(m_Object.GetDebugName(), "Context not set");
			return *s_Context;
		};

		bool Enabled() const { return m_Enabled; }
		bool Enabled(bool enabled) { return (m_Enabled = enabled); }

		bool Show() const { return m_ShouldShow; }
		bool Show(bool show) { return (m_ShouldShow = show); }

		bool LayoutStale() const { return m_LayoutStale; }
		void NewLayoutSet() { m_LayoutStale = false; }
		void InvalidateLayout() { m_LayoutStale = true; }

		std::weak_ptr<Object> Parent() { return m_Parent; }
		std::weak_ptr<const Object> Parent() const { return m_Parent; }
		std::weak_ptr<Object> Parent(std::weak_ptr<Object> parent) { return (m_Parent = parent); }

		std::vector<std::shared_ptr<Object>> &Children() { return m_Children; }
		const std::vector<std::shared_ptr<Object>> &Children() const { return m_Children; }
		bool HasChildren() { return m_Children.size() > 0; }

		Size &Desired() { return m_Desired; }
		const Size &Desired() const { return m_Desired; }
		Size &Desired(const Size &size) { return (m_Desired = size); }

		Rect &RelRect() { return m_Rect; }
		const Rect &RelRect() const { return m_Rect; }
		Rect &RelRect(const Rect &rect) { return (m_Rect = rect); }

		Rect &AbsRect() { return m_AbsoluteRect; }
		const Rect &AbsRect() const { return m_AbsoluteRect; }
		Rect &AbsRect(const Rect &rect) { return (m_AbsoluteRect = rect); }

	public:
		static void SetContext(std::shared_ptr<Context> ctx);
		static void ResetContext();

	private:
		bool m_Enabled = true;
		bool m_ShouldShow = false;
		bool m_LayoutStale = true;
		std::weak_ptr<Object> m_Parent;
		std::vector<std::shared_ptr<Object>> m_Children;

		Size m_Desired{};
		Rect m_Rect{};
		Rect m_AbsoluteRect{};

	private:
		Object &m_Object;

	private:
		static std::shared_ptr<Context> s_Context;
	};
}

#endif

