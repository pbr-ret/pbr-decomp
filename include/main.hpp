#pragma once

#include <revolution/types.h>

// Blocks for the message files of the console language.
/* 0x8063E904 */ extern void *lbl_8063E904;
/* 0x8063E908 */ extern void *lbl_8063E908;
/* 0x8063E90C */ extern u32 *lbl_8063E90C;

// TODO Name; these set and clear GSvideo::_83
void fn_8000705C();
void fn_80007070();
BOOL fn_80007084();
BOOL fn_8000708C();
f32 fn_8000739C();
