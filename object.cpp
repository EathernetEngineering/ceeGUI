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

#include <object_impl.h>

#include <algorithm>

namespace cee::gui {
	std::shared_ptr<Context> Object::Impl::s_Context = nullptr;

	Object::Impl::Impl(Object &obj) : m_Object(obj) {
	}

	Size Object::Impl::Measure(const Constraints &c) {
		if (!m_Enabled)
			return { 0.f, 0.f };

		m_Desired = m_Object.OnMeasure(c);
		return m_Desired;
	}

	void Object::Impl::Arrange(const Rect &rect, const Rect &parentAbsRect) {
		if (!m_Enabled)
			return;

		m_Rect = rect;
		m_AbsoluteRect = {
			parentAbsRect.x + rect.x,
			parentAbsRect.y + rect.y,
			rect.w,
			rect.h
		};
		m_Object.OnArrange();
	}

	void Object::Impl::RenderTree() {
		if (!m_Enabled)
			return;

		if (m_ShouldShow) {
			if (m_Object.HasClip()) {
				auto clip = m_Object.Clip();
				s_Context->PushClip({ clip.x, clip.y, clip.w, clip.h });
			}
			if (m_Object.HasTransform()) {
				s_Context->PushTransform(m_Object.Transform());
			}
			m_Object.OnRender();
		}

		m_Object.RenderChildren();

		if (m_ShouldShow) {
			if (m_Object.HasTransform()) {
				s_Context->PopTransform();
			}
			if (m_Object.HasClip()) {
				s_Context->PopClip();
			}
		}
	}

	void Object::Impl::SetContext(std::shared_ptr<Context> ctx) {
		s_Context = ctx;
	}

	void Object::Impl::ResetContext() {
		s_Context.reset();
	}

	void Object::ImplDeleter::operator()(Impl *p) {
		delete p;
	}

	Object::Object()
	 : m_Impl(new Impl(*this)) { }

	Object::~Object() {
		if (HasChildren()) {
			for (auto &child : m_Impl->Children()) {
				child->m_Impl->Parent().reset();
			}
		}
	}

	void Object::Enable(bool enabled) {
		m_Impl->Enabled(enabled);
	}

	void Object::Show(bool show) {
		m_Impl->Show(show);
	}

	bool Object::IsEnabled() const {
		return m_Impl->Enabled();
	}

	bool Object::IsShown() const {
		return m_Impl->Show();
	}

	void Object::AddChild(std::shared_ptr<Object> child) {
		if (child.get() == this)
			throw ObjectError(m_DebugName, "object cannot be it's own parent");
		if (CanHaveChildren() == false)
			throw ObjectError(m_DebugName, "object cannot have children");

		m_Impl->Children().push_back(child);
		child->m_Impl->Parent(weak_from_this());
	}

	void Object::RemoveChild(std::shared_ptr<Object> child) {
		if (CanHaveChildren() == false) {
			throw ObjectError(m_DebugName, "Object cannot have children");
		}
		auto it = std::find(m_Impl->Children().begin(), m_Impl->Children().end(), child);
		if (it != m_Impl->Children().end()) {
			(*it)->m_Impl->Parent().reset();
			m_Impl->Children().erase(it);
		}
	}

	bool Object::HasChildren() const {
		return m_Impl->HasChildren();
	}

	void Object::RenderChildren() {
		for (const auto &child : m_Impl->Children()) {
			child->m_Impl->RenderTree();
		}
	}

	bool Object::HitTest(float x, float y) const {
		if (x >= m_Impl->AbsRect().x &&
				y >= m_Impl->AbsRect().y &&
				x <= m_Impl->AbsRect().x + m_Impl->AbsRect().w &&
				y <= m_Impl->AbsRect().y + m_Impl->AbsRect().h)
			return true;
		return false;
	}

	std::shared_ptr<Object> Object::FindObject(float x, float y) {
		for (auto it = m_Impl->Children().rbegin();
				it != m_Impl->Children().rend();
				it++) {
			auto obj = (*it)->FindObject(x, y);
			if (obj)
				return obj;
		}
		if (HitTest(x, y))
			return shared_from_this();
		return nullptr;
	}

	std::shared_ptr<const Object> Object::FindObject(float x, float y) const {
		for (auto it = m_Impl->Children().crbegin();
				it != m_Impl->Children().crend();
				it++) {
			auto obj = (*it)->FindObject(x, y);
			if (obj)
				return obj;
		}
		if (HitTest(x, y))
			return shared_from_this();
		return nullptr;
	}

	EventResult Object::OnEvent(InputEvent &e) {
		if (m_Impl->Parent().expired())
			return EVENT_IGNORED;
		return m_Impl->Parent().lock()->OnEvent(e);
	}

	EventResult Object::OnUIEvent(UIEvent &e) {
		if (m_Impl->Parent().expired())
			return EVENT_IGNORED;
		return m_Impl->Parent().lock()->OnUIEvent(e);
	}
}

