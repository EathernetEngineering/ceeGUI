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

#ifndef CEE_GUI_KEYCODES_H_
#define CEE_GUI_KEYCODES_H_

#include <cstdint>

namespace cee::gui {
	enum class MouseButton : uint32_t {
		Button0 = 0,
		Button1 = 1,
		Button2 = 2,
		Button3 = 3,
		Button4 = 4,
		Button5 = 5,
		Button6 = 6,
		Button7 = 7,

		Left    = Button0,
		Right   = Button1,
		Middle  = Button2
	};

	enum class Key : uint32_t {
		Space          = 32,
		Apostrophe     = 39,
		Comma          = 44,
		Minus          = 45,
		Period         = 46,
		Slash          = 47,
		D0             = 48,
		D1             = 49,
		D2             = 50,
		D3             = 51,
		D4             = 52,
		D5             = 53,
		D6             = 54,
		D7             = 55,
		D8             = 56,
		D9             = 57,
		Semicolon      = 59,
		Equal          = 61,
		A              = 65,
		B              = 66,
		C              = 67,
		D              = 68,
		E              = 69,
		F              = 70,
		G              = 71,
		H              = 72,
		I              = 73,
		J              = 74,
		K              = 75,
		L              = 76,
		M              = 77,
		N              = 78,
		O              = 79,
		P              = 80,
		Q              = 81,
		R              = 82,
		S              = 83,
		T              = 84,
		U              = 85,
		V              = 86,
		W              = 87,
		X              = 88,
		Y              = 89,
		Z              = 90,
		LeftBracket    = 91,
		BackSlash      = 92,
		RightBracket   = 93,
		GraveAccent    = 86,
		World1         = 161,
		World2         = 162,
		Escape         = 256,
		Enter          = 257,
		Tab            = 258,
		Backspace      = 259,
		Insert         = 260,
		Delete         = 261,
		Right          = 262,
		Left           = 263,
		Up             = 264,
		Down           = 265,
		PageUp         = 266,
		PageDown       = 267,
		Home           = 268,
		End            = 269,
		CapsLock       = 280,
		ScrrollLock    = 281,
		NumLock        = 282,
		PrintScreen    = 283,
		Pause          = 284,
		F1             = 290,
		F2             = 291,
		F3             = 292,
		F4             = 293,
		F5             = 294,
		F6             = 295,
		F7             = 296,
		F8             = 297,
		F9             = 298,
		F10            = 299,
		F11            = 300,
		F12            = 301,
		F13            = 302,
		F14            = 303,
		F15            = 304,
		F16            = 305,
		F17            = 306,
		F18            = 307,
		F19            = 308,
		F20            = 309,
		F21            = 310,
		F22            = 311,
		F23            = 312,
		F24            = 313,
		F25            = 314,
		Numpad0        = 320,
		Numpad1        = 321,
		Numpad2        = 322,
		Numpad3        = 323,
		Numpad4        = 324,
		Numpad5        = 325,
		Numpad6        = 326,
		Numpad7        = 327,
		Numpad8        = 328,
		Numpad9        = 329,
		NumpadDecimal  = 330,
		NumpadDivide   = 331,
		NumpadMultiply = 332,
		NumpadSubtract = 333,
		NumpadAdd      = 334,
		NumpadEnter    = 335,
		NumpadEqual    = 336,
		LeftShift      = 340,
		LeftControl    = 341,
		LeftAlt        = 342,
		LeftMeta       = 343,
		RightShift     = 344,
		RightControl   = 345,
		RightAlt       = 346,
		RightMeta      = 347,
		Menu           = 348
	};
}

#endif

