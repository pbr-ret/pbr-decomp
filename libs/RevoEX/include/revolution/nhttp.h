// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/include/revolution/nhttp.h
#ifndef REVOLUTION_NHTTP_H
#define REVOLUTION_NHTTP_H

#include <revolution/nhttp/nhttp_err.h>
#include <revolution/types.h>

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef struct NHTTPRequest NHTTPRequest;
typedef struct NHTTPResponse NHTTPResponse;

typedef int NHTTPConnection;

typedef void* (*NHTTPAlloc)(u32 size, int align);
typedef void (*NHTTPFree)(void* buf);

typedef void (*NHTTPRequestCallback)(int error, NHTTPResponse* response, void* userParam);
typedef void (*NHTTPCleanupCallback)();

void NHTTPCleanupAsync(NHTTPCleanupCallback callback);
int NHTTPGetError();

NHTTPConnection NHTTPSendRequestAsync(NHTTPRequest* request);
int NHTTPCancelRequestAsync(NHTTPConnection connection);

void NHTTPDestroyResponse(NHTTPResponse* response);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // REVOLUTION_NHTTP_H
