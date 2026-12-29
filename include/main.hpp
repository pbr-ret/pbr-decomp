#pragma once

#include "gs/GSfile.hpp"

#include <revolution/types.h>

/* 0x8063E8FC */ extern u8 lbl_8063E8FC;

// The error passed to fn_80007090, until fn_80007164 clears it.
/* 0x8063E904 */ extern GSdvdError lbl_8063E904;

// Blocks for the message files of the console language.
/* 0x8063E908 */ extern void *lbl_8063E908;
/* 0x8063E90C */ extern u32 *lbl_8063E90C;

// TODO Name: set and clear GSvideo::_83 and lbl_8063E8FD.
void fn_8000705C();
void fn_80007070();
BOOL fn_80007084();
BOOL fn_8000708C();
void fn_80007090(GSdvdError error);
void fn_80007164();
void fn_80007338();
f32 fn_8000739C();
