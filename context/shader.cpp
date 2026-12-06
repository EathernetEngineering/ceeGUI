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

#include <context/shader.h>
#include <context/glShader.h>

namespace cee::gui {
	Shader::Shader(log::Logger *logger)
	 : m_Logger(logger) {
	}

	Shader::~Shader() {
	}

	std::unique_ptr<Shader> Shader::Create(std::string_view vertSrc, std::string_view fragSrc, log::Logger *logger) {
		return std::make_unique<GLShader>(vertSrc, fragSrc, logger);
	}
}

