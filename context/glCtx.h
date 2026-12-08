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

#ifndef CEE_GUI_GL_CONTEXT_H_
#define CEE_GUI_GL_CONTEXT_H_

#include <context/context.h>

namespace cee::gui {
	class GLContext : public Context {
	public:
		GLContext(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel);
		virtual ~GLContext();

		virtual void BeginFrame() override;
		virtual void EndFrame() override;

		virtual void UseShader(GuiShader shader) override;
		virtual void SetUniform(GuiShader shader, const std::string &name, const glm::mat4 &value) override;

	protected:
		virtual void Clip(const Rect &clip) override;
		virtual void Transform(const Size &transform) override;
		virtual void FlushTriangles() override;
		virtual void FlushRects() override;
		virtual void FlushLines() override;
		virtual void FlushText(TextBatch& batch) override;

		virtual AtlasTexture CreateAtlasTexture(font::AtlasPageID id) override;
		virtual void InvalidateAtlasTexture(AtlasTexture& tex) override;

	private:
		uint32_t m_FontTexture;
		uint32_t m_VBO, m_EBO;
		std::unique_ptr<Shader> m_QuadFlatShader;
		std::unique_ptr<Shader> m_TextShader;
		std::unique_ptr<Shader> m_TextureShader;
	};
}

#endif

