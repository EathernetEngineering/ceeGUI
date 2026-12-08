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

#include <context/glShader.h>
#include <context/context.h>
#include <context/glLoader.h>
#include <cee/core/except.h>
#include <cee/core/profiler.h>

#include <glm/gtc/type_ptr.hpp>

namespace cee {
namespace gui {
	GLShader::GLShader(std::string_view vertSrc, std::string_view fragSrc, log::LoggerRef logger)
	 : Shader(logger), m_Program(0) {
		PROFILE_FUNCTION();
		GLuint vertShader, fragShader;
		GLint success;

		vertShader = glCreateShader(GL_VERTEX_SHADER);
		if (vertShader == 0)
			throw ShaderCompilerError("Failed to create vertex shader");
		fragShader = glCreateShader(GL_FRAGMENT_SHADER);
		if (fragShader == 0)
			throw ShaderCompilerError("Failed to create fragment shader");

		{
			PROFILE_SCOPE("Compile vertex shader");
			const char *vertSrcs[] = { vertSrc.data() };
			glShaderSource(vertShader, 1, vertSrcs, NULL);
			glCompileShader(vertShader);
			glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
			if (!success) {
				GLint logLength;
				char *log;
				glGetShaderiv(vertShader, GL_INFO_LOG_LENGTH, &logLength);
				log = new char[logLength];
				if (log == nullptr) {
					glDeleteShader(vertShader);
					throw ShaderCompilerError("Failed to allocate memory for vertex shader error log");
				}
				glGetShaderInfoLog(vertShader, logLength, NULL, log);
				if (m_Logger)
					m_Logger->Warning("Failed to compile vertex shader:");
				PrettyPrintShaderErrorLog(log, m_Logger);
				
				delete[] log;
				glDeleteShader(vertShader);
				throw ShaderCompilerError("Failed to compile vertex shader");
			}
		}
		{
			PROFILE_SCOPE("Compile fragment shader");
			const char *fragSrcs[] = { fragSrc.data() };
			glShaderSource(fragShader, 1, fragSrcs, NULL);
			glCompileShader(fragShader);
			glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
			if (!success) {
				char *log;
				GLint logLength;
				glGetShaderiv(fragShader, GL_INFO_LOG_LENGTH, &logLength);
				log = new char[logLength];
				if (log == nullptr) {
					glDeleteShader(vertShader);
					glDeleteShader(fragShader);
					throw ShaderCompilerError("Failed to allocate memory for fragment shader error log");
				}
				glGetShaderInfoLog(fragShader, logLength, NULL, log);
				if (m_Logger)
					m_Logger->Warning("Failed to compile fragment shader:");
				PrettyPrintShaderErrorLog(log, m_Logger);

				delete[] log;
				glDeleteShader(vertShader);
				glDeleteShader(fragShader);
				throw ShaderCompilerError("Failed to compile fragment shader");
			}
		}
		m_Program = glCreateProgram();
		if (m_Program == 0)
			throw ShaderCompilerError("Failed to create shader program");
		{
			PROFILE_SCOPE("Link shader program");
			glAttachShader(m_Program, vertShader);
			glAttachShader(m_Program, fragShader);
			glLinkProgram(m_Program);
			glGetProgramiv(m_Program, GL_LINK_STATUS, &success);
			if (!success) {
				char *log;
				GLint logLength;
				glGetProgramiv(m_Program, GL_INFO_LOG_LENGTH, &logLength);
				log = new char[logLength];
				if (log == nullptr) {
					glDeleteShader(vertShader);
					glDeleteShader(fragShader);
					glDeleteProgram(m_Program);
					throw ShaderCompilerError("Failed to allocate memory for shader program error log");
				}
				glGetProgramInfoLog(m_Program, logLength, NULL, log);
				if (m_Logger)
					m_Logger->Warning("Failed to link shader:");
				PrettyPrintShaderErrorLog(log, m_Logger);

				delete[] log;
				glDeleteShader(vertShader);
				glDeleteShader(fragShader);
				glDeleteProgram(m_Program);
				throw ShaderCompilerError("Failed to link shader");
			}
		}

		glDetachShader(m_Program, vertShader);
		glDetachShader(m_Program, fragShader);
		glDeleteShader(vertShader);
		glDeleteShader(fragShader);
	}

	GLShader::~GLShader() {
		if (m_Program)
			glDeleteProgram(m_Program);
	}

	void GLShader::Bind() {
		if (!m_Program && m_Logger)
			m_Logger->Warning("Bind() called on invalid shader");
		glUseProgram(m_Program);
	}

	void GLShader::SetUniform(const std::string& name, float value) {
		if (!m_Program)
			return;
		glUniform1f(GetUniformLocation(name), value);
	}

	void GLShader::SetUniform(const std::string& name, const glm::vec2& value) {
		if (!m_Program)
			return;
		glUniform2f(GetUniformLocation(name), value.x, value.y);
	}

	void GLShader::SetUniform(const std::string& name, const glm::vec3& value) {
		if (!m_Program)
			return;
		glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
	}

	void GLShader::SetUniform(const std::string& name, const glm::vec4& value) {
		if (!m_Program)
			return;
		glUniform4f(GetUniformLocation(name), value.x, value.y, value.z, value.w);
	}

	void GLShader::SetUniform(const std::string& name, const glm::mat4& value) {
		if (!m_Program)
			return;
		glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
	}

	GLint GLShader::GetUniformLocation(const std::string& name) {
		PROFILE_FUNCTION();

		auto it = m_UniformLocations.find(name);
		if (it == m_UniformLocations.end()) {
			GLint location = glGetUniformLocation(m_Program, name.c_str());
			if (location == -1) {
				if (m_Logger)
					m_Logger->Warning("Uniform '{}' not found in shader", name);
				throw core::InvalidParameter("Uniform not found in shader");
			}
			m_UniformLocations[name] = location;
			return location;
		}

		return it->second;
	}
}
}

