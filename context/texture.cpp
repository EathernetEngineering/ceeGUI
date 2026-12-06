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
#include <context/glTexture.h>

namespace cee::gui {
	Texture::Texture(ImageFormat format, int64_t width, int64_t height)
	 : m_Width(width), m_Height(height), m_Format(format) {
	}

	Texture::~Texture() {
	}

	std::unique_ptr<Texture> Texture::Create(ImageFormat format,
			int64_t width, int64_t height,
			const void *data) {
		return std::make_unique<GLTexture>(format, width, height, data);
	}
}

