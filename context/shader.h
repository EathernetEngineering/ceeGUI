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

#ifndef CEE_GUI_CTX_SHADER_H_
#define CEE_GUI_CTX_SHADER_H_

#include <config.h>
#include <cee/core/except.h>
#include <cee/log/log.h>

#include <glm/mat4x4.hpp>

#include <string>

namespace cee::gui {
	class ShaderCompilerError : public core::Error {
	public:
		explicit ShaderCompilerError(const std::string &what) : Error(what) {}
		explicit ShaderCompilerError(const char *what) : Error(what) {}
		ShaderCompilerError(const ShaderCompilerError &other) = default;
		ShaderCompilerError &operator=(const ShaderCompilerError &other) = default;
	};

	class Shader {
	protected:
		Shader(log::Logger *logger);

	public:
		virtual ~Shader();

		virtual void Bind() = 0;
		virtual void SetUniform(const std::string &name, float value) = 0;
		virtual void SetUniform(const std::string &name, const glm::vec2 &value) = 0;
		virtual void SetUniform(const std::string &name, const glm::vec3 &value) = 0;
		virtual void SetUniform(const std::string &name, const glm::vec4 &value) = 0;
		virtual void SetUniform(const std::string &name, const glm::mat4 &value) = 0;

	public:
		static std::unique_ptr<Shader> Create(std::string_view vertSrc, std::string_view fragSrc, log::Logger *logger);

	protected:
		log::Logger *m_Logger;
	};

	inline void PrettyPrintShaderErrorLog(const char *log, log::Logger *logger) {
		if (!logger)
			return;

		std::string_view logView(log);
		size_t pos = 0;
		while (pos < logView.size()) {
			size_t nextPos = logView.find('\n', pos);
			if (nextPos == std::string_view::npos) {
				nextPos = logView.size();
			}
			std::string_view line = logView.substr(pos, nextPos - pos);
			logger->Warning("\t{}", line);
			pos = nextPos + 1;
		}
	}
}

#endif

