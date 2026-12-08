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

#include <context/glLoader.h>

extern "C" {
PFN_GLACTIVETEXTURE ceegui_glActiveTexture = NULL;
PFN_GLATTACHSHADER ceegui_glAttachShader = NULL;
PFN_GLBINDBUFFER ceegui_glBindBuffer = NULL;
PFN_GLBINDSAMPLER ceegui_glBindSampler = NULL;
PFN_GLBINDTEXTURE ceegui_glBindTexture = NULL;
PFN_GLBINDVERTEXARRAY ceegui_glBindVertexArray = NULL;
PFN_GLBLENDEQUATION ceegui_glBlendEquation = NULL;
PFN_GLBLENDEQUATIONSEPARATE ceegui_glBlendEquationSeparate = NULL;
PFN_GLBLENDFUNCSEPARATE ceegui_glBlendFuncSeparate = NULL;
PFN_GLBUFFERDATA ceegui_glBufferData = NULL;
PFN_GLBUFFERSUBDATA ceegui_glBufferSubData = NULL;
PFN_GLCLEAR ceegui_glClear = NULL;
PFN_GLCLEARCOLOR ceegui_glClearColor = NULL;
PFN_GLCOMPILESHADER ceegui_glCompileShader = NULL;
PFN_GLCREATEPROGRAM ceegui_glCreateProgram = NULL;
PFN_GLCREATESHADER ceegui_glCreateShader = NULL;
PFN_GLDELETEBUFFERS ceegui_glDeleteBuffers = NULL;
PFN_GLDELETEPROGRAM ceegui_glDeleteProgram = NULL;
PFN_GLDELETESAMPLERS ceegui_glDeleteSamplers = NULL;
PFN_GLDELETESHADER ceegui_glDeleteShader = NULL;
PFN_GLDELETETEXTURES ceegui_glDeleteTextures = NULL;
PFN_GLDELETEVERTEXARRAYS ceegui_glDeleteVertexArrays = NULL;
PFN_GLDETACHSHADER ceegui_glDetachShader = NULL;
PFN_GLDISABLE ceegui_glDisable = NULL;
PFN_GLDISABLEVERTEXATTRIBARRAY ceegui_glDisableVertexAttribArray = NULL;
PFN_GLDRAWELEMENTS ceegui_glDrawElements = NULL;
PFN_GLDRAWELEMENTSBASEVERTEX ceegui_glDrawElementsBaseVertex = NULL;
PFN_GLENABLE ceegui_glEnable = NULL;
PFN_GLENABLEVERTEXATTRIBARRAY ceegui_glEnableVertexAttribArray = NULL;
PFN_GLFLUSH ceegui_glFlush = NULL;
PFN_GLGENBUFFERS ceegui_glGenBuffers = NULL;
PFN_GLGENSAMPLERS ceegui_glGenSamplers = NULL;
PFN_GLGENTEXTURES ceegui_glGenTextures = NULL;
PFN_GLGENVERTEXARRAYS ceegui_glGenVertexArrays = NULL;
PFN_GLGETATTRIBLOCATION ceegui_glGetAttribLocation = NULL;
PFN_GLGETERROR ceegui_glGetError = NULL;
PFN_GLGETINTEGERV ceegui_glGetIntegerv = NULL;
PFN_GLGETPROGRAMINFOLOG ceegui_glGetProgramInfoLog = NULL;
PFN_GLGETPROGRAMIV ceegui_glGetProgramiv = NULL;
PFN_GLGETSHADERINFOLOG ceegui_glGetShaderInfoLog = NULL;
PFN_GLGETSHADERIV ceegui_glGetShaderiv = NULL;
PFN_GLGETSTRING ceegui_glGetString = NULL;
PFN_GLGETSTRINGI ceegui_glGetStringi = NULL;
PFN_GLGETUNIFORMLOCATION ceegui_glGetUniformLocation = NULL;
PFN_GLGETVERTEXATTRIBPOINTERV ceegui_glGetVertexAttribPointerv = NULL;
PFN_GLGETVERTEXATTRIBIV ceegui_glGetVertexAttribiv = NULL;
PFN_GLISENABLED ceegui_glIsEnabled = NULL;
PFN_GLISPROGRAM ceegui_glIsProgram = NULL;
PFN_GLLINKPROGRAM ceegui_glLinkProgram = NULL;
PFN_GLPIXELSTOREI ceegui_glPixelStorei = NULL;
PFN_GLPOLYGONMODE ceegui_glPolygonMode = NULL;
PFN_GLREADPIXELS ceegui_glReadPixels = NULL;
PFN_GLSAMPLERPARAMETERI ceegui_glSamplerParameteri = NULL;
PFN_GLSCISSOR ceegui_glScissor = NULL;
PFN_GLSHADERSOURCE ceegui_glShaderSource = NULL;
PFN_GLTEXIMAGE2D ceegui_glTexImage2D = NULL;
PFN_GLTEXPARAMETERI ceegui_glTexParameteri = NULL;
PFN_GLTEXSUBIMAGE2D ceegui_glTexSubImage2D = NULL;
PFN_GLUNIFORM1I ceegui_glUniform1i = NULL;
PFN_GLUNIFORM2I ceegui_glUniform2i = NULL;
PFN_GLUNIFORM3I ceegui_glUniform3i = NULL;
PFN_GLUNIFORM4I ceegui_glUniform4i = NULL;
PFN_GLUNIFORM1F ceegui_glUniform1f = NULL;
PFN_GLUNIFORM2F ceegui_glUniform2f = NULL;
PFN_GLUNIFORM3F ceegui_glUniform3f = NULL;
PFN_GLUNIFORM4F ceegui_glUniform4f = NULL;
PFN_GLUNIFORMMATRIX4FV ceegui_glUniformMatrix4fv = NULL;
PFN_GLUSEPROGRAM ceegui_glUseProgram = NULL;
PFN_GLVERTEXATTRIBPOINTER ceegui_glVertexAttribPointer = NULL;
PFN_GLVIEWPORT ceegui_glViewport = NULL;
}

namespace cee::gui {
	int LoadProcs(GLGetProcAddressFn proc) {
		int result = 0;
		ceegui_glActiveTexture = reinterpret_cast<PFN_GLACTIVETEXTURE>(proc("glActiveTexture"));
		if (!ceegui_glActiveTexture)
			--result;

		ceegui_glAttachShader = reinterpret_cast<PFN_GLATTACHSHADER>(proc("glAttachShader"));
		if (!ceegui_glAttachShader)
			--result;

		ceegui_glBindBuffer = reinterpret_cast<PFN_GLBINDBUFFER>(proc("glBindBuffer"));
		if (!ceegui_glBindBuffer)
			--result;

		ceegui_glBindSampler = reinterpret_cast<PFN_GLBINDSAMPLER>(proc("glBindSampler"));
		if (!ceegui_glBindSampler)
			--result;

		ceegui_glBindTexture = reinterpret_cast<PFN_GLBINDTEXTURE>(proc("glBindTexture"));
		if (!ceegui_glBindTexture)
			--result;

		ceegui_glBindVertexArray = reinterpret_cast<PFN_GLBINDVERTEXARRAY>(proc("glBindVertexArray"));
		if (!ceegui_glBindVertexArray)
			--result;

		ceegui_glBlendEquation = reinterpret_cast<PFN_GLBLENDEQUATION>(proc("glBlendEquation"));
		if (!ceegui_glBlendEquation)
			--result;

		ceegui_glBlendEquationSeparate = reinterpret_cast<PFN_GLBLENDEQUATIONSEPARATE>(proc("glBlendEquationSeparate"));
		if (!ceegui_glBlendEquationSeparate)
			--result;

		ceegui_glBlendFuncSeparate = reinterpret_cast<PFN_GLBLENDFUNCSEPARATE>(proc("glBlendFuncSeparate"));
		if (!ceegui_glBlendFuncSeparate)
			--result;

		ceegui_glBufferData = reinterpret_cast<PFN_GLBUFFERDATA>(proc("glBufferData"));
		if (!ceegui_glBufferData)
			--result;

		ceegui_glBufferSubData = reinterpret_cast<PFN_GLBUFFERSUBDATA>(proc("glBufferSubData"));
		if (!ceegui_glBufferSubData)
			--result;

		ceegui_glClear = reinterpret_cast<PFN_GLCLEAR>(proc("glClear"));
		if (!ceegui_glClear)
			--result;

		ceegui_glClearColor = reinterpret_cast<PFN_GLCLEARCOLOR>(proc("glClearColor"));
		if (!ceegui_glClearColor)
			--result;

		ceegui_glCompileShader = reinterpret_cast<PFN_GLCOMPILESHADER>(proc("glCompileShader"));
		if (!ceegui_glCompileShader)
			--result;

		ceegui_glCreateProgram = reinterpret_cast<PFN_GLCREATEPROGRAM>(proc("glCreateProgram"));
		if (!ceegui_glCreateProgram)
			--result;

		ceegui_glCreateShader = reinterpret_cast<PFN_GLCREATESHADER>(proc("glCreateShader"));
		if (!ceegui_glCreateShader)
			--result;

		ceegui_glDeleteBuffers = reinterpret_cast<PFN_GLDELETEBUFFERS>(proc("glDeleteBuffers"));
		if (!ceegui_glDeleteBuffers)
			--result;

		ceegui_glDeleteProgram = reinterpret_cast<PFN_GLDELETEPROGRAM>(proc("glDeleteProgram"));
		if (!ceegui_glDeleteProgram)
			--result;

		ceegui_glDeleteSamplers = reinterpret_cast<PFN_GLDELETESAMPLERS>(proc("glDeleteSamplers"));
		if (!ceegui_glDeleteSamplers)
			--result;

		ceegui_glDeleteShader = reinterpret_cast<PFN_GLDELETESHADER>(proc("glDeleteShader"));
		if (!ceegui_glDeleteShader)
			--result;

		ceegui_glDeleteTextures = reinterpret_cast<PFN_GLDELETETEXTURES>(proc("glDeleteTextures"));
		if (!ceegui_glDeleteTextures)
			--result;

		ceegui_glDeleteVertexArrays = reinterpret_cast<PFN_GLDELETEVERTEXARRAYS>(proc("glDeleteVertexArrays"));
		if (!ceegui_glDeleteVertexArrays)
			--result;

		ceegui_glDetachShader = reinterpret_cast<PFN_GLDETACHSHADER>(proc("glDetachShader"));
		if (!ceegui_glDetachShader)
			--result;

		ceegui_glDisable = reinterpret_cast<PFN_GLDISABLE>(proc("glDisable"));
		if (!ceegui_glDisable)
			--result;

		ceegui_glDisableVertexAttribArray = reinterpret_cast<PFN_GLDISABLEVERTEXATTRIBARRAY>(proc("glDisableVertexAttribArray"));
		if (!ceegui_glDisableVertexAttribArray)
			--result;

		ceegui_glDrawElements = reinterpret_cast<PFN_GLDRAWELEMENTS>(proc("glDrawElements"));
		if (!ceegui_glDrawElements)
			--result;

		ceegui_glDrawElementsBaseVertex = reinterpret_cast<PFN_GLDRAWELEMENTSBASEVERTEX>(proc("glDrawElementsBaseVertex"));
		if (!ceegui_glDrawElementsBaseVertex)
			--result;

		ceegui_glEnable = reinterpret_cast<PFN_GLENABLE>(proc("glEnable"));
		if (!ceegui_glEnable)
			--result;

		ceegui_glEnableVertexAttribArray = reinterpret_cast<PFN_GLENABLEVERTEXATTRIBARRAY>(proc("glEnableVertexAttribArray"));
		if (!ceegui_glEnableVertexAttribArray)
			--result;

		ceegui_glFlush = reinterpret_cast<PFN_GLFLUSH>(proc("glFlush"));
		if (!ceegui_glFlush)
			--result;

		ceegui_glGenBuffers = reinterpret_cast<PFN_GLGENBUFFERS>(proc("glGenBuffers"));
		if (!ceegui_glGenBuffers)
			--result;

		ceegui_glGenSamplers = reinterpret_cast<PFN_GLGENSAMPLERS>(proc("glGenSamplers"));
		if (!ceegui_glGenSamplers)
			--result;

		ceegui_glGenTextures = reinterpret_cast<PFN_GLGENTEXTURES>(proc("glGenTextures"));
		if (!ceegui_glGenTextures)
			--result;

		ceegui_glGenVertexArrays = reinterpret_cast<PFN_GLGENVERTEXARRAYS>(proc("glGenVertexArrays"));
		if (!ceegui_glGenVertexArrays)
			--result;

		ceegui_glGetAttribLocation = reinterpret_cast<PFN_GLGETATTRIBLOCATION>(proc("glGetAttribLocation"));
		if (!ceegui_glGetAttribLocation)
			--result;

		ceegui_glGetError = reinterpret_cast<PFN_GLGETERROR>(proc("glGetError"));
		if (!ceegui_glGetError)
			--result;

		ceegui_glGetIntegerv = reinterpret_cast<PFN_GLGETINTEGERV>(proc("glGetIntegerv"));
		if (!ceegui_glGetIntegerv)
			--result;

		ceegui_glGetProgramInfoLog = reinterpret_cast<PFN_GLGETPROGRAMINFOLOG>(proc("glGetProgramInfoLog"));
		if (!ceegui_glGetProgramInfoLog)
			--result;

		ceegui_glGetProgramiv = reinterpret_cast<PFN_GLGETPROGRAMIV>(proc("glGetProgramiv"));
		if (!ceegui_glGetProgramiv)
			--result;

		ceegui_glGetShaderInfoLog = reinterpret_cast<PFN_GLGETSHADERINFOLOG>(proc("glGetShaderInfoLog"));
		if (!ceegui_glGetShaderInfoLog)
			--result;

		ceegui_glGetShaderiv = reinterpret_cast<PFN_GLGETSHADERIV>(proc("glGetShaderiv"));
		if (!ceegui_glGetShaderiv)
			--result;

		ceegui_glGetString = reinterpret_cast<PFN_GLGETSTRING>(proc("glGetString"));
		if (!ceegui_glGetString)
			--result;

		ceegui_glGetStringi = reinterpret_cast<PFN_GLGETSTRINGI>(proc("glGetStringi"));
		if (!ceegui_glGetStringi)
			--result;

		ceegui_glGetUniformLocation = reinterpret_cast<PFN_GLGETUNIFORMLOCATION>(proc("glGetUniformLocation"));
		if (!ceegui_glGetUniformLocation)
			--result;

		ceegui_glGetVertexAttribPointerv = reinterpret_cast<PFN_GLGETVERTEXATTRIBPOINTERV>(proc("glGetVertexAttribPointerv"));
		if (!ceegui_glGetVertexAttribPointerv)
			--result;

		ceegui_glGetVertexAttribiv = reinterpret_cast<PFN_GLGETVERTEXATTRIBIV>(proc("glGetVertexAttribiv"));
		if (!ceegui_glGetVertexAttribiv)
			--result;

		ceegui_glIsEnabled = reinterpret_cast<PFN_GLISENABLED>(proc("glIsEnabled"));
		if (!ceegui_glIsEnabled)
			--result;

		ceegui_glIsProgram = reinterpret_cast<PFN_GLISPROGRAM>(proc("glIsProgram"));
		if (!ceegui_glIsProgram)
			--result;

		ceegui_glLinkProgram = reinterpret_cast<PFN_GLLINKPROGRAM>(proc("glLinkProgram"));
		if (!ceegui_glLinkProgram)
			--result;

		ceegui_glPixelStorei = reinterpret_cast<PFN_GLPIXELSTOREI>(proc("glPixelStorei"));
		if (!ceegui_glPixelStorei)
			--result;

		ceegui_glPolygonMode = reinterpret_cast<PFN_GLPOLYGONMODE>(proc("glPolygonMode"));
		if (!ceegui_glPolygonMode)
			--result;

		ceegui_glReadPixels = reinterpret_cast<PFN_GLREADPIXELS>(proc("glReadPixels"));
		if (!ceegui_glReadPixels)
			--result;

		ceegui_glSamplerParameteri = reinterpret_cast<PFN_GLSAMPLERPARAMETERI>(proc("glSamplerParameteri"));
		if (!ceegui_glSamplerParameteri)
			--result;

		ceegui_glScissor = reinterpret_cast<PFN_GLSCISSOR>(proc("glScissor"));
		if (!ceegui_glScissor)
			--result;

		ceegui_glShaderSource = reinterpret_cast<PFN_GLSHADERSOURCE>(proc("glShaderSource"));
		if (!ceegui_glShaderSource)
			--result;

		ceegui_glTexImage2D = reinterpret_cast<PFN_GLTEXIMAGE2D>(proc("glTexImage2D"));
		if (!ceegui_glTexImage2D)
			--result;

		ceegui_glTexParameteri = reinterpret_cast<PFN_GLTEXPARAMETERI>(proc("glTexParameteri"));
		if (!ceegui_glTexParameteri)
			--result;

		ceegui_glTexSubImage2D = reinterpret_cast<PFN_GLTEXSUBIMAGE2D>(proc("glTexSubImage2D"));
		if (!ceegui_glTexSubImage2D)
			--result;

		ceegui_glUniform1i = reinterpret_cast<PFN_GLUNIFORM1I>(proc("glUniform1i"));
		if (!ceegui_glUniform1i)
			--result;

		ceegui_glUniform2i = reinterpret_cast<PFN_GLUNIFORM2I>(proc("glUniform2i"));
		if (!ceegui_glUniform2i)
			--result;

		ceegui_glUniform3i = reinterpret_cast<PFN_GLUNIFORM3I>(proc("glUniform3i"));
		if (!ceegui_glUniform3i)
			--result;

		ceegui_glUniform4i = reinterpret_cast<PFN_GLUNIFORM4I>(proc("glUniform4i"));
		if (!ceegui_glUniform4i)
			--result;

		ceegui_glUniform1f = reinterpret_cast<PFN_GLUNIFORM1F>(proc("glUniform1f"));
		if (!ceegui_glUniform1f)
			--result;

		ceegui_glUniform2f = reinterpret_cast<PFN_GLUNIFORM2F>(proc("glUniform2f"));
		if (!ceegui_glUniform2f)
			--result;

		ceegui_glUniform3f = reinterpret_cast<PFN_GLUNIFORM3F>(proc("glUniform3f"));
		if (!ceegui_glUniform3f)
			--result;

		ceegui_glUniform4f = reinterpret_cast<PFN_GLUNIFORM4F>(proc("glUniform4f"));
		if (!ceegui_glUniform4f)
			--result;

		ceegui_glUniformMatrix4fv = reinterpret_cast<PFN_GLUNIFORMMATRIX4FV>(proc("glUniformMatrix4fv"));
		if (!ceegui_glUniformMatrix4fv)
			--result;

		ceegui_glUseProgram = reinterpret_cast<PFN_GLUSEPROGRAM>(proc("glUseProgram"));
		if (!ceegui_glUseProgram)
			--result;

		ceegui_glVertexAttribPointer = reinterpret_cast<PFN_GLVERTEXATTRIBPOINTER>(proc("glVertexAttribPointer"));
		if (!ceegui_glVertexAttribPointer)
			--result;

		ceegui_glViewport = reinterpret_cast<PFN_GLVIEWPORT>(proc("glViewport"));
		if (!ceegui_glViewport)
			--result;

		if (result < 0)
			ClearProcs();

		return result;
	}

	void ClearProcs() {
		ceegui_glActiveTexture = nullptr;
		ceegui_glAttachShader = nullptr;
		ceegui_glBindBuffer = nullptr;
		ceegui_glBindSampler = nullptr;
		ceegui_glBindTexture = nullptr;
		ceegui_glBindVertexArray = nullptr;
		ceegui_glBlendEquation = nullptr;
		ceegui_glBlendEquationSeparate = nullptr;
		ceegui_glBlendFuncSeparate = nullptr;
		ceegui_glBufferData = nullptr;
		ceegui_glBufferSubData = nullptr;
		ceegui_glClear = nullptr;
		ceegui_glClearColor = nullptr;
		ceegui_glCompileShader = nullptr;
		ceegui_glCreateProgram = nullptr;
		ceegui_glCreateShader = nullptr;
		ceegui_glDeleteBuffers = nullptr;
		ceegui_glDeleteProgram = nullptr;
		ceegui_glDeleteSamplers = nullptr;
		ceegui_glDeleteShader = nullptr;
		ceegui_glDeleteTextures = nullptr;
		ceegui_glDeleteVertexArrays = nullptr;
		ceegui_glDetachShader = nullptr;
		ceegui_glDisable = nullptr;
		ceegui_glDisableVertexAttribArray = nullptr;
		ceegui_glDrawElements = nullptr;
		ceegui_glDrawElementsBaseVertex = nullptr;
		ceegui_glEnable = nullptr;
		ceegui_glEnableVertexAttribArray = nullptr;
		ceegui_glFlush = nullptr;
		ceegui_glGenBuffers = nullptr;
		ceegui_glGenSamplers = nullptr;
		ceegui_glGenTextures = nullptr;
		ceegui_glGenVertexArrays = nullptr;
		ceegui_glGetAttribLocation = nullptr;
		ceegui_glGetError = nullptr;
		ceegui_glGetIntegerv = nullptr;
		ceegui_glGetProgramInfoLog = nullptr;
		ceegui_glGetProgramiv = nullptr;
		ceegui_glGetShaderInfoLog = nullptr;
		ceegui_glGetShaderiv = nullptr;
		ceegui_glGetString = nullptr;
		ceegui_glGetStringi = nullptr;
		ceegui_glGetUniformLocation = nullptr;
		ceegui_glGetVertexAttribPointerv = nullptr;
		ceegui_glGetVertexAttribiv = nullptr;
		ceegui_glIsEnabled = nullptr;
		ceegui_glIsProgram = nullptr;
		ceegui_glLinkProgram = nullptr;
		ceegui_glPixelStorei = nullptr;
		ceegui_glPolygonMode = nullptr;
		ceegui_glReadPixels = nullptr;
		ceegui_glSamplerParameteri = nullptr;
		ceegui_glScissor = nullptr;
		ceegui_glShaderSource = nullptr;
		ceegui_glTexImage2D = nullptr;
		ceegui_glTexParameteri = nullptr;
		ceegui_glTexSubImage2D = nullptr;
		ceegui_glUniform1i = nullptr;
		ceegui_glUniformMatrix4fv = nullptr;
		ceegui_glUseProgram = nullptr;
		ceegui_glVertexAttribPointer = nullptr;
		ceegui_glViewport = nullptr;
	}
}

