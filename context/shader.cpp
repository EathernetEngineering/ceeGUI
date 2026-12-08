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

#include <context/shader.h>

#if defined(CEE_GUI_BUILD_OPENGL) && CEE_GUI_BUILD_OPENGL == 1
#include <context/glShader.h>
#endif

namespace cee::gui {
	Shader::Shader(log::LoggerRef logger)
	 : m_Logger(logger) {
	}

	Shader::~Shader() {
	}

	std::unique_ptr<Shader> Shader::Create(GUIRenderingBackend backend,
			std::string_view vertSrc, std::string_view fragSrc,
			log::LoggerRef logger) {
		switch (backend) {
			case GUI_NO_RENDER:
				if (logger)
					logger->Error("Cannot create GUI shader with no renderer selected");
				throw core::UsageError("Cannot create GUI shader with no renderer selected");

			case GUI_OPENGL:
			case GUI_OPENGL_ES:
#if defined(CEE_GUI_BUILD_OPENGL) && CEE_GUI_BUILD_OPENGL == 1
				return std::make_unique<GLShader>(vertSrc, fragSrc, logger);
#endif
				if (logger)
					logger->Error("GUI OpenGL renderer selected but not built");
				break;

			default:
				if (logger)
					logger->Error("GUI shader invalid renderer selected");
				throw core::UsageError("GUI shader invalid renderer selected");
		}
		return nullptr;
	}
}

