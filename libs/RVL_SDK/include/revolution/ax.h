#ifndef REVOLUTION_AX_H
#define REVOLUTION_AX_H

#include <revolution/ax/AXAlloc.h>

#include <revolution/ax/AXAux.h>
#include <revolution/ax/AXOut.h>

#include <revolution/ax/AXCL.h>

#include <revolution/ax/AXPB.h>
#include <revolution/ax/AXVPB.h>

#ifdef __cplusplus
extern "C" {
#endif

void AXInit(void);
BOOL AXIsInit(void);

#ifdef __cplusplus
}
#endif

#endif  // REVOLUTION_AX_H
