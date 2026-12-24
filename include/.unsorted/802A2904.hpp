#pragma once

#include <private/os.h>

// The library is C code.
extern "C" {
void IpcReplyHandler(__OSInterrupt interrupt, OSContext *context);
}
