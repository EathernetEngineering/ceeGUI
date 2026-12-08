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

#ifndef CEE_GUI_CTX_TEXTURE_H_
#define CEE_GUI_CTX_TEXTURE_H_

#include <cee/gui/types.h>
#include <cee/log/log.h>

namespace cee::gui {
	class Texture {
		public:
			Texture(ImageFormat format, int64_t width, int64_t height, log::LoggerRef logger);
			virtual ~Texture();

			int64_t GetWidth() const { return m_Width; }
			int64_t GetHeight() const { return m_Height; }
			ImageFormat GetFormat() const { return m_Format; }

			virtual void Bind() = 0;
			virtual void UpdateTexture(ImageFormat format,
					int64_t width, int64_t height,
					const void *data) = 0;

		public:
			static std::unique_ptr<Texture> Create(GUIRenderingBackend backend,
					ImageFormat format,
					int64_t width, int64_t height,
					const void *data,
					log::LoggerRef logger = {});

		protected:
			log::LoggerRef m_Logger;
			int64_t m_Width, m_Height;
			ImageFormat m_Format;
	};
}

#endif

