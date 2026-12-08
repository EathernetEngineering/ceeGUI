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

#ifndef CEE_GUI_GUI_H_
#define CEE_GUI_GUI_H_

#include <cee/font/fonts.h>
#include <cee/gui/events.h>
#include <cee/gui/object.h>
#include <cee/log/log.h>

#include <atomic>
#include <functional>
#include <memory>

namespace cee::gui {
	typedef void(*GLProc)(void);
	using GLGetProcAddressFn = std::function<GLProc(const char *name)>;
	int InitOpenGL(GLGetProcAddressFn proc);

	class Application {
	public:
		Application(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel);
		~Application();

		void SetRoot(std::shared_ptr<Object> obj);

		int BeginFrame(const Rect &viewport);
		int Render(const Rect &viewport);
		void EndFrame();

		EventResult OnEvent(InputEvent &e);

	private:
		std::shared_ptr<Object> m_RootNode{};
		std::weak_ptr<Object> m_Focused{};

	private:
		static std::atomic<int> s_InstanceCount;
		static std::shared_ptr<class Context> s_Context;
	};
}

#endif

