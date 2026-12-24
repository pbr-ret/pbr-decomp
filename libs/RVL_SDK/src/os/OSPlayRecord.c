// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/os/OSPlayRecord.c
#include <private/os.h>
#include <revolution/os.h>

#include <revolution/nand.h>

#include <string.h>

static OSPlayRecord PlayRecord ALIGN32 = {0};
static NANDFileInfo FileInfo;
static NANDCommandBlock Block ALIGN32;
static OSAlarm PlayRecordAlarm;

static BOOL PlayRecordGet = FALSE;
static s32 PlayRecordState = OS_RECORD_STATE_STOPPED;
static BOOL PlayRecordError = FALSE;

static vBOOL PlayRecordTerminate = FALSE;
static vBOOL PlayRecordTerminated = FALSE;

static BOOL PlayRecordRetry = FALSE;

static OSTime PlayRecordLastCloseTime;
static s32 PlayRecordLastError = NAND_RESULT_OK;

#define PLAY_RECORD_TICK(x) ((OSTime)(x) * (OSTime)OSSecondsToTicks(1))

static u32 RecordCheckSum(OSPlayRecord* record) {
    u32* ptr = (u32*)record->titleName;
    u32 sum = 0;

    u32 i;
    for (i = 0; i < OS_RECORD_CHECKSUM_SIZE / sizeof(u32); i++) {
        sum = sum + *ptr;
        ptr++;
    }

    return sum;
}

static void PlayRecordCallback(s32 result, NANDCommandBlock* block);

void PlayRecordAlarmCallback(OSAlarm* alarm, OSContext* context) {
    PlayRecordCallback(NAND_RESULT_OK, NULL);
}

static void PlayRecordCallback(s32 result, NANDCommandBlock* block) {
    s32 ret = NAND_RESULT_OK;
    PlayRecordLastError = result;

    if (PlayRecordTerminate) {
        PlayRecordTerminated = TRUE;
        return;
    }

    if (!PlayRecordRetry) {
        // Check results
        switch (PlayRecordState) {
            case OS_RECORD_STATE_STARTED: {
                PlayRecordState = OS_RECORD_STATE_OPEN;
                break;
            }
            case OS_RECORD_STATE_OPEN: {
                if (result == NAND_RESULT_MAXFD) {
                    PlayRecordRetry = TRUE;
                    OSCreateAlarm(&PlayRecordAlarm);
                    OSSetAlarm(&PlayRecordAlarm, PLAY_RECORD_TICK(1), PlayRecordAlarmCallback);
                    return;
                } else if (result == NAND_RESULT_OK) {
                    if (!PlayRecordGet) {
                        PlayRecordState = OS_RECORD_STATE_READ;
                    } else {
                        PlayRecordState = OS_RECORD_STATE_SET_ALARM;
                    }
                    break;
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = OS_RECORD_STATE_CLOSED;
                    return;
                }
            }
            case OS_RECORD_STATE_READ: {
                if (result == sizeof(OSPlayRecord)) {
                    PlayRecordGet = TRUE;
                    PlayRecordLastCloseTime = PlayRecord.playTime;
                    PlayRecordState = OS_RECORD_STATE_SEEK;
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = OS_RECORD_STATE_CLOSE;
                }
                break;
            }
            case OS_RECORD_STATE_SEEK: {
                if (result == NAND_RESULT_OK) {
                    PlayRecordState = OS_RECORD_STATE_SET_ALARM;
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = OS_RECORD_STATE_CLOSE;
                }
                break;
            }
            case OS_RECORD_STATE_SET_ALARM: {
                PlayRecordState = OS_RECORD_STATE_WRITE;
                break;
            }
            case OS_RECORD_STATE_WRITE: {
                if (result == sizeof(OSPlayRecord)) {
                    if (OSGetTime() - PlayRecordLastCloseTime > PLAY_RECORD_TICK(300)) {
                        PlayRecordState = OS_RECORD_STATE_CLOSE;
                    } else {
                        PlayRecordState = OS_RECORD_STATE_SEEK;
                    }
                } else {
                    PlayRecordError = TRUE;
                    PlayRecordState = OS_RECORD_STATE_CLOSE;
                }
                break;
            }
            case OS_RECORD_STATE_CLOSE: {
                if (PlayRecordError) {
                    PlayRecordState = OS_RECORD_STATE_CLOSED;
                    return;
                } else {
                    if (result == NAND_RESULT_OK) {
                        PlayRecordLastCloseTime = PlayRecord.playTime;
                        PlayRecordState = OS_RECORD_STATE_OPEN;
                        break;
                    } else {
                        PlayRecordState = OS_RECORD_STATE_CLOSED;
                        PlayRecordError = TRUE;
                        return;
                    }
                }
            }
            default: {
                PlayRecordState = OS_RECORD_STATE_CLOSED;
                PlayRecordError = TRUE;
                return;
            }
        }
    }

    PlayRecordRetry = FALSE;

    switch (PlayRecordState) {
        case OS_RECORD_STATE_OPEN: {
            ret = NANDOpenAsync(OS_RECORD_NAND_PATH, &FileInfo, NAND_ACCESS_RW, PlayRecordCallback, &Block);
            break;
        }
        case OS_RECORD_STATE_READ: {
            ret = NANDReadAsync(&FileInfo, &PlayRecord, sizeof(OSPlayRecord), PlayRecordCallback, &Block);
            break;
        }
        case OS_RECORD_STATE_SEEK: {
            ret = NANDSeekAsync(&FileInfo, 0, 0, PlayRecordCallback, &Block);
            break;
        }
        case OS_RECORD_STATE_SET_ALARM: {
            OSCreateAlarm(&PlayRecordAlarm);
            OSSetAlarm(&PlayRecordAlarm, PLAY_RECORD_TICK(60), PlayRecordAlarmCallback);
            break;
        }
        case OS_RECORD_STATE_WRITE: {
            PlayRecord.playTime = OSGetTime();
            PlayRecord.checkSum = RecordCheckSum(&PlayRecord);
            ret = NANDWriteAsync(&FileInfo, &PlayRecord, sizeof(OSPlayRecord), PlayRecordCallback, &Block);
            break;
        }
        case OS_RECORD_STATE_CLOSE: {
            ret = NANDCloseAsync(&FileInfo, PlayRecordCallback, &Block);
            break;
        }
    }

    if (ret != NAND_RESULT_OK) {
        if (ret == NAND_RESULT_BUSY) {
            OSCreateAlarm(&PlayRecordAlarm);
            OSSetAlarm(&PlayRecordAlarm, PLAY_RECORD_TICK(1), PlayRecordAlarmCallback);
            PlayRecordRetry = TRUE;
        } else {
            PlayRecordError = TRUE;
            switch (PlayRecordState) {
                case OS_RECORD_STATE_READ:
                case OS_RECORD_STATE_SEEK:
                case OS_RECORD_STATE_WRITE: {
                    PlayRecordState = OS_RECORD_STATE_CLOSE;
                    ret = NANDCloseAsync(&FileInfo, PlayRecordCallback, &Block);

                    if (ret == NAND_RESULT_BUSY) {
                        PlayRecordRetry = TRUE;
                        OSCreateAlarm(&PlayRecordAlarm);
                        OSSetAlarm(&PlayRecordAlarm, PLAY_RECORD_TICK(1), PlayRecordAlarmCallback);
                    }
                    break;
                }
                default: {
                    PlayRecordState = OS_RECORD_STATE_CLOSED;
                }
            }
        }
    }

    PlayRecordLastError = ret;
}

void __OSStartPlayRecord() {
    if (NANDInit() == NAND_RESULT_OK) {
        PlayRecordGet = FALSE;
        PlayRecordState = OS_RECORD_STATE_STARTED;
        PlayRecordError = FALSE;
        PlayRecordRetry = FALSE;
        PlayRecordTerminate = FALSE;
        PlayRecordTerminated = FALSE;
        PlayRecordLastError = NAND_RESULT_OK;
        PlayRecordCallback(NAND_RESULT_OK, NULL);
    }
}

void __OSStopPlayRecord() {
    OSTime start;
    BOOL enabled = OSDisableInterrupts();

    PlayRecordTerminate = TRUE;

    if (PlayRecordState == OS_RECORD_STATE_CLOSED || PlayRecordState == OS_RECORD_STATE_STARTED || PlayRecordState == OS_RECORD_STATE_STOPPED ||
        PlayRecordState == OS_RECORD_STATE_TIMEOUT) {
        OSRestoreInterrupts(enabled);
    } else if (PlayRecordState == OS_RECORD_STATE_SET_ALARM) {
        OSCancelAlarm(&PlayRecordAlarm);
        OSRestoreInterrupts(enabled);
        PlayRecord.playTime = OSGetTime();
        PlayRecord.checkSum = RecordCheckSum(&PlayRecord);
        NANDWrite(&FileInfo, &PlayRecord, sizeof(PlayRecord));
        NANDClose(&FileInfo);
    } else {
        if (PlayRecordRetry) {
            OSCancelAlarm(&PlayRecordAlarm);
            OSRestoreInterrupts(enabled);
        } else {
            OSRestoreInterrupts(enabled);
            start = OSGetTime();
            while (TRUE) {
                if (PlayRecordTerminated) {
                    break;
                }
                if ((OSGetTime() - start) > OSMillisecondsToTicks(500)) {
                    PlayRecordState = OS_RECORD_STATE_TIMEOUT;
                    return;
                }
            }
        }
        switch (PlayRecordState) {
            case OS_RECORD_STATE_READ:
            case OS_RECORD_STATE_SEEK:
            case OS_RECORD_STATE_WRITE: {
                NANDClose(&FileInfo);
                break;
            }
            case OS_RECORD_STATE_OPEN: {
                if (PlayRecordLastError == NAND_RESULT_OK && !PlayRecordRetry) {
                    NANDClose(&FileInfo);
                }
                break;
            }
            case OS_RECORD_STATE_CLOSE: {
                if (PlayRecordRetry) {
                    NANDClose(&FileInfo);
                }
                break;
            }
        }
    }

    PlayRecordState = OS_RECORD_STATE_STOPPED;
}
