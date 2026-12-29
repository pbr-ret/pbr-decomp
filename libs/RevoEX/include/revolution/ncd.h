// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/include/revolution/ncd.h
#ifndef REVOLUTION_NCD_H
#define REVOLUTION_NCD_H

#include <revolution/ncd/NCDTypes.h>

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

NCDErr NCDGetCurrentIfConfig(NCDIfConfig* ifConfig);
NCDErr NCDGetCurrentIpConfig(NCDIpConfig* ipConfig);

NCDErr NCDGetLinkStatus();

NCDErr NCDLockWirelessDriver();
NCDErr NCDUnlockWirelessDriver(s32 id);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // REVOLUTION_NCD_H
