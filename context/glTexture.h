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

#ifndef CEE_GUI_CTX_GL_TEXTURE_H_
#define CEE_GUI_CTX_GL_TEXTURE_H_

#include <context/texture.h>

namespace cee::gui {
	class GLTexture : public Texture {
	public:
		GLTexture(ImageFormat format,
				int64_t width, int64_t height,
				const void *data,
				log::LoggerRef logger);
		virtual ~GLTexture();

		virtual void Bind() override;
		virtual void UpdateTexture(ImageFormat format,
				int64_t width, int64_t height,
				const void *data) override;

	private:
		uint32_t m_Texture;
	};
}

#endif

