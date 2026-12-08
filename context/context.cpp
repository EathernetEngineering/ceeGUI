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

#include <context/context.h>
#include <cee/core/profiler.h>
#include <cee/gui/object.h>

#if defined(CEE_GUI_BUILD_OPENGL) && CEE_GUI_BUILD_OPENGL == 1
#include <context/glCtx.h>
#else
#error "No suitable backend for GUI Context"
#endif


#include <glm/gtc/matrix_transform.hpp>

namespace cee::gui {
	Context::Context(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel)
	 : m_Logger(std::make_shared<log::Logger>("GUI", logDispatcher)), m_RenderBackend(backend) {
		 m_Logger->SetLevel(logLevel);
		 m_FontManager = std::make_unique<font::FontManager>();
		 m_FontManager->SetDPI(96);
		 m_Fonts.emplace(m_Fonts.begin(), m_FontManager->CreateFont("/usr/share/fonts/Adwaita/AdwaitaSans-Regular.ttf"));

		m_Projection = glm::ortho(0.0f, 800.0f, 600.0f, 0.0f);
		m_ClipStack.emplace();
	}

	Context::~Context() {
		m_Fonts.clear();
		m_FontManager.reset();
	}

	EventResult Context::ForwardEvent(InputEvent &e, std::shared_ptr<const Object> obj) {
		EventResult result = EVENT_IGNORED;
		std::shared_ptr<Object> mouseFocus;
		std::shared_ptr<Object> keyboardFocus;
		if (!m_CursorFocus.expired()) {
			mouseFocus = m_CursorFocus.lock();
			if (mouseFocus.get() != obj.get()) {
				mouseFocus->OnEvent(e);
				result = EVENT_PROPAGATED;
			}
		}
		if (!m_KeyboardFocus.expired()) {
			keyboardFocus = m_KeyboardFocus.lock();
			if (keyboardFocus.get() != obj.get() &&
					keyboardFocus.get() != mouseFocus.get()) {
				keyboardFocus->OnEvent(e);
				result = EVENT_PROPAGATED;
			}
		}
		return result;
	}

	void Context::SetViewport(const Rect &viewport) {
		if (viewport == m_Viewport)
			return;

		m_Viewport = viewport;
		m_Projection = glm::ortho(m_Viewport.x, m_Viewport.w, m_Viewport.h, m_Viewport.y);
		m_ClipStack.top() = viewport;
	}

	void Context::PushClip(const Rect &clip) {
		if (clip != m_ClipStack.top()) {
			Flush();
			Clip(clip);
		}
		m_ClipStack.push(clip);
	}

	void Context::PopClip() {
		Rect currentClip = m_ClipStack.top();
		m_ClipStack.pop();
		Rect prevClip = m_ClipStack.top();
		if (currentClip != prevClip) {
			Flush();
			Clip(prevClip);
		}
	}

	void Context::PushTransform(const Size &transform) {
		Size prevTransform = m_TransformStack.top();
		if (transform.x != prevTransform.x ||
				transform.y != prevTransform.y) {
			Flush();
			Transform(transform);
		}
		m_TransformStack.push(transform);
	}

	void Context::PopTransform() {
		Size currentTransform = m_TransformStack.top();
		m_TransformStack.pop();
		Size prevTransform = m_TransformStack.top();
		if (currentTransform.x != prevTransform.x ||
				currentTransform.y != prevTransform.y) {
			Flush();
			Transform(prevTransform);
		}
	}

	void Context::DrawTriangle(const Point &a, const Point &b, const Point &c, const Color &color)
	{
		if (m_Triangles.vertexCount + 3 > BATCH_MAX_VERTICES) {
			FlushTriangles();
		}
		m_Triangles.vertices[m_Triangles.vertexCount++] = {
			{ a.x, a.y, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Triangles.vertices[m_Triangles.vertexCount++] = {
			{ b.x, b.y, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Triangles.vertices[m_Triangles.vertexCount++] = {
			{ c.x, c.y, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Triangles.indices[m_Triangles.indexCount++] = m_Triangles.vertexCount - 3;
		m_Triangles.indices[m_Triangles.indexCount++] = m_Triangles.vertexCount - 2;
		m_Triangles.indices[m_Triangles.indexCount++] = m_Triangles.vertexCount - 1;
	}

	void Context::DrawBorders(const Rect &rect, float borderWidth, const Color& borderColor) {
		if (m_Rects.vertexCount + 4 * 4 > BATCH_MAX_VERTICES)
			FlushRects();

		// Bottom
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y + borderWidth, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 0.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y + borderWidth, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 0.f }
		};

		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 3;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 1;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;

		// Right
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w - borderWidth, rect.y, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w - borderWidth, rect.y + rect.h, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 0.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y + rect.h, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 0.f }
		};

		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 3;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 1;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;

		// Top
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y + rect.h - borderWidth, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y + rect.h - borderWidth, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y + rect.h, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 0.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y + rect.h, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 0.f }
		};

		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 3;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 1;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;

		// Left
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + borderWidth, rect.y, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + borderWidth, rect.y + rect.h, 0.0f, 1.0f },
			borderColor,
			{ 0.f, 0.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y + rect.h, 0.0f, 1.0f },
			borderColor,
			{ 1.f, 0.f }
		};

		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 3;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 1;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;
	}

	void Context::DrawRect(const Rect& rect, const Color& color) {
		if (m_Rects.vertexCount + 4 > BATCH_MAX_VERTICES)
			FlushRects();

		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y, 0.0f, 1.0f },
			color,
			{ 1.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y, 0.0f, 1.0f },
			color,
			{ 0.f, 1.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x + rect.w, rect.y + rect.h, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Rects.vertices[m_Rects.vertexCount++] = {
			{ rect.x, rect.y + rect.h, 0.0f, 1.0f },
			color,
			{ 1.f, 0.f }
		};
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 3;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 2;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 1;
		m_Rects.indices[m_Rects.indexCount++] = m_Rects.vertexCount - 4;

	}

	void Context::DrawLine(const Point &p1, const Point &p2, float width, const Color &color)
	{
		if (p1.x == p2.x && p1.y == p2.y)
			return;
		if (m_Lines.vertexCount + 4 > BATCH_MAX_VERTICES)
			FlushLines();

		glm::vec2 dir = glm::normalize(p2.vec() - p1.vec());
		glm::vec2 normal = glm::vec2(-dir.y, dir.x) * width * 0.5f;
		m_Lines.vertices[m_Lines.vertexCount++] = {
			{ p1.vec() + normal, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Lines.vertices[m_Lines.vertexCount++] = {
			{ p2.vec() + normal, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Lines.vertices[m_Lines.vertexCount++] = {
			{ p2.vec() - normal, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Lines.vertices[m_Lines.vertexCount++] = {
			{ p1.vec() - normal, 0.0f, 1.0f },
			color,
			{ 0.f, 0.f }
		};
		m_Lines.indices[m_Lines.indexCount++] = m_Lines.vertexCount - 4;
		m_Lines.indices[m_Lines.indexCount++] = m_Lines.vertexCount - 3;
		m_Lines.indices[m_Lines.indexCount++] = m_Lines.vertexCount - 2;
		m_Lines.indices[m_Lines.indexCount++] = m_Lines.vertexCount - 2;
		m_Lines.indices[m_Lines.indexCount++] = m_Lines.vertexCount - 1;
		m_Lines.indices[m_Lines.indexCount++] = m_Lines.vertexCount - 4;
	}

	void Context::DrawPolyLine(std::span<const Point> inputPoints, float width, const Color &color) {
		if (inputPoints.size() < 2)
			return;
		if (inputPoints.size() < 3) {
			DrawLine(inputPoints[0], inputPoints[1], width, color);
			return;
		}
		if ((inputPoints.size() - 1) * 6 + m_Lines.indexCount > BATCH_MAX_INDICES) {
			FlushLines();
		}
		if (((inputPoints.size() - 1) * 6) > BATCH_MAX_INDICES) {
			for (std::size_t i = 0; i < inputPoints.size(); i += BATCH_MAX_INDICES / 6) {
				DrawPolyLine(std::span(inputPoints.begin() + i,
							inputPoints.begin() + i + std::clamp(BATCH_MAX_INDICES / 6ul + 1,
								0ul, inputPoints.size() - i)),
							width, color);
			}
			return;
		}

		const float halfWidth = width / 2.f;
		std::vector<glm::vec2> points;
		points.reserve(inputPoints.size());

		for (const Point &p : inputPoints) {
			if (!points.empty()) {
				const glm::vec2 delta = glm::vec2{ p.x, p.y } - points.back();
				if (glm::dot(delta, delta) <= 1e-10f)
					continue;
			}
			points.emplace_back(p.x, p.y);
		}

		for (std::size_t i = 0; i < points.size(); ++i) {
			glm::vec2 offset;
			if (i == 0) {
				const glm::vec2 dir = glm::normalize(points[1] - points[0]);
				offset = glm::vec2{ -dir.y, dir.x } * halfWidth;
			} else if (i + 1 == points.size()) {
				const glm::vec2 dir = glm::normalize(points[i] - points[i - 1]);
				offset = glm::vec2{ -dir.y, dir.x } * halfWidth;
			} else {
				const glm::vec2 prevDir = glm::normalize(points[i] - points[i - 1]);
				const glm::vec2 nextDir = glm::normalize(points[i + 1] - points[i]);
				const glm::vec2 prevNormal = glm::vec2{ -prevDir.y, prevDir.x };
				const glm::vec2 nextNormal = glm::vec2{ -nextDir.y, nextDir.x };
				const glm::vec2 normalSum = prevNormal + nextNormal;
				if (glm::dot(normalSum, normalSum) <= 1e-10f) {
					offset = nextNormal * halfWidth;
				} else {
					const glm::vec2 miter = normalSum / std::sqrt(glm::dot(normalSum, normalSum));
					const float denom = glm::dot(miter, prevNormal);
					if (std::abs(denom) <= 1e-5f) {
						offset = nextNormal * halfWidth;
					} else {
						float miterLength = halfWidth / denom;
						miterLength = std::clamp(miterLength,
								-halfWidth * 4.f,
								halfWidth * 4.f);
						offset = miter * miterLength;
					}
				}
			}

			m_Lines.vertices[m_Lines.vertexCount++] = {
				{ points[i] + offset, 0.0f, 1.0f },
				color,
				{ 0.f, 0.f }
			};
			m_Lines.vertices[m_Lines.vertexCount++] = {
				{ points[i] - offset, 0.0f, 1.0f },
				color,
				{ 0.f, 0.f }
			};
		}
		std::size_t vtxOffset = m_Lines.vertexCount - points.size() * 2;
		for (std::size_t i = 0; i + 1 < points.size(); ++i) {
			m_Lines.indices[m_Lines.indexCount + 0] = vtxOffset + i * 2;
			m_Lines.indices[m_Lines.indexCount + 1] = vtxOffset + i * 2 + 1;
			m_Lines.indices[m_Lines.indexCount + 2] = vtxOffset + (i + 1) * 2;
			m_Lines.indices[m_Lines.indexCount + 3] = vtxOffset + (i + 1) * 2;
			m_Lines.indices[m_Lines.indexCount + 4] = vtxOffset + i * 2 + 1;
			m_Lines.indices[m_Lines.indexCount + 5] = vtxOffset + (i + 1) * 2 + 1;
			m_Lines.indexCount += 6;
		}
	}

	void Context::DrawGlyph(const Point &origin, const Color& color, const font::Glyph &glyph) {
		TextBatch *batch = nullptr;
		for (auto& b : m_Text) {
			if (b.atlasId == glyph.atlasId) {
				batch = &b;
				break;
			}
		}
		if (batch == nullptr) {
			batch = &m_Text.emplace_back();
			batch->atlasId = glyph.atlasId;
		}
		const font::AtlasPage& atlas = m_FontManager->GetAtlasPage(glyph.atlasId);
		if (batch->vertexCount + 4 > BATCH_MAX_VERTICES) {
			FlushText(m_Text[glyph.atlasId]);
		}
		float x0 = origin.x + glyph.bearingX;
		float y0 = origin.y - glyph.bearingY;
		float x1 = x0 + glyph.width;
		float y1 = y0 + glyph.height;
		batch->vertices[batch->vertexCount++] = {
			{ x0, y0, 0.0f, 1.0f },
			color,
			{ (float)glyph.atlasX / (float)atlas.width, (float)glyph.atlasY / (float)atlas.height }
		};
		batch->vertices[batch->vertexCount++] = {
			{ x1, y0, 0.0f, 1.0f },
			color,
			{ (float)(glyph.atlasX + glyph.width) / (float)atlas.width, (float)glyph.atlasY / (float)atlas.height }
		};
		batch->vertices[batch->vertexCount++] = {
			{ x1, y1, 0.0f, 1.0f },
			color,
			{ (float)(glyph.atlasX + glyph.width) / (float)atlas.width, (float)(glyph.atlasY + glyph.height) / (float)atlas.height }
		};
		batch->vertices[batch->vertexCount++] = {
			{ x0, y1, 0.0f, 1.0f },
			color,
			{ (float)glyph.atlasX / (float)atlas.width, (float)(glyph.atlasY + glyph.height) / (float)atlas.height }
		};
		batch->indices[batch->indexCount++] = batch->vertexCount - 4;
		batch->indices[batch->indexCount++] = batch->vertexCount - 3;
		batch->indices[batch->indexCount++] = batch->vertexCount - 2;
		batch->indices[batch->indexCount++] = batch->vertexCount - 2;
		batch->indices[batch->indexCount++] = batch->vertexCount - 1;
		batch->indices[batch->indexCount++] = batch->vertexCount - 4;
	}

	void Context::Flush() {
		PROFILE_SCOPE("GUI flush buffers");
		FlushTriangles();
		FlushRects();
		FlushLines();
		FlushText();
	}

	void Context::FlushText() {
		PROFILE_SCOPE("GUI draw text");
		for (auto& batch : m_Text) {
			FlushText(batch);
		}
	}

	std::shared_ptr<Context> Context::Create(GUIRenderingBackend backend, log::DispatcherRef logDispatcher, log::Level logLevel) {
		switch (backend) {
			case GUI_NO_RENDER: {
				log::Logger("GUI", logDispatcher).Error("Cannot initialise GUI with no renderer selected");
				throw core::UsageError("Cannot initialise GUI with no renderer selected");
			}

			case GUI_OPENGL:
			case GUI_OPENGL_ES:
#if defined(CEE_GUI_BUILD_OPENGL) && CEE_GUI_BUILD_OPENGL == 1
				return std::make_shared<GLContext>(backend, logDispatcher, logLevel);
#endif
			{
				log::Logger("GUI", logDispatcher).Error("GUI OpenGL renderer selected but not built");
				throw core::UsageError("GUI OpenGL renderer selected but not built");
			}

			default: {
				log::Logger("GUI", logDispatcher).Error("Initialise GUI invalid renderer selected");
				throw core::UsageError("Initialise GUI invalid renderer selected");
			}
		}
	}
}

