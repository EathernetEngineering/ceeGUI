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

#include <context/glTexture.h>
#include <context/glLoader.h>

namespace cee::gui {
	GLTexture::GLTexture(ImageFormat format,
			int64_t width, int64_t height,
			const void *data,
			log::LoggerRef logger)
	 : Texture(format, width, height, logger), m_Texture(0u) {
		glGenTextures(1, &m_Texture);
		if (!m_Texture)
			throw core::InternalError("Failed to generate texture");

		GLint internalFormat;
		GLenum type;
		switch (format) {
			case ImageFormat::RGB8:
				internalFormat = GL_RGB;
				type = GL_UNSIGNED_BYTE;
				break;

			case ImageFormat::RGBA8:
				internalFormat = GL_RGBA;
				type = GL_UNSIGNED_BYTE;
				break;

			case ImageFormat::RGB16:
				internalFormat = GL_RGB;
				type = GL_UNSIGNED_SHORT;
				break;

			case ImageFormat::RGBA16:
				internalFormat = GL_RGBA;
				type = GL_UNSIGNED_SHORT;
				break;

			case ImageFormat::RGBF32:
				internalFormat = GL_RGB;
				type = GL_FLOAT;
				break;

			case ImageFormat::RGBAF32:
				internalFormat = GL_RGBA;
				type = GL_FLOAT;
				break;

			default:
				throw core::InvalidParameter("Invalid texture format");
		}

		glBindTexture(GL_TEXTURE_2D, m_Texture);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat,
				width, height, 0,
				internalFormat, type, data);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}

	void GLTexture::Bind() {
		glBindTexture(GL_TEXTURE_2D, m_Texture);
	}

	void GLTexture::UpdateTexture(ImageFormat format,
			int64_t width, int64_t height,
			const void *data) {
		m_Width = width;
		m_Height = height;
		m_Format = format;

		GLint internalFormat;
		GLenum type;
		switch (format) {
			case ImageFormat::RGB8:
				internalFormat = GL_RGB;
				type = GL_UNSIGNED_BYTE;
				break;

			case ImageFormat::RGBA8:
				internalFormat = GL_RGBA;
				type = GL_UNSIGNED_BYTE;
				break;

			case ImageFormat::RGB16:
				internalFormat = GL_RGB;
				type = GL_UNSIGNED_SHORT;
				break;

			case ImageFormat::RGBA16:
				internalFormat = GL_RGBA;
				type = GL_UNSIGNED_SHORT;
				break;

			case ImageFormat::RGBF32:
				internalFormat = GL_RGB;
				type = GL_FLOAT;
				break;

			case ImageFormat::RGBAF32:
				internalFormat = GL_RGBA;
				type = GL_FLOAT;
				break;

			default:
				throw core::InvalidParameter("Invalid texture format");
		}
		Bind();
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat,
				width, height, 0,
				internalFormat, type, data);
	}

	GLTexture::~GLTexture() {
		if (m_Texture)
			glDeleteTextures(1, &m_Texture);
	}
}

