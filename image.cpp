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

#include <cee/gui/image.h>
#include <context/texture.h>
#include <object_impl.h>

namespace cee::gui {
	Image::Image(ImageFormat format, int width, int height, const void *data) {
		m_Texture = Texture::Create(m_Impl->Ctx().GetBackend(),
				format, width, height, data,
				m_Impl->Ctx().GetLogger());
	}

	Image::~Image() {
		m_Texture.reset();
	}

	void Image::UpdateImage(ImageFormat format, int width, int height, const void *data) {
		m_Texture->UpdateTexture(format, width, height, data);
	}

	Size Image::OnMeasure(const Constraints &c) {
		return Size{
			Clamp(static_cast<float>(m_Texture->GetWidth()), c.minWidth, c.maxWidth),
			Clamp(static_cast<float>(m_Texture->GetHeight()), c.minHeight, c.maxHeight)
		};
	}

	void Image::OnRender() {
		m_Impl->Ctx().UseShader(Context::GuiShader::Texture);
		m_Texture->Bind();
		m_Impl->Ctx().DrawRect(m_Impl->AbsRect(), { 1.f, 1.f, 1.f, 1.f });
	}
}

