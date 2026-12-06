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

#ifndef CEE_GUI_IMAGE_H_
#define CEE_GUI_IMAGE_H_

#include <cee/gui/widget.h>

namespace cee::gui {
	enum class ImageFormat {
		NONE = 0,
		RGB8,
		RGBA8,
		RGB16,
		RGBA16,
		RGBF32,
		RGBAF32,
	};

	class Image : public Widget {
	protected:
		Image(ImageFormat format, int width, int height, const void *data);

	public:
		~Image();
		void UpdateImage(ImageFormat format, int width, int height, const void *data);

	protected:
		virtual Size OnMeasure(const Constraints &c) override;
		virtual void OnRender() override;

		virtual bool CanHaveChildren() const override { return false; }

	private:
		std::unique_ptr<class Texture> m_Texture;

	public:
		template<typename T, typename ...Args>
		requires std::derived_from<T, Object>
		friend std::unique_ptr<T> CreateObject(Args &&...args);
	};
}

#endif

