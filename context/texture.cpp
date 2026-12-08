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

#include <context/texture.h>

#if defined(CEE_GUI_BUILD_OPENGL) && CEE_GUI_BUILD_OPENGL == 1
#include <context/glTexture.h>
#endif

namespace cee::gui {
	Texture::Texture(ImageFormat format, int64_t width, int64_t height, log::LoggerRef logger)
	 : m_Logger(logger), m_Width(width), m_Height(height), m_Format(format) {
	}

	Texture::~Texture() {
	}

	std::unique_ptr<Texture> Texture::Create(GUIRenderingBackend backend,
			ImageFormat format,
			int64_t width, int64_t height,
			const void *data,
			log::LoggerRef logger) {
		switch (backend) {
			case GUI_NO_RENDER:
				if (logger)
					logger->Error("Cannot create GUI texture with no renderer selected");
				break;

			case GUI_OPENGL:
			case GUI_OPENGL_ES:
#if defined(CEE_GUI_BUILD_OPENGL) && CEE_GUI_BUILD_OPENGL == 1
				return std::make_unique<GLTexture>(format, width, height, data, logger);
#endif
				if (logger)
					logger->Error("GUI OpenGL renderer selected but not built");
				break;

			default:
				if (logger)
					logger->Error("GUI texture invalid renderer selected");
				break;
		}
		return nullptr;
	}
}

