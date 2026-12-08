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

#ifndef CEE_GUI_CONTEXT_H_
#define CEE_GUI_CONTEXT_H_

#include <cee/core/except.h>
#include <cee/font/fonts.h>
#include <cee/gui/object.h>
#include <cee/log/log.h>
#include <context/shader.h>

#include <glm/glm.hpp>

#include <memory>
#include <string>
#include <stack>

namespace cee {
namespace gui {
	constexpr int BATCH_MAX_VERTICES = 16384;
	constexpr int BATCH_MAX_INDICES = 24576;

	struct Vertex {
		glm::vec4 position;
		Color color;
		glm::vec2 uv;
	};

	class Context {
	public:
		enum class GuiShader {
			Flat,
			Text,
			Texture
		};

	protected:
		Context(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel);

	public:
		virtual ~Context();

		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;

		void CaptureCursorFocus(std::shared_ptr<Object> obj) { m_CursorFocus = obj; }
		std::weak_ptr<Object> GetCursorFocus() { return m_CursorFocus; }
		std::weak_ptr<const Object> GetCursorFocus() const { return m_CursorFocus; }
		void ReleaseCursorFocus() { m_CursorFocus.reset(); }

		void CaptureKeyboardFocus(std::shared_ptr<Object> obj) { m_KeyboardFocus = obj; }
		std::weak_ptr<Object> GetKeyboardFocus() { return m_KeyboardFocus; }
		std::weak_ptr<const Object> GetKeyboardFocus() const { return m_KeyboardFocus; }
		void ReleaseKeyboardFocus() { m_KeyboardFocus.reset(); }

		EventResult ForwardEvent(InputEvent &e, std::shared_ptr<const Object> obj);

		void SetViewport(const Rect &viewport);

		void PushClip(const Rect &clip);
		void PopClip();
		void PushTransform(const Size &transform);
		void PopTransform();

		void DrawBorders(const Rect &rect, float borderWidth, const Color& borderColor = { 1.f, 1.f, 1.f, 1.f });
		void DrawTriangle(const Point &a, const Point &b, const Point &c, const Color &color);
		void DrawRect(const Rect &rect, const Color &color);
		void DrawLine(const Point &p1, const Point &p2, float width, const Color &color);
		void DrawPolyLine(std::span<const Point> points, float width, const Color &color);
		void DrawPolyLine(const std::vector<Point> &points, float width, const Color &color) {
			DrawPolyLine(std::span(points.cbegin(), points.cend()), width, color);
		}
		void DrawGlyph(const Point &origin, const Color& color, const font::Glyph &glyph);
		void DrawText(const std::string &text, const Point &position, const Color &color);
		void Flush();

		virtual void UseShader(GuiShader shader) = 0;
		virtual void SetUniform(GuiShader shader, const std::string &name, const glm::mat4 &value) = 0;

		const glm::mat4& GetProjection() const { return m_Projection; }
		font::Font *GetDefaultFont() const { return m_Fonts[0].get(); };

		GUIRenderingBackend GetBackend() const { return m_RenderBackend; }
		log::LoggerRef GetLogger() { return m_Logger; }
		std::shared_ptr<const log::Logger> GetLogger() const { return m_Logger; }

	protected:
		struct TriangleBatch {
			std::array<Vertex, BATCH_MAX_VERTICES> vertices;
			std::array<int16_t, BATCH_MAX_VERTICES> indices;
			int vertexCount = 0;
			int indexCount = 0;
		};

		struct RectBatch {
			std::array<Vertex, BATCH_MAX_VERTICES> vertices;
			std::array<int16_t, (BATCH_MAX_VERTICES*6)/4> indices;
			int vertexCount = 0;
			int indexCount = 0;
		};

		struct LineBatch {
			std::array<Vertex, BATCH_MAX_VERTICES> vertices;
			std::array<int16_t, (BATCH_MAX_VERTICES*6)/4> indices;
			int vertexCount = 0;
			int indexCount = 0;
		};

		struct TextBatch {
			font::AtlasPageID atlasId;
			std::array<Vertex, BATCH_MAX_VERTICES> vertices;
			std::array<int16_t, (BATCH_MAX_VERTICES*6)/4> indices;
			int vertexCount = 0;
			int indexCount = 0;
		};

		struct AtlasTexture {
			int atlasId;
			int atlasVersion;
			uint32_t name;
		};

	protected:
		virtual void Clip(const Rect &clip) = 0;
		virtual void Transform(const Size &transform) = 0;
		virtual void FlushTriangles() = 0;
		virtual void FlushRects() = 0;
		virtual void FlushLines() = 0;
		virtual void FlushText();
		virtual void FlushText(TextBatch& batch) = 0;

		virtual AtlasTexture CreateAtlasTexture(font::AtlasPageID id) = 0;
		virtual void InvalidateAtlasTexture(AtlasTexture& tex) = 0;

	public:
		static std::shared_ptr<Context> Create(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel);

	protected:
		log::LoggerRef m_Logger;
		std::unique_ptr<font::FontManager> m_FontManager;
		Rect m_Viewport;
		glm::mat4 m_Projection;
		TriangleBatch m_Triangles;
		RectBatch m_Rects;
		LineBatch m_Lines;
		std::vector<TextBatch> m_Text;
		std::vector<AtlasTexture> m_TextTextures;
		GUIRenderingBackend m_RenderBackend;
		GuiShader m_CurrentShader;

	private:
		std::vector<std::shared_ptr<font::Font>> m_Fonts;
		std::stack<Size> m_TransformStack;
		std::stack<Rect> m_ClipStack;

		std::weak_ptr<Object> m_CursorFocus{};
		std::weak_ptr<Object> m_KeyboardFocus{};
	};
}
}

#endif

