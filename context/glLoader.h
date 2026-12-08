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

#ifndef CEE_GUI_CONTEXT_GL_LOADER_H_
#define CEE_GUI_CONTEXT_GL_LOADER_H_

#include <functional>

#include <KHR/khrplatform.h>

#ifdef __cplusplus
extern "C" {
#endif
#ifndef GL_VERSION_1_0
typedef void GLvoid;
typedef unsigned int GLenum;

typedef khronos_float_t GLfloat;
typedef int GLint;
typedef int GLsizei;
typedef unsigned int GLbitfield;
typedef double GLdouble;
typedef unsigned int GLuint;
typedef unsigned char GLboolean;
typedef khronos_uint8_t GLubyte;

#define GL_COLOR_BUFFER_BIT               0x00004000
#define GL_NONE                           0
#define GL_FALSE                          0
#define GL_TRUE                           1
#define GL_TRIANGLES                      0x0004
#define GL_ONE                            1
#define GL_SRC_ALPHA                      0x0302
#define GL_ONE_MINUS_SRC_ALPHA            0x0303
#define GL_FRONT                          0x0404
#define GL_BACK                           0x0405
#define GL_FRONT_AND_BACK                 0x0408
#define GL_POLYGON_MODE                   0x0B40
#define GL_CULL_FACE                      0x0B44
#define GL_DEPTH_TEST                     0x0B71
#define GL_STENCIL_TEST                   0x0B90
#define GL_VIEWPORT                       0x0BA2
#define GL_BLEND                          0x0BE2
#define GL_SCISSOR_BOX                    0x0C10
#define GL_SCISSOR_TEST                   0x0C11
#define GL_UNPACK_ROW_LENGTH              0x0CF2
#define GL_UNPACK_ALIGNMENT               0x0CF5
#define GL_PACK_ALIGNMENT                 0x0D05
#define GL_MAX_TEXTURE_SIZE               0x0D33
#define GL_TEXTURE_2D                     0x0DE1
#define GL_UNSIGNED_BYTE                  0x1401
#define GL_UNSIGNED_SHORT                 0x1403
#define GL_UNSIGNED_INT                   0x1405
#define GL_FLOAT                          0x1406
#define GL_RED                            0x1903
#define GL_RGB                            0x1907
#define GL_RGBA                           0x1908
#define GL_FILL                           0x1B02
#define GL_VENDOR                         0x1F00
#define GL_RENDERER                       0x1F01
#define GL_VERSION                        0x1F02
#define GL_EXTENSIONS                     0x1F03
#define GL_NEAREST                        0x2600
#define GL_LINEAR                         0x2601
#define GL_TEXTURE_MAG_FILTER             0x2800
#define GL_TEXTURE_MIN_FILTER             0x2801
#define GL_TEXTURE_WRAP_S                 0x2802
#define GL_TEXTURE_WRAP_T                 0x2803
#define GL_REPEAT                         0x2901
#define GL_R8                             0x8229
#define GL_SHADING_LANGUAGE_VERSION       0x8B8C
#define GL_DYNAMIC_DRAW                   0x88E8

typedef void(*PFN_GLPOLYGONMODE)(GLenum face, GLenum mode);
typedef void(*PFN_GLSCISSOR)(GLint x, GLint y, GLsizei width, GLsizei height);
typedef void(*PFN_GLTEXPARAMETERI)(GLenum target, GLenum pname, GLint param);
typedef void(*PFN_GLTEXIMAGE2D)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels);
typedef void(*PFN_GLCLEAR)(GLbitfield mask);
typedef void(*PFN_GLCLEARCOLOR)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
typedef void(*PFN_GLDISABLE)(GLenum cap);
typedef void(*PFN_GLENABLE)(GLenum cap);
typedef void(*PFN_GLFLUSH)(void);
typedef void(*PFN_GLPIXELSTOREI)(GLenum pname, GLint param);
typedef void(*PFN_GLREADPIXELS)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels);
typedef GLenum(*PFN_GLGETERROR)(void);
typedef void(*PFN_GLGETINTEGERV)(GLenum pname, GLint *data);
typedef const GLubyte *(*PFN_GLGETSTRING)(GLenum name);
typedef GLboolean(*PFN_GLISENABLED)(GLenum cap);
typedef void(*PFN_GLVIEWPORT)(GLint x, GLint y, GLsizei width, GLsizei height);
#ifdef GL_GLEXT_PROTOTYPES
void glPolygonMode(GLenum face, GLenum mode);
void glScissor(GLint x, GLint y, GLsizei width, GLsizei height);
void glTexParameteri(GLenum target, GLenum pname, GLint param);
void glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels);
void glClear(GLbitfield mask);
void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
void glDisable(GLenum cap);
void glEnable(GLenum cap);
void glFlush(void);
void glPixelStorei(GLenum pname, GLint param);
void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels);
GLenum glGetError(void);
void glGetIntegerv(GLenum pname, GLint *data);
const GLubyte *glGetString(GLenum name);
GLboolean glIsEnabled(GLenum cap);
void glViewport(GLint x, GLint y, GLsizei width, GLsizei height);
#endif
#endif /* GL_VERSION_1_0 */

#ifndef GL_VERSION_1_1
typedef khronos_float_t GLclampf;
typedef double GLclampd;

#define GL_TEXTURE_BINDING_2D             0x8069

typedef void(*PFN_GLDRAWELEMENTS)(GLenum mode, GLsizei count, GLenum type, const void *indices);
typedef void(*PFN_GLTEXSUBIMAGE2D)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels);
typedef void(*PFN_GLBINDTEXTURE)(GLenum target, GLuint texture);
typedef void(*PFN_GLDELETETEXTURES)(GLsizei n, GLuint *textures);
typedef void(*PFN_GLGENTEXTURES)(GLsizei n, GLuint *textures);
#ifdef GL_GLEXT_PROTOTYPES
void glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices);
void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels);
void glBindTexture(GLenum target, GLuint texture);
void glDeleteTextures(GLsizei n, GLuint *textures);
void glGenTextures(GLsizei n, GLuint *textures);
#endif
#endif /* GL_VERSION_1_1 */

#ifndef GL_VERSION_1_2
#define GL_CLAMP_TO_EDGE                  0x812F
#endif /* GL_VERSION_1_2 */

#ifndef GL_VERSION_1_3
#define GL_TEXTURE0                       0x84C0
#define GL_ACTIVE_TEXTURE                 0x84E0

typedef void(*PFN_GLACTIVETEXTURE)(GLenum texture);
#ifdef GL_GLEXT_PROTOTYPES
void glActiveTexture(GLenum texture);
#endif
#endif /* GL_VERSION_1_3 */

#ifndef GL_VERSION_1_4
#define GL_BLEND_DST_RGB                  0x80C8
#define GL_BLEND_SRC_RGB                  0x80C9
#define GL_BLEND_DST_ALPHA                0x80CA
#define GL_BLEND_SRC_ALPHA                0x80CB
#define GL_FUNC_ADD                       0x8006

typedef void(*PFN_GLBLENDFUNCSEPARATE)(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
typedef void(*PFN_GLBLENDEQUATION)(GLenum mode);
#ifdef GL_GLEXT_PROTOTYPES
void glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
void glBlendEquation(GLenum mode);
#endif
#endif /* GL_VERSION_1_4 */

#ifndef GL_VERSION_1_5
typedef khronos_ssize_t GLsizeiptr;
typedef khronos_intptr_t GLintptr;
#define GL_ARRAY_BUFFER                   0x8892
#define GL_ELEMENT_ARRAY_BUFFER           0x8893
#define GL_ARRAY_BUFFER_BINDING           0x8894
#define GL_ELEMENT_ARRAY_BUFFER_BINDING   0x8895
#define GL_STREAM_DRAW                    0x88E0

typedef void(*PFN_GLBINDBUFFER)(GLenum target, GLuint buffer);
typedef void(*PFN_GLDELETEBUFFERS)(GLsizei n, GLuint *buffers);
typedef void(*PFN_GLGENBUFFERS)(GLsizei n, GLuint *buffers);
typedef void(*PFN_GLBUFFERDATA)(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
typedef void(*PFN_GLBUFFERSUBDATA)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data);
#ifdef GL_GLEXT_PROTOTYPES
void glBindBuffer(GLenum target, GLuint buffer);
void glDeleteBuffers(GLsizei n, GLuint *buffers);
void glGenBuffers(GLsizei n, GLuint *buffers);
void glBufferData(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void *data);
#endif
#endif /* GL_VERSION_1_5 */

#ifndef GL_VERSION_2_0
typedef char GLchar;
typedef khronos_int16_t GLshort;
typedef khronos_int8_t GLbyte;
typedef khronos_uint16_t GLushort;
#define GL_BLEND_EQUATION_RGB             0x8009
#define GL_VERTEX_ATTRIB_ARRAY_ENABLED    0x8622
#define GL_VERTEX_ATTRIB_ARRAY_SIZE       0x8623
#define GL_VERTEX_ATTRIB_ARRAY_STRIDE     0x8624
#define GL_VERTEX_ATTRIB_ARRAY_TYPE       0x8625
#define GL_VERTEX_ATTRIB_ARRAY_POINTER    0x8645
#define GL_BLEND_EQUATION_ALPHA           0x883D
#define GL_VERTEX_ATTRIB_ARRAY_NORMALIZED 0x886A
#define GL_FRAGMENT_SHADER                0x8B30
#define GL_VERTEX_SHADER                  0x8B31
#define GL_COMPILE_STATUS                 0x8B81
#define GL_LINK_STATUS                    0x8B82
#define GL_INFO_LOG_LENGTH                0x8B84
#define GL_CURRENT_PROGRAM                0x8B8D
#define GL_LOWER_LEFT                     0x8CA1
#define GL_UPPER_LEFT                     0x8CA2

typedef void(*PFN_GLBLENDEQUATIONSEPARATE)(GLenum modeRGB, GLenum modeAlpha);
typedef void(*PFN_GLATTACHSHADER)(GLuint program, GLuint shader);
typedef void(*PFN_GLCOMPILESHADER)(GLuint shader);
typedef GLuint(*PFN_GLCREATEPROGRAM)(void);
typedef GLuint(*PFN_GLCREATESHADER)(GLenum type);
typedef void(*PFN_GLDELETEPROGRAM)(GLuint program);
typedef void(*PFN_GLDELETESHADER)(GLuint shader);
typedef void(*PFN_GLDETACHSHADER)(GLuint program, GLuint shader);
typedef void(*PFN_GLDISABLEVERTEXATTRIBARRAY)(GLuint index);
typedef void(*PFN_GLENABLEVERTEXATTRIBARRAY)(GLuint index);
typedef GLint(*PFN_GLGETATTRIBLOCATION)(GLuint program, const GLchar *name);
typedef void(*PFN_GLGETPROGRAMIV)(GLuint program, GLenum pname, GLint *params);
typedef void(*PFN_GLGETPROGRAMINFOLOG)(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void(*PFN_GLGETSHADERIV)(GLuint shader, GLenum pname, GLint *params);
typedef void(*PFN_GLGETSHADERINFOLOG)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef GLint(*PFN_GLGETUNIFORMLOCATION)(GLuint program, const GLchar *name);
typedef void(*PFN_GLGETVERTEXATTRIBIV)(GLenum d);
typedef void(*PFN_GLGETVERTEXATTRIBPOINTERV)(GLuint index, GLenum pname, void **pointer);
typedef GLboolean(*PFN_GLISPROGRAM)(GLuint program);
typedef void(*PFN_GLLINKPROGRAM)(GLuint program);
typedef void(*PFN_GLSHADERSOURCE)(GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length);
typedef void(*PFN_GLUSEPROGRAM)(GLuint program);
typedef void(*PFN_GLUNIFORM1I)(GLint location, GLint v0);
typedef void(*PFN_GLUNIFORM2I)(GLint location, GLint v0, GLint v1);
typedef void(*PFN_GLUNIFORM3I)(GLint location, GLint v0, GLint v1, GLint v2);
typedef void(*PFN_GLUNIFORM4I)(GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
typedef void(*PFN_GLUNIFORM1F)(GLint location, GLfloat v0);
typedef void(*PFN_GLUNIFORM2F)(GLint location, GLfloat v0, GLfloat v1);
typedef void(*PFN_GLUNIFORM3F)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
typedef void(*PFN_GLUNIFORM4F)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
typedef void(*PFN_GLUNIFORMMATRIX4FV)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void(*PFN_GLVERTEXATTRIBPOINTER)(GLuint index, GLint size, GLenum tpye, GLboolean normalized, GLsizei stride, const void *pointer);
#ifdef GL_GLEXT_PROTOTYPES
void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha);
void glAttachShader(GLuint program, GLuint shader);
void glCompileShader(GLuint shader);
GLuint glCreateProgram(void);
GLuint glCreateShader(GLenum type);
void glDeleteProgram(GLuint program);
void glDeleteShader(GLuint shader);
void glDetachShader(GLuint program, GLuint shader);
void glDisableVertexAttribArray(GLuint index);
void glEnableVertexAttribArray(GLuint index);
GLint glGetAttribLocation(GLuint program, const GLchar *name);
void glGetProgramiv(GLuint program, GLenum pname, GLint *params);
void glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
void glGetShaderiv(GLuint shader, GLenum pname, GLint *params);
void glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
GLint glGetUniformLocation(GLuint program, const GLchar *name);
void glGetVertexAttribiv(GLenum d);
void glGetVertexAttribPointerv(GLuint index, GLenum pname, void **pointer);
GLboolean glIsProgram(GLuint program);
void glLinkProgram(GLuint program);
void glShaderSource(GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length);
void glUseProgram(GLuint program);
void glUniform1i(GLint location, GLint v0);
void glUniform2i(GLint location, GLint v0, GLint v1);
void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2);
void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
void glUniform1f(GLint location, GLfloat v0);
void glUniform2f(GLint location, GLfloat v0, GLfloat v1);
void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
void glVertexAttribPointer(GLuint index, GLint size, GLenum tpye, GLboolean normalized, GLsizei stride, const void *pointer);
#endif
#endif /* GL_VERSION_2_0 */

#ifndef GL_VERSION_2_1
#define GL_PIXEL_UNPACK_BUFFER            0x88EC
#define GL_PIXEL_UNPACK_BUFFER_BINDING    0x88EF
#endif /* GL_VERSION_2_1 */

#ifndef GL_VERSION_3_0
typedef khronos_uint16_t GLhalf;
#define GL_MAJOR_VERSION                  0x821B
#define GL_MINOR_VERSION                  0x821C
#define GL_NUM_EXTENSIONS                 0x821D
#define GL_FRAMEBUFFER_SRGB               0x8DB9
#define GL_VERTEX_ARRAY_BINDING           0x85B5

typedef void(*PFN_GLGETBOOLEANIV)(GLenum target, GLuint index, GLboolean *data);
typedef void(*PFN_GLGETINTEGERIV)(GLenum target, GLuint index, GLint *data);
typedef const GLubyte *(*PFN_GLGETSTRINGI)(GLenum name, GLuint index);
typedef void(*PFN_GLBINDVERTEXARRAY)(GLuint array);
typedef void(*PFN_GLDELETEVERTEXARRAYS)(GLsizei n, const GLuint *arrays);
typedef void(*PFN_GLGENVERTEXARRAYS)(GLsizei n, GLuint *arrays);
#ifdef GL_GLEXT_PROTOTYPES
const GLubyte *glGetStringi(GLenum name, GLuint index);
void glBindVertexArray(GLuint array);
void glDeleteVertexArrays(GLsizei n, const GLuint *arrays);
void glGenVertexArrays(GLsizei n, GLuint *arrays);
#endif
#endif /* GL_VERSION_3_0 */

#ifndef GL_VERSION_3_1
#define GL_VERSION_3_1 1
#define GL_PRIMITIVE_RESTART              0x8F9D
#endif /* GL_VERSION_3_1 */

#ifndef GL_VERSION_3_2
#define GL_VERSION_3_2 1
typedef struct __GLsync *GLsync;
typedef khronos_uint64_t GLuint64;
typedef khronos_int64_t GLint64;
#define GL_CONTEXT_COMPATIBILITY_PROFILE_BIT 0x00000002
#define GL_CONTEXT_PROFILE_MASK           0x9126

typedef void(*PFN_GLDRAWELEMENTSBASEVERTEX)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint baseVertex);
typedef void(*PFN_GLGETINTEGER64IV)(GLenum target, GLuint index, GLint64 *data);
#ifdef GL_GLEXT_PROTOTYPES
void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint baseVertex);
#endif
#endif /* GL_VERSION_3_2 */

#ifndef GL_VERSION_3_3
#define GL_VERSION_3_3 1
#define GL_SAMPLER_BINDING                0x8919

typedef void(*PFN_GLGENSAMPLERS)(GLsizei count, GLuint *samplers);
typedef void(*PFN_GLDELETESAMPLERS)(GLsizei count, const GLuint *samplers);
typedef void(*PFN_GLBINDSAMPLER)(GLuint unit, GLuint sampler);
typedef void(*PFN_GLSAMPLERPARAMETERI)(GLuint sampler, GLenum pname, GLint param);
#ifdef GL_GLEXT_PROTOTYPES
void glGenSamplers(GLsizei count, GLuint *samplers);
void glDeleteSamplers(GLsizei count, const GLuint *samplers);
void glBindSampler(GLuint unit, GLuint sampler);
void glSamplerParameteri(GLuint sampler, GLenum pname, GLint param);
#endif
#endif /* GL_VERSION_3_3 */

#ifndef GL_VERSION_4_1
typedef void(*PFN_GLGETFLOATIV)(GLenum target, GLuint index, GLfloat *data);
typedef void(*PFN_GLGETDOUBLEIV)(GLenum target, GLuint index, GLdouble *data);
#endif /* GL_VERSION_4_1 */

#ifndef GL_VERSION_4_3
typedef void(*PFN_GLDEBUGPROC)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userParam);
#endif /* GL_VERSION_4_3 */

#ifndef GL_VERSION_4_5
#define GL_CLIP_ORIGIN                    0x935C
typedef void(*PFN_GLGETTRANSFORMFEEDBACKIV)(GLuint xfb, GLenum pname, GLuint index, GLint *param);
typedef void(*PFN_GLGETTRANSFORMFEEDBACKI64V)(GLuint xfb, GLenum pname, GLuint index, GLint64 *param);
#endif /* GL_VERSION_4_5 */

#ifndef GL_ARB_bindless_texture
typedef khronos_uint64_t GLuint64EXT;
#endif /* GL_ARB_bindless_texture */

#ifndef GL_ARB_cl_event
struct _cl_context;
struct _cl_event;
#endif /* GL_ARB_cl_event */

#ifndef GL_ARB_clip_control
#define GL_ARB_clip_control 1
#endif /* GL_ARB_clip_control */

#ifndef GL_ARB_debug_output
typedef void(*GLDEBUGPROCARB)(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userParam);
#endif /* GL_ARB_debug_output */

#ifndef GL_EXT_EGL_image_storage
typedef void *GLeglImageOES;
#endif /* GL_EXT_EGL_image_storage */

#ifndef GL_EXT_direct_state_access
typedef void(*PFN_GLGETFLOATIVEXT)(GLenum pname, GLuint index, GLfloat *params);
typedef void(*PFN_GLGETDOUBLEIVEXT)(GLenum pname, GLuint index, GLdouble *params);
typedef void(*PFN_GLGETPOINTERIVEXT)(GLenum pname, GLuint index, void **params);
typedef void(*PFN_GLGETVERTEXARRAYINTEGERIVEXT)(GLuint vaobj, GLuint index, GLenum pname, GLint *param);
typedef void(*PFN_GLGETVERTEXARRAYPOINTERIVEXT)(GLuint vaobj, GLuint index, GLenum pname, void **param);
#endif /* GL_EXT_direct_state_access */

#ifndef GL_NV_draw_vulkan_image
typedef void(*GLVULKANPROCNV)(void);
#endif /* GL_NV_draw_vulkan_image */

#ifndef GL_NV_gpu_shader5
typedef khronos_int64_t GLint64EXT;
#endif /* GL_NV_gpu_shader5 */

#ifndef GL_NV_vertex_buffer_unified_memory
typedef void(*PFN_GLGETINTEGERUI64IVNV)(GLenum value, GLuint index, GLuint64EXT *result);
#endif /* GL_NV_vertex_buffer_unified_memory */

extern PFN_GLACTIVETEXTURE ceegui_glActiveTexture;
extern PFN_GLATTACHSHADER ceegui_glAttachShader;
extern PFN_GLBINDBUFFER ceegui_glBindBuffer;
extern PFN_GLBINDSAMPLER ceegui_glBindSampler;
extern PFN_GLBINDTEXTURE ceegui_glBindTexture;
extern PFN_GLBINDVERTEXARRAY ceegui_glBindVertexArray;
extern PFN_GLBLENDEQUATION ceegui_glBlendEquation;
extern PFN_GLBLENDEQUATIONSEPARATE ceegui_glBlendEquationSeparate;
extern PFN_GLBLENDFUNCSEPARATE ceegui_glBlendFuncSeparate;
extern PFN_GLBUFFERDATA ceegui_glBufferData;
extern PFN_GLBUFFERSUBDATA ceegui_glBufferSubData;
extern PFN_GLCLEAR ceegui_glClear;
extern PFN_GLCLEARCOLOR ceegui_glClearColor;
extern PFN_GLCOMPILESHADER ceegui_glCompileShader;
extern PFN_GLCREATEPROGRAM ceegui_glCreateProgram;
extern PFN_GLCREATESHADER ceegui_glCreateShader;
extern PFN_GLDELETEBUFFERS ceegui_glDeleteBuffers;
extern PFN_GLDELETEPROGRAM ceegui_glDeleteProgram;
extern PFN_GLDELETESAMPLERS ceegui_glDeleteSamplers;
extern PFN_GLDELETESHADER ceegui_glDeleteShader;
extern PFN_GLDELETETEXTURES ceegui_glDeleteTextures;
extern PFN_GLDELETEVERTEXARRAYS ceegui_glDeleteVertexArrays;
extern PFN_GLDETACHSHADER ceegui_glDetachShader;
extern PFN_GLDISABLE ceegui_glDisable;
extern PFN_GLDISABLEVERTEXATTRIBARRAY ceegui_glDisableVertexAttribArray;
extern PFN_GLDRAWELEMENTS ceegui_glDrawElements;
extern PFN_GLDRAWELEMENTSBASEVERTEX ceegui_glDrawElementsBaseVertex;
extern PFN_GLENABLE ceegui_glEnable;
extern PFN_GLENABLEVERTEXATTRIBARRAY ceegui_glEnableVertexAttribArray;
extern PFN_GLFLUSH ceegui_glFlush;
extern PFN_GLGENBUFFERS ceegui_glGenBuffers;
extern PFN_GLGENSAMPLERS ceegui_glGenSamplers;
extern PFN_GLGENTEXTURES ceegui_glGenTextures;
extern PFN_GLGENVERTEXARRAYS ceegui_glGenVertexArrays;
extern PFN_GLGETATTRIBLOCATION ceegui_glGetAttribLocation;
extern PFN_GLGETERROR ceegui_glGetError;
extern PFN_GLGETINTEGERV ceegui_glGetIntegerv;
extern PFN_GLGETPROGRAMINFOLOG ceegui_glGetProgramInfoLog;
extern PFN_GLGETPROGRAMIV ceegui_glGetProgramiv;
extern PFN_GLGETSHADERINFOLOG ceegui_glGetShaderInfoLog;
extern PFN_GLGETSHADERIV ceegui_glGetShaderiv;
extern PFN_GLGETSTRING ceegui_glGetString;
extern PFN_GLGETSTRINGI ceegui_glGetStringi;
extern PFN_GLGETUNIFORMLOCATION ceegui_glGetUniformLocation;
extern PFN_GLGETVERTEXATTRIBPOINTERV ceegui_glGetVertexAttribPointerv;
extern PFN_GLGETVERTEXATTRIBIV ceegui_glGetVertexAttribiv;
extern PFN_GLISENABLED ceegui_glIsEnabled;
extern PFN_GLISPROGRAM ceegui_glIsProgram;
extern PFN_GLLINKPROGRAM ceegui_glLinkProgram;
extern PFN_GLPIXELSTOREI ceegui_glPixelStorei;
extern PFN_GLPOLYGONMODE ceegui_glPolygonMode;
extern PFN_GLREADPIXELS ceegui_glReadPixels;
extern PFN_GLSAMPLERPARAMETERI ceegui_glSamplerParameteri;
extern PFN_GLSCISSOR ceegui_glScissor;
extern PFN_GLSHADERSOURCE ceegui_glShaderSource;
extern PFN_GLTEXIMAGE2D ceegui_glTexImage2D;
extern PFN_GLTEXPARAMETERI ceegui_glTexParameteri;
extern PFN_GLTEXSUBIMAGE2D ceegui_glTexSubImage2D;
extern PFN_GLUNIFORM1I ceegui_glUniform1i;
extern PFN_GLUNIFORM2I ceegui_glUniform2i;
extern PFN_GLUNIFORM3I ceegui_glUniform3i;
extern PFN_GLUNIFORM4I ceegui_glUniform4i;
extern PFN_GLUNIFORM1F ceegui_glUniform1f;
extern PFN_GLUNIFORM2F ceegui_glUniform2f;
extern PFN_GLUNIFORM3F ceegui_glUniform3f;
extern PFN_GLUNIFORM4F ceegui_glUniform4f;
extern PFN_GLUNIFORMMATRIX4FV ceegui_glUniformMatrix4fv;
extern PFN_GLUSEPROGRAM ceegui_glUseProgram;
extern PFN_GLVERTEXATTRIBPOINTER ceegui_glVertexAttribPointer;
extern PFN_GLVIEWPORT ceegui_glViewport;

#define glActiveTexture ceegui_glActiveTexture
#define glAttachShader ceegui_glAttachShader
#define glBindBuffer ceegui_glBindBuffer
#define glBindSampler ceegui_glBindSampler
#define glBindTexture ceegui_glBindTexture
#define glBindVertexArray ceegui_glBindVertexArray
#define glBlendEquation ceegui_glBlendEquation
#define glBlendEquationSeparate ceegui_glBlendEquationSeparate
#define glBlendFuncSeparate ceegui_glBlendFuncSeparate
#define glBufferData ceegui_glBufferData
#define glBufferSubData ceegui_glBufferSubData
#define glClear ceegui_glClear
#define glClearColor ceegui_glClearColor
#define glCompileShader ceegui_glCompileShader
#define glCreateProgram ceegui_glCreateProgram
#define glCreateShader ceegui_glCreateShader
#define glDeleteBuffers ceegui_glDeleteBuffers
#define glDeleteProgram ceegui_glDeleteProgram
#define glDeleteSamplers ceegui_glDeleteSamplers
#define glDeleteShader ceegui_glDeleteShader
#define glDeleteTextures ceegui_glDeleteTextures
#define glDeleteVertexArrays ceegui_glDeleteVertexArrays
#define glDetachShader ceegui_glDetachShader
#define glDisable ceegui_glDisable
#define glDisableVertexAttribArray ceegui_glDisableVertexAttribArray
#define glDrawElements ceegui_glDrawElements
#define glDrawElementsBaseVertex ceegui_glDrawElementsBaseVertex
#define glEnable ceegui_glEnable
#define glEnableVertexAttribArray ceegui_glEnableVertexAttribArray
#define glFlush ceegui_glFlush
#define glGenBuffers ceegui_glGenBuffers
#define glGenSamplers ceegui_glGenSamplers
#define glGenTextures ceegui_glGenTextures
#define glGenVertexArrays ceegui_glGenVertexArrays
#define glGetAttribLocation ceegui_glGetAttribLocation
#define glGetError ceegui_glGetError
#define glGetIntegerv ceegui_glGetIntegerv
#define glGetProgramInfoLog ceegui_glGetProgramInfoLog
#define glGetProgramiv ceegui_glGetProgramiv
#define glGetShaderInfoLog ceegui_glGetShaderInfoLog
#define glGetShaderiv ceegui_glGetShaderiv
#define glGetString ceegui_glGetString
#define glGetStringi ceegui_glGetStringi
#define glGetUniformLocation ceegui_glGetUniformLocation
#define glGetVertexAttribPointerv ceegui_glGetVertexAttribPointerv
#define glGetVertexAttribiv ceegui_glGetVertexAttribiv
#define glIsEnabled ceegui_glIsEnabled
#define glIsProgram ceegui_glIsProgram
#define glLinkProgram ceegui_glLinkProgram
#define glPixelStorei ceegui_glPixelStorei
#define glPolygonMode ceegui_glPolygonMode
#define glReadPixels ceegui_glReadPixels
#define glSamplerParameteri ceegui_glSamplerParameteri
#define glScissor ceegui_glScissor
#define glShaderSource ceegui_glShaderSource
#define glTexImage2D ceegui_glTexImage2D
#define glTexParameteri ceegui_glTexParameteri
#define glTexSubImage2D ceegui_glTexSubImage2D
#define glUniform1i ceegui_glUniform1i
#define glUniform2i ceegui_glUniform2i
#define glUniform3i ceegui_glUniform3i
#define glUniform4i ceegui_glUniform4i
#define glUniform1f ceegui_glUniform1f
#define glUniform2f ceegui_glUniform2f
#define glUniform3f ceegui_glUniform3f
#define glUniform4f ceegui_glUniform4f
#define glUniformMatrix4fv ceegui_glUniformMatrix4fv
#define glUseProgram ceegui_glUseProgram
#define glVertexAttribPointer ceegui_glVertexAttribPointer
#define glViewport ceegui_glViewport

#ifdef __cplusplus
}
#endif

namespace cee::gui {
	typedef void(*GLProc)(void);
	using GLGetProcAddressFn = std::function<GLProc(const char *name)>;

	int LoadProcs(GLGetProcAddressFn proc);
	void ClearProcs();
}

#endif

