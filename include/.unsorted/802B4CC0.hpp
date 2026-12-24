#pragma once

#include <private/bte/bta_hh_api.h>

extern "C" {

// The stack headers that declare these functions (bta_dm_co.h, bta_hh_co.h, l2c_api.h) include others without a
// directory, which only works with their own directory in the include path.
BOOLEAN bta_dm_co_get_compress_memory(UINT8 id, UINT8 **ppMemory, UINT32 *memorySize);
void bta_hh_co_data(UINT8 handle, UINT8 *pReport, UINT16 len, tBTA_HH_PROTO_MODE mode, UINT8 subClass, UINT8 appId);
void bta_hh_co_open(UINT8 handle, UINT8 subClass, UINT16 attrMask, UINT8 appId);
void bta_hh_co_close(UINT8 handle, UINT8 appId);
UINT8 L2CA_SetTraceLevel(UINT8 level);

void bta_sys_set_trace_level(UINT8 level);
}
