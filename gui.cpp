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

#include <cee/gui/gui.h>
#include <context/glLoader.h>
#include <cee/core/profiler.h>
#include <object_impl.h>

#include <memory>

namespace cee::gui {
	class RootNode : public Object {
	public:
		RootNode() { }

		inline void SetChild(std::shared_ptr<Object> child) {
			if (HasChildren()) {
				auto child = GetChild();
				GetImpl(this)->Ctx().GetLogger().Warning("Replacing root node \"{}\" with \"{}\"",
						child->GetDebugName(), GetDebugName());
				RemoveChild(child);
			}
			AddChild(child);
		}

		inline std::shared_ptr<Object> GetChild() {
			if (!HasChildren())
				return nullptr;
			return GetImpl(this)->Children().front();
		}

		inline std::shared_ptr<const Object> GetChild() const {
			if (!HasChildren())
				return nullptr;
			return GetImpl(this)->Children().front();
		}

		void SetClip(const Rect &clip) { m_Clip = clip; }

		void StartMeasure(float x, float y, float w, float h) {
			m_Impl->Measure({ x, y, w, h});
		}

		void StartArrange(const Rect &viewportRect) {
			m_Impl->Arrange(viewportRect, viewportRect);
		}

		void StartRender() {
			m_Impl->RenderTree();
		}

	protected:
		virtual bool HasClip() const override { return true; }
		virtual Size Transform() const override { return { 0.f, 0.f }; }
		virtual bool HasTransform() const override { return true; }
		virtual Rect Clip() const override { return m_Clip; }

		virtual Size OnMeasure(const Constraints &c) override {
			auto child = GetChild();
			if (!child)
				return { 0.f, 0.f };
			return GetImpl(child.get())->Measure(c);
		}

		virtual void OnArrange() override {
			auto child = GetChild();
			if (!child)
				return;
			GetImpl(child.get())->Arrange(m_Impl->RelRect(), m_Impl->AbsRect());
		}

		virtual bool CanHaveChildren() const override { return true; }

	private:
		Rect m_Clip;
	};

	std::atomic<int> Application::s_InstanceCount{ 0 };
	std::shared_ptr<class Context> Application::s_Context{ nullptr };

	int InitOpenGL(GetProcAddressFn proc) {
		return LoadProcs(proc);
	}
	Application::Application(log::DispatcherRef logDispatcher, log::Level logLevel) {
		if (!s_Context) {
			s_Context = Context::Create(logDispatcher, logLevel);
			Object::Impl::SetContext(s_Context);
		}
		
		m_RootNode = std::shared_ptr<Object>(new RootNode());
		if (m_RootNode == nullptr)
			throw GUIError("rootNode", "Failed to create root for GUI");
		m_RootNode->SetDebugName("rootNode");
		++s_InstanceCount;
	}

	Application::~Application() {
		--s_InstanceCount;
		m_RootNode.reset();
		if (s_InstanceCount <= 0) {
			Object::Impl::ResetContext();
			s_Context.reset();
		}
	}

	void Application::SetRoot(std::shared_ptr<Object> obj) {
		if (!obj)
			throw core::InvalidParameter("GUI Root cannot be nullptr");
		dynamic_cast<RootNode *>(m_RootNode.get())->SetChild(obj);
	}

	int Application::BeginFrame(const Rect &viewport) {
		s_Context->BeginFrame();
		dynamic_cast<RootNode *>(m_RootNode.get())->SetClip(viewport);
		s_Context->SetViewport(viewport);
		return 0;
	}

	int Application::Render(const Rect &viewport) {
		PROFILE_SCOPE("GUI frame");
		Rect viewportRect = { 0.f, 0.f, viewport.w, viewport.h };
		RootNode &root = dynamic_cast<RootNode&>(*m_RootNode);
		{
			PROFILE_SCOPE("GUI Measure");
			root.StartMeasure(0.f, 0.f, viewport.w, viewport.h);
		}
		{
			PROFILE_SCOPE("GUI Arrange");
			root.StartArrange(viewportRect);
		}
		{
			PROFILE_SCOPE("GUI Draw");
			s_Context->UseShader(Context::GuiShader::Flat);
			s_Context->SetUniform(Context::GuiShader::Flat,    "uProj", s_Context->GetProjection());
			s_Context->SetUniform(Context::GuiShader::Text,    "uProj", s_Context->GetProjection());
			s_Context->SetUniform(Context::GuiShader::Texture, "uProj", s_Context->GetProjection());
			root.StartRender();
			s_Context->Flush();
		}
		return 0;
	}

	void Application::EndFrame() {
		s_Context->EndFrame();
	}

	EventResult Application::OnEvent(InputEvent& e) {
		EventResult result = EVENT_IGNORED;
		switch (e.GetType()) {
			case EventType::MouseMoved: {
				auto me = dynamic_cast<MouseMovedEvent&>(e);
				std::shared_ptr<Object> obj = m_RootNode->FindObject(me.GetX(), me.GetY());
				std::shared_ptr<Object> focused;
				if (!m_Focused.expired())
					focused = m_Focused.lock();
				if (obj && obj.get() != focused.get()) {
					if (focused) {
						FocusLostEvent focusEvent(focused);
						result = focused->OnUIEvent(focusEvent);
					}
					m_Focused = obj;
					FocusGainedEvent focusEvent(obj);
					result = obj->OnUIEvent(focusEvent);
				}
			} break;

			case EventType::MouseButtonDown: {
				auto be = dynamic_cast<MouseButtonDownEvent&>(e);
				std::shared_ptr<Object> obj = m_RootNode->FindObject(be.GetX(), be.GetY());
				result = s_Context->ForwardEvent(e, obj);
				if (obj) {
					result = obj->OnEvent(e);
				}
			} break;

			case EventType::MouseButtonUp: {
				auto be = dynamic_cast<MouseButtonUpEvent&>(e);
				std::shared_ptr<Object> obj = m_RootNode->FindObject(be.GetX(), be.GetY());
				result = s_Context->ForwardEvent(e, obj);
				if (obj) {
					if (result != EVENT_IGNORED) {
						obj->OnEvent(e);
						break;
					}
					result = obj->OnEvent(e);
				}
			} break;

			case EventType::MouseScroll: {
				auto be = dynamic_cast<MouseScrolledEvent&>(e);
				std::shared_ptr<Object> obj = m_RootNode->FindObject(be.GetCursorX(), be.GetCursorY());
				result = s_Context->ForwardEvent(e, obj);
				if (obj) {
					if (result != EVENT_IGNORED) {
						obj->OnEvent(e);
						break;
					}
					result = obj->OnEvent(e);
				}
			} break;

			case EventType::KeyTyped: {
				result = s_Context->ForwardEvent(e, nullptr);
			} break;

			default:
				break;
		}
		return result;
	}
}

