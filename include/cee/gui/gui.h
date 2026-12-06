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
#include <cee/gui/widget.h>
#include <cee/log/log.h>

#include <memory>

namespace cee::gui {
	typedef void(*GLProc)(void);
	using GetProcAddressFn = std::function<GLProc(const char *name)>;

	namespace details {
		int PrepareObject(void *pImpl);
	}

	int InitOpenGL(GetProcAddressFn proc);
	int Init(log::DispatcherRef logDispatcher, log::Level logLevel);
	void Shutdown();

	void AddFont(std::shared_ptr<font::Font> font);

	void SetRootNode(Widget *node);

	template<typename T, typename... Args>
	requires std::derived_from<T, Object>
	std::unique_ptr<T> CreateObject(Args &&...args) {
		std::unique_ptr<T> node(new T(std::forward<Args>(args)...));
		Object *pNode = dynamic_cast<Object *>(node.get());
		int result = details::PrepareObject(pNode->m_Impl.get());
		if (result) {
			throw GUIError(node->GetDebugName(), "Failed to prepare node {}");
		}
		return node;
	}

	int BeginFrame(const Size &viewport);
	int Render(const Size &viewport);
	void EndFrame();
	int OnEvent(InputEvent& e);
}

#endif

