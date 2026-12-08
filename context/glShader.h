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

#ifndef CEE_GUI_CTX_GL_SHADER_H_
#define CEE_GUI_CTX_GL_SHADER_H_

#include <context/shader.h>

#include <unordered_map>

namespace cee::gui {
	class Context;

	class GLShader : public Shader {
	public:
		GLShader(std::string_view vertSrc, std::string_view fragSrc, log::LoggerRef logger);
		virtual ~GLShader();

		virtual void Bind() override;
		virtual void SetUniform(const std::string &name, float value) override;
		virtual void SetUniform(const std::string &name, const glm::vec2 &value) override;
		virtual void SetUniform(const std::string &name, const glm::vec3 &value) override;
		virtual void SetUniform(const std::string &name, const glm::vec4 &value) override;
		virtual void SetUniform(const std::string &name, const glm::mat4 &value) override;

	private:
		int GetUniformLocation(const std::string& name);

	private:
		int m_Program;
		std::unordered_map<std::string, int> m_UniformLocations;
	};
}

#endif

