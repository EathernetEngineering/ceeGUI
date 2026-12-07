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

#include <cee/gui/text.h>
#include <object_impl.h>
#include <cee/gui/util.h>

#include <cee/font/fonts.h>

#include <algorithm>

namespace cee::gui {
	Rect Text::Clip() const {
		return m_Impl->AbsRect();
	}

	Size Text::OnMeasure(const Constraints &c) {
		Size desired = { 0.f, 0.f };

		int penX = 0, lines = 1;
		for (size_t offset = 0; offset < m_Text.size();) {
			Utf8Result result = decodeUtf8(m_Text.data() + offset, m_Text.size() - offset);
			if (result.length == 0)
				break;

			const font::Glyph &glyph = m_Impl->Ctx().GetDefaultFont()->TryLoadGlyph(result.codepoint, m_Size);
			if (glyph.width + penX > c.maxWidth) {
				penX = 0;
				desired.w = c.maxWidth;
				lines++;
			}
			penX += glyph.advance;

			offset += result.length;
		}

		desired.w = std::max((float)penX, desired.w);
		desired.h = lines * m_Impl->Ctx().GetDefaultFont()->GetLineHeight(m_Size);

		return desired;
	}
	
	void Text::OnRender() {
		m_Impl->Ctx().UseShader(Context::GuiShader::Text);
		font::Glyph glyph;
		int penX = 0, penY = m_Impl->Ctx().GetDefaultFont()->GetAscent(m_Size);
		Point glyphOrigin{};
		for (size_t offset = 0; offset < m_Text.size();) {
			Utf8Result result = decodeUtf8(m_Text.data() + offset, m_Text.size() - offset);
			if (result.length == 0)
				break;

			glyph = m_Impl->Ctx().GetDefaultFont()->TryLoadGlyph(result.codepoint, m_Size);
			if (glyph.width + penX > m_Impl->RelRect().w) {
				penX = 0;
				penY += m_Impl->Ctx().GetDefaultFont()->GetLineHeight(m_Size);
			}
			glyphOrigin.x = m_Impl->AbsRect().x + penX;
			glyphOrigin.y = m_Impl->AbsRect().y + penY;
			if (glyph.width > 0)
				m_Impl->Ctx().DrawGlyph(glyphOrigin, m_Color, glyph);
			penX += glyph.advance;
			penY += 0;

			offset += result.length;
		}
	}
}

