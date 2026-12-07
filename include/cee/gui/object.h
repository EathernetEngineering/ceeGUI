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

#ifndef CEE_GUI_OBJECT_H_
#define CEE_GUI_OBJECT_H_

#include <cee/gui/types.h>
#include <cee/gui/events.h>

#include <memory>
#include <string>

namespace cee::gui {
	class Object : public std::enable_shared_from_this<Object> {
	protected:
		class Impl;
		struct ImplDeleter {
			void operator()(Impl *p);
		};
		using ImplPtr = std::unique_ptr<Impl, ImplDeleter>;
		friend class Impl;

	protected:
		Object();
		virtual ~Object();

	public:
		void Enable(bool enabled);
		void Show(bool show);
		bool IsEnabled() const;
		bool IsShown() const;

		virtual void AddChild(std::shared_ptr<Object> child);
		void RemoveChild(std::shared_ptr<Object> child);
		bool HasChildren() const;

		virtual EventResult OnEvent(InputEvent &e);

		void SetDebugName(const std::string &name) { m_DebugName = name; }
		const std::string& GetDebugName() const { return m_DebugName; }

	protected:
		void RenderChildren();
		bool HitTest(float x, float y) const;
		std::shared_ptr<Object> FindObject(float x, float y);
		std::shared_ptr<const Object> FindObject(float x, float y) const;

		virtual bool HasClip() const { return false; }
		virtual bool HasTransform() const { return false; }
		virtual Size Transform() const { return { 0.f, 0.f }; }
		virtual Rect Clip() const { return { 0.0f, 0.0f, 0.0f, 0.0f }; }

		virtual Size OnMeasure(const Constraints &c) { return { 0.f, 0.f }; (void)c; }
		virtual void OnArrange() {}
		virtual void OnRender() {}
		virtual EventResult OnUIEvent(UIEvent &e);

		virtual bool CanHaveChildren() const { return false; }

		static Impl *GetImpl(Object *o) { return o->m_Impl.get(); }
		static const Impl *GetImpl(const Object *o) { return o->m_Impl.get(); }

	public:
		template<typename T, typename... Args>
		requires std::derived_from<T, Object>
		static std::shared_ptr<T> Create(Args &&...args) {
			std::shared_ptr<T> obj(new T(std::forward<Args>(args)...));
			return obj;
		}

	protected:
		std::string m_DebugName;
		ImplPtr m_Impl;

	public:
		friend class Application;
	};
}

#endif

