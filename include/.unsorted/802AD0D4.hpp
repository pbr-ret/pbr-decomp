#pragma once

#include <private/wpad.h>
#include <revolution/types.h>
#include <revolution/wpad.h>

// The library is C code.
extern "C" {
BOOL fn_802AD0D4(const WPADCommandQueue *queue, s8 num);
void fn_802AD15C(WPADCommandQueue *queue);
void abortInitExtension(s32 chan, s32 result);
void getDevConfig(s32 chan, s32 result, WPADStatus *p_status, u8 *data);
void getExtConfig(s32 chan, s32 result);
void getExtType(s32 chan, s32 result);
void getGameInfo(s32 chan, s32 result, u8 index);
void __a1_20_status_report(u8 chan, u8 *data);
void __a1_21_user_data(u8 chan, u8 *data);
void __a1_22_ack(u8 chan, u8 *data);
void __parse_dpd_data(WPADStatus **p_status, u8 fmt, u8 *p_data, u8 len);
void __a1_30_data_type(u8 chan, u8 *data);
void __a1_31_data_type(u8 chan, u8 *data);
void __a1_32_data_type(u8 chan, u8 *data);
void __a1_33_data_type(u8 chan, u8 *data);
void __a1_34_data_type(u8 chan, u8 *data);
void __a1_35_data_type(u8 chan, u8 *data);
void __a1_36_data_type(u8 chan, u8 *data);
void __a1_37_data_type(u8 chan, u8 *data);
void __a1_3d_data_type(u8 chan, u8 *data);
void __a1_3e_data_type(u8 chan, u8 *data);
void __a1_3f_data_type(u8 chan, u8 *data);
void __a1_unused_report(u8 chan, u8 *data);
}
