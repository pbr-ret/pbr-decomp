#include ".unsorted/802B2D18.hpp"

#include ".unsorted/802AD0D4.hpp"

#include <cstring>
#include <private/wpad.h>
#include <revolution/os.h>

enum {
    // The game data follows the two copies of the game information.
    GAME_DATA_ADDRESS = 0x9A,
    // A report writes 16 bytes at most.
    WRITE_SIZE_MAX = 16,
    // Eight writes for the game information and one for the start of the data.
    GAME_DATA_WRITE_COMMANDS = 9,
    // The checksum covers the fields before it.
    CHECKSUM_LENGTH   = 0x2F,
    CHECKSUM_BASE     = 0x55,
    GAME_TITLE_LENGTH = 16,
};

extern "C" {

/* 0x8053A480 */ WPADMemBlock _wmb[WPAD_MAX_CONTROLLERS];

static inline void endAccess(s32 chan, s32 result) {
    WPADCallback callback;

    _wmb[chan].unk_0x00 = FALSE;
    callback = _wmb[chan].unk_0x10;
    _wmb[chan].unk_0x10 = NULL;

    if (callback != NULL) {
        callback(chan, result);
    }
}

void ResultCallback(s32 chan, s32 result) {
    endAccess(chan, result);
}

static inline void writeGameData(s32 chan, u16 length) {
    BOOL enabled = OSDisableInterrupts();

    fn_802B363C(chan, _wmb[chan].unk_0x04, length, _wmb[chan].unk_0x0C, fn_802B2D4C);
    OSRestoreInterrupts(enabled);
}

// TODO Callback of the writes of the game data: writes the next part.
void fn_802B2D4C(s32 chan, s32 result) {
    u16 length;

    if (_wmb[chan].unk_0x08 == 0) {
        endAccess(chan, result);
        return;
    }

    length = (_wmb[chan].unk_0x08 > WRITE_SIZE_MAX) ? WRITE_SIZE_MAX : _wmb[chan].unk_0x08;

    if (result == WPAD_ERR_NONE) {
        _wmb[chan].unk_0x08 -= length;
        _wmb[chan].unk_0x0C += WRITE_SIZE_MAX;
        _wmb[chan].unk_0x04 += WRITE_SIZE_MAX;

        writeGameData(chan, length);
    } else if (result == WPAD_ERR_BUSY) {
        writeGameData(chan, length);
    } else {
        endAccess(chan, result);
    }
}

// TODO Callback of the last write of the game information: writes the first part of the game data.
void fn_802B2EBC(s32 chan, s32 result) {
    WPADCB *wpdcb = _wpdcb[chan];
    u16 length;

    if (wpdcb->unk_0x38[1] == 0) {
        wpdcb->unk_0x38[1] = (result == WPAD_ERR_NONE) ? 0 : WPAD_ERR_TRANSFER;
    }

    if (result == WPAD_ERR_NONE) {
        if (wpdcb->unk_0x38[0] == 0 || wpdcb->unk_0x38[1] == 0) {
            length = (_wmb[chan].unk_0x08 > WRITE_SIZE_MAX) ? WRITE_SIZE_MAX : _wmb[chan].unk_0x08;
            _wmb[chan].unk_0x08 -= length;

            writeGameData(chan, length);
            return;
        }

        result = WPAD_ERR_TRANSFER;
    }

    if (_wmb[chan].unk_0x10 != NULL) {
        _wmb[chan].unk_0x00 = FALSE;
        _wmb[chan].unk_0x10(chan, result);
        _wmb[chan].unk_0x10 = NULL;
    }
}

// TODO Callback of the writes of the first copy of the game information.
void fn_802B2FFC(s32 chan, s32 result) {
    WPADCB *wpdcb = _wpdcb[chan];

    if (wpdcb->unk_0x38[0] == 0) {
        wpdcb->unk_0x38[0] = (result == WPAD_ERR_NONE) ? 0 : WPAD_ERR_TRANSFER;
    }
}

// TODO Callback of the first three writes of the second copy of the game information.
void fn_802B3034(s32 chan, s32 result) {
    WPADCB *wpdcb = _wpdcb[chan];

    if (wpdcb->unk_0x38[1] == 0) {
        wpdcb->unk_0x38[1] = (result == WPAD_ERR_NONE) ? 0 : WPAD_ERR_TRANSFER;
    }
}

// TODO Writes the game information, then the game data.
s32 fn_802B306C(s32 chan, void *data, u16 length, u16 offset, WPADCallback callback) {
    BOOL enabled;
    WPADCB *wpdcb = _wpdcb[chan];
    BOOL handshakeFinished;
    s32 status;
    u8 i;

    enabled = OSDisableInterrupts();
    status = wpdcb->status;
    handshakeFinished = wpdcb->handshakeFinished;

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshakeFinished) {
            status = WPAD_ERR_BUSY;
        } else if (!_wmb[chan].unk_0x00) {
            if (!fn_802AD0D4(&wpdcb->stdCmdQueue, GAME_DATA_WRITE_COMMANDS)) {
                status = WPAD_ERR_BUSY;
            } else {
                _wmb[chan].unk_0x00 = TRUE;
                _wmb[chan].unk_0x10 = callback;
                _wmb[chan].unk_0x08 = length;
                _wmb[chan].unk_0x0C = offset + GAME_DATA_ADDRESS;
                _wmb[chan].unk_0x04 = (u8 *)data;

                memcpy(wpdcb->gameInfo.gameID, _gamecode, sizeof(wpdcb->gameInfo.gameID));
                memcpy(wpdcb->gameInfo.gameName, _gameTitle, sizeof(wpdcb->gameInfo.gameName));
                wpdcb->gameInfo.timestamp = OSGetTime();
                wpdcb->gameInfo.gameType = _gametype;
                wpdcb->gameInfo.checksum = 0;
                for (i = 0; i < CHECKSUM_LENGTH; i++) {
                    wpdcb->gameInfo.checksum += ((u8 *)&wpdcb->gameInfo)[i];
                }
                wpdcb->gameInfo.checksum += CHECKSUM_BASE;
                wpdcb->unk_0x38[0] = 0;
                wpdcb->unk_0x38[1] = 0;

                fn_802B363C(chan, (u8 *)&wpdcb->gameInfo, WRITE_SIZE_MAX, WM_ADDR_MEM_GAME_INFO_0, fn_802B2FFC);
                fn_802B363C(chan,
                            (u8 *)&wpdcb->gameInfo + WRITE_SIZE_MAX,
                            WRITE_SIZE_MAX,
                            WM_ADDR_MEM_GAME_INFO_0 + WRITE_SIZE_MAX,
                            fn_802B2FFC);
                fn_802B363C(chan,
                            (u8 *)&wpdcb->gameInfo + WRITE_SIZE_MAX * 2,
                            WRITE_SIZE_MAX,
                            WM_ADDR_MEM_GAME_INFO_0 + WRITE_SIZE_MAX * 2,
                            fn_802B2FFC);
                fn_802B363C(chan,
                            (u8 *)&wpdcb->gameInfo + WRITE_SIZE_MAX * 3,
                            sizeof(WPADGameInfo) - WRITE_SIZE_MAX * 3,
                            WM_ADDR_MEM_GAME_INFO_0 + WRITE_SIZE_MAX * 3,
                            fn_802B2FFC);
                fn_802B363C(chan, (u8 *)&wpdcb->gameInfo, WRITE_SIZE_MAX, WM_ADDR_MEM_GAME_INFO_1, fn_802B3034);
                fn_802B363C(chan,
                            (u8 *)&wpdcb->gameInfo + WRITE_SIZE_MAX,
                            WRITE_SIZE_MAX,
                            WM_ADDR_MEM_GAME_INFO_1 + WRITE_SIZE_MAX,
                            fn_802B3034);
                fn_802B363C(chan,
                            (u8 *)&wpdcb->gameInfo + WRITE_SIZE_MAX * 2,
                            WRITE_SIZE_MAX,
                            WM_ADDR_MEM_GAME_INFO_1 + WRITE_SIZE_MAX * 2,
                            fn_802B3034);
                fn_802B363C(chan,
                            (u8 *)&wpdcb->gameInfo + WRITE_SIZE_MAX * 3,
                            sizeof(WPADGameInfo) - WRITE_SIZE_MAX * 3,
                            WM_ADDR_MEM_GAME_INFO_1 + WRITE_SIZE_MAX * 3,
                            fn_802B2EBC);

                OSRestoreInterrupts(enabled);
                return WPAD_ERR_NONE;
            }
        } else {
            status = WPAD_ERR_BUSY;
        }
    }

    OSRestoreInterrupts(enabled);
    if (callback != NULL) {
        callback(chan, status);
    }
    return status;
}

// TODO Reads the game data, if this game wrote it.
s32 fn_802B341C(s32 chan, void *data, u16 length, u16 offset, WPADCallback callback) {
    WPADCB *wpdcb = _wpdcb[chan];
    BOOL enabled;
    BOOL handshakeFinished;
    s32 status;

    enabled = OSDisableInterrupts();
    status = wpdcb->status;
    handshakeFinished = wpdcb->handshakeFinished;

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshakeFinished) {
            status = WPAD_ERR_BUSY;
        } else if (!_wmb[chan].unk_0x00) {
            status = (wpdcb->unk_0x38[0] == 0 || wpdcb->unk_0x38[1] == 0) ? 0 : WPAD_ERR_BROKEN;
            if (status == WPAD_ERR_NONE) {
                if (memcmp(_gamecode, wpdcb->gameInfo.gameID, sizeof(wpdcb->gameInfo.gameID)) == 0) {
                    _wmb[chan].unk_0x00 = TRUE;
                    _wmb[chan].unk_0x10 = callback;
                    OSRestoreInterrupts(enabled);
                    return WPADReadMemoryAsync(chan, data, length, offset + GAME_DATA_ADDRESS, ResultCallback);
                }
                status = WPAD_ERR_NOPERM;
            }
        } else {
            status = WPAD_ERR_BUSY;
        }
    }

    OSRestoreInterrupts(enabled);
    if (callback != NULL) {
        callback(chan, status);
    }
    return status;
}

s32 WPADReadMemoryAsync(s32 chan, void *data, u16 length, u32 address, WPADCallback callback) {
    WPADCB *wpdcb = _wpdcb[chan];
    BOOL enabled;
    BOOL handshakeFinished;
    s32 status;

    enabled = OSDisableInterrupts();
    status = wpdcb->status;
    handshakeFinished = wpdcb->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshakeFinished) {
            status = WPAD_ERR_BUSY;
        } else {
            status = WPADiSendReadData(&wpdcb->stdCmdQueue, data, length, address, callback) ? 0 : WPAD_ERR_BUSY;
        }
    }

    if (status != WPAD_ERR_NONE && callback != NULL) {
        callback(chan, status);
    }
    return status;
}

// TODO Same as WPADReadMemoryAsync, for a write.
s32 fn_802B363C(s32 chan, void *data, u16 length, u32 address, WPADCallback callback) {
    WPADCB *wpdcb = _wpdcb[chan];
    BOOL enabled;
    BOOL handshakeFinished;
    s32 status;

    enabled = OSDisableInterrupts();
    status = wpdcb->status;
    handshakeFinished = wpdcb->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshakeFinished) {
            status = WPAD_ERR_BUSY;
        } else {
            status = WPADiSendWriteData(&wpdcb->stdCmdQueue, data, length, address, callback) ? 0 : WPAD_ERR_BUSY;
        }
    }

    if (status != WPAD_ERR_NONE && callback != NULL) {
        callback(chan, status);
    }
    return status;
}

// TODO Returns the title in the game information of the remote.
s32 fn_802B3708(s32 chan, u16 **title) {
    WPADCB *wpdcb = _wpdcb[chan];
    BOOL enabled;
    s32 status;

    enabled = OSDisableInterrupts();
    status = (wpdcb->unk_0x38[0] == 0 || wpdcb->unk_0x38[1] == 0) ? 0 : WPAD_ERR_INVALID;
    if (status == WPAD_ERR_NONE) {
        *title = wpdcb->gameInfo.gameName;
    } else {
        *title = NULL;
    }
    OSRestoreInterrupts(enabled);

    return status;
}

// TODO Sets the title that fn_802B306C writes.
void fn_802B37A8(const u16 *title) {
    int i;

    for (i = 0; i < GAME_TITLE_LENGTH; i++) {
        _gameTitle[i] = title[i];
        if (title[i] == 0) {
            break;
        }
    }
    _gameTitle[GAME_TITLE_LENGTH] = 0;
}

} // extern "C"
