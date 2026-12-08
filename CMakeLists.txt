# ceeGUI
# Copyright (C) 2025 2026 Chloe Eather
# 
# This program is free software: you can redistribute it and/or modify it under
# the terms of the GNU General Public License as published by the Free Software
# Foundation, either version 3 of the License, or (at your option) any later
# version.
# 
# This program is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
# more details.
# 
# You should have received a copy of the GNU General Public License along with
# this program. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 4.0)

project(ceeGUI LANGUAGES CXX VERSION 1.0.0)

include(GNUInstallDirs)

find_package(PkgConfig REQUIRED)
find_package(Freetype REQUIRED)

set(CEE_CORE_SOURCE_DIR "" CACHE PATH "Path to a ceeCore source tree")
set(CEE_GLM_SOURCE_DIR "" CACHE PATH "Path to a glm source tree")

if (NOT TARGET cee::ceeCore)
	if (CEE_CORE_SOURCE_DIR)
		if (NOT IS_DIRECTORY "${CEE_CORE_SOURCE_DIR}")
			message(FATAL_ERROR "CEE_CORE_SOURCE_DIR is not a directory:\n"
				"  ${CEE_CORE_SOURCE_DIR}")
		endif ()
		if (NOT EXISTS "${CEE_CORE_SOURCE_DIR}/CMakeLists.txt")
			message(FATAL_ERROR "The provided ceeCore directory does not look like a source tree:\n"
				"  ${CEE_CORE_SOURCE_DIR}")
		endif ()

		message(STATUS "Building ceeCore from: ${CEE_CORE_SOURCE_DIR}")
		add_subdirectory("${CEE_CORE_SOURCE_DIR}"
			"${CMAKE_BINARY_DIR}/_deps/ceeCore"
			EXCLUDE_FROM_ALL)
	else ()
		find_package(ceeCore CONFIG QUIET)
		if (ceeCore_FOUND)
			message(STATUS "Found ceeCore")
		else ()
			message(FATAL_ERROR "ceeCore was not found.\n\n"
				"Install ceeCore or provide source with -DCEE_CORE_SOURCE_DIR=/path/to/ceeCore")
		endif ()
	endif()
endif (NOT TARGET cee::ceeCore)

if (NOT TARGET glm::glm)
	if (CEE_GLM_SOURCE_DIR)
		if (NOT IS_DIRECTORY "${CEE_GLM_SOURCE_DIR}")
			message(FATAL_ERROR "CEE_GLM_SOURCE_DIR is not a directory:\n"
				"  ${CEE_GLM_SOURCE_DIR}")
		endif ()
		if (NOT EXISTS "${CEE_GLM_SOURCE_DIR}/CMakeLists.txt")
			message(FATAL_ERROR "The provided glm directory does not look like a source tree:\n"
				"  ${CEE_GLM_SOURCE_DIR}")
		endif ()

		message(STATUS "Building glm from: ${CEE_GLM_SOURCE_DIR}")
		add_subdirectory("${CEE_GLM_SOURCE_DIR}"
			"${CMAKE_BINARY_DIR}/_deps/glm"
			EXCLUDE_FROM_ALL)
	else ()
		find_package(GLM CONFIG QUIET)
		if (GLM_FOUND)
			message(STATUS "Found glm")
		else ()
			message(FATAL_ERROR "glm was not found.\n\n"
				"Install glm or provide source with -DCEE_GLM_SOURCE_DIR=/path/to/glm")
		endif ()
	endif ()
endif (NOT TARGET glm::glm)

option(CEE_GUI_BUILD_OPENGL "Build with OpenGL" ON)
option(CEE_BUILD_TESTS "Build tests" OFF)
option(CEE_USE_ASAN "Build with address sanitizer" OFF)
option(CEE_GUI_INSTALL "Install ceeGUI" OFF)

if (CEE_GUI_INSTALL)
	set(CEE_CORE_INSTALL ON)
endif ()

enable_testing()

list(APPEND CEE_GUI_PRIVATE_INCLUDEDIRS /usr/include ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
list(APPEND CEE_GUI_LIBRARYDIRS /usr/lib)
list(APPEND CEE_GUI_LIBRARIES glm::glm cee::ceeCore Freetype::Freetype)
list(APPEND CEEE_GUI_DEFINES)

list(APPEND CEE_GUI_SOURCES
	${CMAKE_CURRENT_SOURCE_DIR}/box.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/button.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/context/context.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/context/shader.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/context/texture.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/fontCache.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/fonts.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/gui.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/image.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/object.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/plot.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/text.cpp
)

if (CEE_GUI_BUILD_OPENGL)
	list(APPEND CEE_GUI_SOURCES
		${CMAKE_CURRENT_SOURCE_DIR}/context/glCtx.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/context/glLoader.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/context/glShader.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/context/glTexture.cpp
	)
	list(APPEND CEE_GUI_DEFINES CEE_GUI_BUILD_OPENGL=1)
endif ()

add_library(ceeGUI ${CEE_GUI_SOURCES})
add_library(cee::ceeGUI ALIAS ceeGUI)

set_target_properties(ceeGUI PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON)
target_compile_definitions(ceeGUI PUBLIC ${CEE_GUI_DEFINES})

target_include_directories(ceeGUI PRIVATE ${CEE_GUI_PRIVATE_INCLUDEDIRS})
target_include_directories(ceeGUI PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
	$<INSTALL_INTERFACE:include>)
target_link_directories(ceeGUI PRIVATE ${CEE_GUI_LIBRARYDIRS})
target_link_libraries(ceeGUI PUBLIC ${CEE_GUI_LIBRARIES})

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
		target_compile_options(ceeGUI PRIVATE -Wall -Wextra -Wno-unused-parameter)
	if (CEE_USE_ADDRESS_SANITIZER)
		target_compile_options(ceeGUI PRIVATE -fsanitize=address,leak)
		target_link_options(ceeGUI INTERFACE -fsanitize=address,leak)
	endif ()
else ()
	if (CEE_USE_ADDRESS_SANITIZER)
		message(WARNING "Building ceeGUI with address sanitizer in non-debug build")
		target_compile_options(ceeGUI PRIVATE -fsanitize=address,leak)
		target_link_options(ceeGUI INTERFACE -fsanitize=address,leak)
	endif ()
endif ()

configure_file(config.h.in "${CMAKE_CURRENT_BINARY_DIR}/config.h" @ONLY)

target_sources(ceeGUI INTERFACE FILE_SET HEADERS
	BASE_DIRS
		${CMAKE_CURRENT_SOURCE_DIR}/include
		${CMAKE_CURRENT_BINARY_DIR}/include
	FILES
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/font/except.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/font/fonts.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/font/types.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/box.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/events.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/gridLayout.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/gui.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/image.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/layout.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/object.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/plot.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/text.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/util.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/gui/widget.h
		${CMAKE_CURRENT_BINARY_DIR}/include/cee/gui/config.h)

if (CEE_GUI_INSTALL)
	include(CPack)

	install(TARGETS ceeGUI
		EXPORT ceeGUI
		FILE_SET HEADERS
		LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
		ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
		RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
	install(EXPORT ceeGUI
		NAMESPACE cee::
		DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/cee"
		FILE ceeGUIConfig.cmake)
	include(CMakePackageConfigHelpers)
	write_basic_package_version_file(
		"${CMAKE_CURRENT_BINARY_DIR}/ceeGUIConfigVersion.cmake"
		COMPATIBILITY AnyNewerVersion)
	install(
		FILES "${CMAKE_CURRENT_BINARY_DIR}/ceeGUIConfigVersion.cmake"
		DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/cee")
endif (CEE_GUI_INSTALL)

