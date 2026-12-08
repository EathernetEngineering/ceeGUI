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

#include <context/glCtx.h>
#include <context/glLoader.h>
#include <cee/core/profiler.h>
#include <cee/gui/image.h>
#include <shaderSrcs.h>

#include <glm/gtc/type_ptr.hpp>

namespace cee::gui {
	enum GLSLVersion {
		GLSL_ES_NONE,
		GLSL_ES_100,
		GLSL_ES_320,
	};

	static GLSLVersion ParseGlslVersionString(const char *str) {
		std::string string = str;
		if (string.find("GLSL ES 1") != string.npos) {
			return GLSL_ES_100;
		} else if (string.find("GLSL ES 3.2") != string.npos) {
			return GLSL_ES_320;
		}
		return GLSL_ES_NONE;
	}

	GLContext::GLContext(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel)
	 : Context(backend, logDispatcher, logLevel) {
		glGenBuffers(1, &m_VBO);
		if (m_VBO == 0) {
			throw core::InternalError("Failed to create OpenGL vertex buffer object");
		}
		glGenBuffers(1, &m_EBO);
		if (m_EBO == 0) {
			throw core::InternalError("Failed to create OpenGL index buffer object");
		}
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

		glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
		glEnableVertexAttribArray(2);

		glBufferData(GL_ARRAY_BUFFER, BATCH_MAX_VERTICES * sizeof(Vertex), nullptr, GL_DYNAMIC_DRAW);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, BATCH_MAX_INDICES * sizeof(int16_t), nullptr, GL_DYNAMIC_DRAW);

		const char *glslVersion = reinterpret_cast<const char *>(glGetString(GL_SHADING_LANGUAGE_VERSION));
		if (!glslVersion)
			throw core::InternalError("Failed to get gl shading language version string");

		auto ver = ParseGlslVersionString(glslVersion);
		switch (ver) {
			case GLSL_ES_100:
				m_QuadFlatShader = Shader::Create(m_RenderBackend, VSColorV2, FSColorV2, m_Logger);
				m_Logger->Trace("Flat color shader compiled successfully");
				m_TextShader = Shader::Create(m_RenderBackend, VSTextV2, FSTextV2, m_Logger);
				m_Logger->Trace("Text shader compiled successfully");
				m_TextureShader = Shader::Create(m_RenderBackend, VSTextureV2, FSTextureV2, m_Logger);
				m_Logger->Trace("Texture shader compiled successfully");
				break;
			case GLSL_ES_320:
				m_QuadFlatShader = Shader::Create(m_RenderBackend, VSColorV3, FSColorV3, m_Logger);
				m_Logger->Trace("Flat color shader compiled successfully");
				m_TextShader = Shader::Create(m_RenderBackend, VSTextV3, FSTextV3, m_Logger);
				m_Logger->Trace("Text shader compiled successfully");
				m_TextureShader = Shader::Create(m_RenderBackend, VSTextureV3, FSTextureV3, m_Logger);
				m_Logger->Trace("Texture shader compiled successfully");
				break;

			default:
				throw core::InternalError(fmt::format("GLSL version not compatible ({})", glslVersion));
		}
		UseShader(GuiShader::Flat);
	}

	GLContext::~GLContext() {
		for (auto& tex : m_TextTextures) {
			glDeleteTextures(1, &tex.name);
		}
		glUseProgram(GL_NONE);
		m_QuadFlatShader.reset();
		m_TextShader.reset();
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		glDeleteBuffers(1, &m_VBO);
		glDeleteBuffers(1, &m_EBO);
	}

	void GLContext::BeginFrame() {
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
		glEnableVertexAttribArray(2);
	}

	void GLContext::EndFrame() {
	}

	void GLContext::UseShader(GuiShader shader) {
		if (shader != m_CurrentShader)
			Flush();
		switch (shader) {
			case GuiShader::Flat:
				m_QuadFlatShader->Bind();
				break;

			case GuiShader::Text:
				m_TextShader->Bind();
				break;

			case GuiShader::Texture:
				m_TextureShader->Bind();
				break;

			default:
				throw core::InternalError("Unknown shader");
		}
		m_CurrentShader = shader;
	}

	void GLContext::SetUniform(GuiShader shader, const std::string& name, const glm::mat4& value) {
		GuiShader prevShader = m_CurrentShader;
		if (shader != prevShader)
			UseShader(shader);
		switch (shader) {
			case GuiShader::Flat:
				m_QuadFlatShader->SetUniform(name, value);
				break;

			case GuiShader::Text:
				m_TextShader->SetUniform(name, value);
				break;

			case GuiShader::Texture:
				m_TextureShader->SetUniform(name, value);
				break;

			default:
				throw core::InternalError("Unknown shader");
		}
		if (shader != prevShader)
			UseShader(prevShader);
	}

	void GLContext::Clip(const Rect &clip) {
		int l = static_cast<int>(std::floor(clip.x));
		int r = static_cast<int>(std::ceil(clip.x + clip.w));
		int t = static_cast<int>(std::floor(clip.y));
		int b = static_cast<int>(std::ceil(clip.y + clip.h));
		glScissor(l, m_Viewport.h - b, r - l, b - t);
	}

	void GLContext::Transform(const Size &transform) {
		// TODO:
	}

	void GLContext::FlushTriangles() {
		PROFILE_SCOPE("GUI draw triangles");
		if (m_Triangles.indexCount == 0)
			return;

		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, m_Triangles.vertexCount * sizeof(Vertex), m_Triangles.vertices.data());
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, m_Triangles.indexCount * sizeof(int16_t), m_Triangles.indices.data());
		glDrawElements(GL_TRIANGLES, m_Triangles.indexCount, GL_UNSIGNED_SHORT, nullptr);

		m_Triangles.vertexCount = 0;
		m_Triangles.indexCount = 0;
	}

	void GLContext::FlushRects() {
		PROFILE_SCOPE("GUI draw rects");
		if (m_Rects.indexCount == 0)
			return;

		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, m_Rects.vertexCount * sizeof(Vertex), m_Rects.vertices.data());
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, m_Rects.indexCount * sizeof(int16_t), m_Rects.indices.data());
		glDrawElements(GL_TRIANGLES, m_Rects.indexCount, GL_UNSIGNED_SHORT, nullptr);

		m_Rects.vertexCount = 0;
		m_Rects.indexCount = 0;
	}

	void GLContext::FlushLines() {
		PROFILE_SCOPE("GUI draw lines");
		if (m_Lines.indexCount == 0)
			return;

		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, m_Lines.vertexCount * sizeof(Vertex), m_Lines.vertices.data());
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, m_Lines.indexCount * sizeof(int16_t), m_Lines.indices.data());
		glDrawElements(GL_TRIANGLES, m_Lines.indexCount, GL_UNSIGNED_SHORT, nullptr);

		m_Lines.vertexCount = 0;
		m_Lines.indexCount = 0;
	}

	void GLContext::FlushText(TextBatch& batch) {
		PROFILE_SCOPE_UNNAMED();
		if (batch.indexCount == 0)
			return;

		auto it = m_TextTextures.begin();
		for (; it != m_TextTextures.end(); it++) {
			if (it->atlasId == batch.atlasId) {
				if (m_FontManager->GetAtlasPage(batch.atlasId).version != it->atlasVersion)
					InvalidateAtlasTexture(*it);
				glBindTexture(GL_TEXTURE_2D, it->name);
				break;
			}
		}
		if (it == m_TextTextures.end())
			m_TextTextures.emplace_back(CreateAtlasTexture(batch.atlasId));

		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, batch.vertexCount * sizeof(Vertex), batch.vertices.data());
		glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, batch.indexCount * sizeof(int16_t), batch.indices.data());
		glDrawElements(GL_TRIANGLES, batch.indexCount, GL_UNSIGNED_SHORT, nullptr);

		batch.vertexCount = 0;
		batch.indexCount = 0;
	}

	Context::AtlasTexture GLContext::CreateAtlasTexture(font::AtlasPageID id) {
		const font::AtlasPage& atlas = m_FontManager->GetAtlasPage(id);
		AtlasTexture tex;
		tex.atlasId = id;
		tex.atlasVersion = atlas.version;
		glGenTextures(1, &tex.name);
		glBindTexture(GL_TEXTURE_2D, tex.name);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, atlas.width, atlas.height, 0, GL_RED, GL_UNSIGNED_BYTE, atlas.data);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		return tex;
	}

	void GLContext::InvalidateAtlasTexture(AtlasTexture& tex) {
		const font::AtlasPage& atlas = m_FontManager->GetAtlasPage(tex.atlasId);
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, atlas.width, atlas.height, GL_RED, GL_UNSIGNED_BYTE, atlas.data);
		tex.atlasVersion = atlas.version;
	}
}

