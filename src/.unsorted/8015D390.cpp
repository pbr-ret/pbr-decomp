#include ".unsorted/8015D390.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8007CFB0.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80254460.hpp"
#include ".unsorted/8025716C.hpp"
#include ".unsorted/802B2D18.hpp"
#include ".unsorted/802EA66C.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"

#include <revolution.h>
#include <revolution/nand.h>
#include <revolution/sc.h>
#include <revolution/wpad.h>
#include <string.h>

#include "common.hpp"

extern f32 lbl_8063D988;

// Free space that the save data needs.
#define SAVE_BLOCK_COUNT 0xE4
#define SAVE_INODE_COUNT 3

#define NANDSetIconSpeed(banner, index, speed)                                                                         \
    ((banner)->iconSpeed = ((banner)->iconSpeed & ~(3 << (2 * (index)))) | ((speed) << (2 * (index))))

// States of fn_8015D580. A *_WAIT state ends in fn_8016091C.
enum {
    LOAD_READ_DIR,
    LOAD_READ_DIR_WAIT,
    LOAD_CHECK_SPACE,
    LOAD_CHECK_SPACE_WAIT,
    LOAD_NO_FILE_DELAY,
    LOAD_NO_FILE,
    LOAD_CHANGE_DIR,
    LOAD_CHANGE_DIR_WAIT,
    LOAD_OPEN,
    LOAD_OPEN_WAIT,
    LOAD_SEEK_HEADER_0,
    LOAD_SEEK_HEADER_0_WAIT,
    LOAD_READ_HEADER_0,
    LOAD_READ_HEADER_0_WAIT,
    LOAD_SEEK_HEADER_1,
    LOAD_SEEK_HEADER_1_WAIT,
    LOAD_READ_HEADER_1,
    LOAD_READ_HEADER_1_WAIT,
    LOAD_SEEK_DATA,
    LOAD_SEEK_DATA_WAIT,
    LOAD_READ_DATA,
    LOAD_READ_DATA_WAIT,
    LOAD_CHECK_DATA,
    LOAD_CLOSE,
    LOAD_CLOSE_WAIT,
    LOAD_DELAY,
    LOAD_DONE,
    LOAD_NAND_CORRUPT,
    LOAD_ERROR,
    LOAD_NO_SPACE,
    LOAD_NO_SPACE_2,
    LOAD_NO_SAVE_WARNING,
    LOAD_NO_SAVE,
    LOAD_NO_INODE,
    LOAD_NO_INODE_2,
    LOAD_NO_INODE_WARNING,
    LOAD_NO_INODE_NO_SAVE,
    LOAD_DATA_CORRUPT,
    LOAD_ERASE = 0x27,
    LOAD_NO_SAVE_DELAY,
    LOAD_NO_SAVE_DONE = 0x2E,
    LOAD_ERASE_DELAY,
    LOAD_ERASE_DONE = 0x35,
};

// States of fn_8015E784. A *_WAIT state ends in fn_80160CC0. The first ones create the files, those from
// SAVE_UPDATE_INIT_BANNER write one of the two copies of the data.
enum {
    SAVE_CREATE_INIT_BANNER,
    SAVE_CREATE_CHANGE_HOME_DIR,
    SAVE_CREATE_CHANGE_HOME_DIR_WAIT,
    SAVE_CREATE_CREATE_BANNER,
    SAVE_CREATE_CREATE_BANNER_WAIT,
    SAVE_CREATE_OPEN_BANNER,
    SAVE_CREATE_OPEN_BANNER_WAIT,
    SAVE_CREATE_WRITE_BANNER,
    SAVE_CREATE_WRITE_BANNER_WAIT,
    SAVE_CREATE_CLOSE_BANNER,
    SAVE_CREATE_CLOSE_BANNER_WAIT,
    SAVE_CREATE_FREE_BANNER,
    SAVE_CREATE_CREATE_DIR,
    SAVE_CREATE_CREATE_DIR_WAIT,
    SAVE_CREATE_CHANGE_DIR,
    SAVE_CREATE_CHANGE_DIR_WAIT,
    SAVE_CREATE_CREATE_DATA,
    SAVE_CREATE_CREATE_DATA_WAIT,
    SAVE_CREATE_OPEN_DATA,
    SAVE_CREATE_OPEN_DATA_WAIT,
    SAVE_CREATE_COPY_DATA,
    SAVE_CREATE_WRITE_DATA,
    SAVE_CREATE_WRITE_DATA_WAIT,
    SAVE_CREATE_FREE_DATA,
    SAVE_CREATE_CLOSE_DATA,
    SAVE_CREATE_CLOSE_DATA_WAIT,
    SAVE_CREATE_RESTORE_DIR,
    SAVE_CREATE_RESTORE_DIR_WAIT,
    SAVE_CREATE_SOUND,
    SAVE_UPDATE_INIT_BANNER,
    SAVE_UPDATE_CHANGE_HOME_DIR,
    SAVE_UPDATE_CHANGE_HOME_DIR_WAIT,
    SAVE_UPDATE_CREATE_BANNER,
    SAVE_UPDATE_CREATE_BANNER_WAIT,
    SAVE_UPDATE_OPEN_BANNER,
    SAVE_UPDATE_OPEN_BANNER_WAIT,
    SAVE_UPDATE_WRITE_BANNER,
    SAVE_UPDATE_WRITE_BANNER_WAIT,
    SAVE_UPDATE_CLOSE_BANNER,
    SAVE_UPDATE_CLOSE_BANNER_WAIT,
    SAVE_UPDATE_FREE_BANNER,
    SAVE_UPDATE_CHANGE_DIR,
    SAVE_UPDATE_CHANGE_DIR_WAIT,
    SAVE_UPDATE_OPEN_DATA,
    SAVE_UPDATE_OPEN_DATA_WAIT,
    SAVE_UPDATE_SEEK_DATA,
    SAVE_UPDATE_SEEK_DATA_WAIT,
    SAVE_UPDATE_COPY_DATA,
    SAVE_UPDATE_ENCODE_DATA,
    SAVE_UPDATE_WRITE_DATA,
    SAVE_UPDATE_WRITE_DATA_WAIT,
    SAVE_UPDATE_FREE_DATA,
    SAVE_UPDATE_CLOSE_DATA,
    SAVE_UPDATE_CLOSE_DATA_WAIT,
    SAVE_UPDATE_RESTORE_DIR,
    SAVE_UPDATE_RESTORE_DIR_WAIT,
    SAVE_UPDATE_SOUND,
    SAVE_DELAY,
    SAVE_DONE,
    SAVE_ERROR,
    SAVE_ERROR_DELAY,
    SAVE_ERROR_DONE = 0x41,
};

// States of fn_80161504. The WPAD functions end in fn_801610A4 and fn_801610F4.
enum {
    REMOTE_IDLE,
    REMOTE_WRITE_INIT,
    REMOTE_WRITE,
    REMOTE_WRITE_WAIT,
    REMOTE_WRITE_DONE,
    REMOTE_READ_DELAY,
    REMOTE_READ,
    REMOTE_READ_WAIT,
    REMOTE_READ_CHECK,
    REMOTE_READ_DONE,
    REMOTE_NO_TEAM,
    REMOTE_NO_CONTROLLER,
    REMOTE_BUSY,
    REMOTE_ERROR,
    REMOTE_NO_DATA,
    REMOTE_DATA_CORRUPT,
    REMOTE_SAME_SAVE,
    REMOTE_FAILED,
};

// size: 0x2C
struct Unk80488300 {
    /* 0x00 */ Unk8015F670 *_00; // the save data
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ Unk8015F924 *_08; // allocated by fn_8015D3D0, not read
    /* 0x0C */ Unk8015F924 *_0c; // both copies of the data of the Wii Remote
    /* 0x10 */ NANDBanner *_10;
    /* 0x14 */ s32 _14; // arg0 of fn_8015E634, which chooses the messages
    /* 0x18 */ u32 _18; // message shown
    /* 0x1C */ u8 _1c;  // frames before the next state
    /* 0x1D */ u8 _1d;  // copy of the data that is read: 0 or 1, then 2 for the other one
    /* 0x1E */ u8 _1e;  // Wii Remote read or written
    /* 0x1F */ u8 _1f;  // tries left when the Wii Remote is busy
    /* 0x20 */ u8 _20;  // copy of the data of the Wii Remote that is read
    /* 0x21 */ u8 _21;  // frames before the Wii Remote is read
    /* 0x24 */ Unk80058EA0 *_24;
    /* 0x28 */ u32 _28_31 : 1; // whether the messages are shown
    /* 0x28 */ u32 _28_30 : 1; // whether a load or a save runs
    /* 0x28 */ u32 _unk28_29_0 : 30;
};

/* 0x803FC460 */ static const wchar_t lbl_803FC460[28] = L"Pok\x00E9mon Battle Revolution";

/* 0x8041EC10 */ static wchar_t lbl_8041EC10[] = L"PbrPassData";
/* 0x8041EC28 */ static char lbl_8041EC28[] = "/GeniusPbr";
/* 0x8041EC34 */ static char lbl_8041EC34[] = "PbrSaveData";

/* 0x80488300 */ static Unk80488300 lbl_80488300;
/* 0x80488340 */ static char lbl_80488340[NAND_MAX_PATH] ALIGN32; // directory when the game starts
/* 0x80488380 */ static char lbl_80488380[NAND_MAX_PATH] ALIGN32; // directory of the save data
/* 0x804883C0 */ static NANDFileInfo lbl_804883C0 ALIGN32;        // save data
/* 0x80488450 */ static NANDCommandBlock lbl_80488450;
/* 0x80488508 */ static NANDFileInfo lbl_80488508;        // banner
/* 0x80488598 */ static char lbl_80488598[NAND_MAX_PATH]; // home directory
/* 0x804885E0 */ static u8 lbl_804885E0[0x1000] ALIGN32;

/* 0x8063D5A8 */ static u8 lbl_8063D5A8[4] = {'E', 'U', 'R', 'O'};
/* 0x8063D5AC */ static u16 lbl_8063D5AC[3] = {3, 4, 5};

/* 0x8063F000 */ static Unk8015F670 *lbl_8063F000;     // copy of the save data that is read or written
/* 0x8063F004 */ static Unk8015F670_000 *lbl_8063F004; // starts of the two copies
/* 0x8063F008 */ static Unk8015F670_000 *lbl_8063F008;
/* 0x8063F00C */ static s32 lbl_8063F00C;  // state of fn_8015D580
/* 0x8063F010 */ static s32 lbl_8063F010;  // state of fn_8015E784
/* 0x8063F014 */ static s32 lbl_8063F014;  // state of fn_80161504
/* 0x8063F018 */ static bool lbl_8063F018; // whether the save data exists
/* 0x8063F019 */ static bool lbl_8063F019; // whether the save data can be created
/* 0x8063F01A */ static bool lbl_8063F01A; // whether the sound mode of the console is surround
/* 0x8063F01C */ static u32 lbl_8063F01C;  // number of files in the directory of the save data
/* 0x8063F020 */ static u32 lbl_8063F020;  // answer of the check of the free space
/* 0x8063F028 */ static u16 lbl_8063F028[4];
/* 0x8063F030 */ static u16 *lbl_8063F030; // title that fn_802B3708 gives. No code reads it

/* 0x80641608 */ static const wchar_t lbl_80641608[] = L" ";

static void fn_8016091C(s32 result, NANDCommandBlock *block);
static void fn_80160CC0(s32 result, NANDCommandBlock *block);
static void fn_801610A4(s32 channel, s32 result);
static void fn_801610F4(s32 channel, s32 result);

// Advances the random seed and returns its high half.
inline u16 randomNumber() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

inline void freeHeaders() {
    GSmem::freeToHeap(gUnkHeap2, lbl_8063F004);
    GSmem::freeToHeap(gUnkHeap2, lbl_8063F008);
    lbl_8063F004 = NULL;
    lbl_8063F008 = NULL;
}

inline void freeData() {
    GSmem::freeToHeap(gUnkHeap2, lbl_8063F000);
    lbl_8063F000 = NULL;
}

inline void freeRemoteData() {
    GSmem::freeToHeap(gUnkHeap2, lbl_80488300._0c);
    lbl_80488300._0c = NULL;
}

inline void showMessage(u32 message) {
    lbl_80488300._18 = message;
    fn_800564B8(1, message);
}

// Shows the message of a save, over the menus or not.
inline void showSaveMessage() {
    if (lbl_80488300._14 != 7 && lbl_80488300._14 != 2) {
        fn_800564B8(1, lbl_80488300._18);
    } else {
        fn_800564B8(3, lbl_80488300._18);
    }
}

inline u32 isButtonPressed() {
    return fn_80059A6C(0x4000000, 0, 0, 1);
}

inline void initHeader() {
    lbl_80488300._00->_000000._48 = 3;
    lbl_80488300._00->_000000._54 = 0x11;
    lbl_80488300._00->_000000._60 = 0;
    lbl_80488300._00->_000000._58 = 0;
    lbl_80488300._00->_000000._5c = 1;
}

// TODO Probably belongs to 80158E50: when it is inline in the class, the compiler emits it after the static initializer
// of that unit, which is this address. That unit would then end at 0x8015D3D0.
Unk8048773C::~Unk8048773C() {}

// TODO Allocates the save data; called once by main.
void fn_8015D3D0() {
    if (NANDInit() == NAND_RESULT_OK) {
        // The block moves the save data to a random address.
        void *block = GSmem::allocFromHeapAligned(gUnkHeap2, OSRoundUp32B((randomNumber() & 63) * 16), 0x40);
        lbl_80488300._00 =
            static_cast<Unk8015F670 *>(GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F670), 0x40));
        memset(lbl_80488300._00, 0, sizeof(Unk8015F670));
        lbl_80488300._08 =
            static_cast<Unk8015F924 *>(GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F924), 0x40));
        memset(lbl_80488300._08, 0, sizeof(Unk8015F924));
        GSmem::freeToHeap(gUnkHeap2, block);
        lbl_80488300._10 = NULL;
        memset(lbl_80488340, 0, sizeof(lbl_80488340));
        memset(lbl_80488380, 0, sizeof(lbl_80488380));
    }
    lbl_80488300._14 = 0;
    fn_8015F72C(0);
    lbl_80488300._28_30 = FALSE;
}

// TODO Whether a load or a save runs.
BOOL fn_8015D4EC() {
    return lbl_80488300._28_30;
}

// TODO Starts a load; fn_8015D580 runs it.
void fn_8015D500(BOOL showMessages) {
    lbl_80488300._28_31 = showMessages;
    lbl_80488300._1c = (u8)(0.5f + 30.0f * lbl_8063D988);
    lbl_8063F00C = LOAD_READ_DIR;
    fn_80161164();
    lbl_80488300._1f = 0;
    lbl_80488300._28_30 = TRUE;
}

// TODO Runs the load started by fn_8015D500. Does not match yet: GSvideo::_unkCondition1 is not const.
BOOL fn_8015D580() {
    switch (lbl_8063F00C) {
        case LOAD_READ_DIR:
        case LOAD_READ_DIR_WAIT:
        case LOAD_CHECK_SPACE:
        case LOAD_CHECK_SPACE_WAIT: break;
        case LOAD_NO_FILE_DELAY:
        case LOAD_NO_FILE:
            if (lbl_80488300._28_31) {
                fn_800564B8(1, lbl_80488300._18);
            }
            break;
        case LOAD_CHANGE_DIR:
        case LOAD_CHANGE_DIR_WAIT:
        case LOAD_OPEN:
        case LOAD_OPEN_WAIT:
        case LOAD_SEEK_HEADER_0:
        case LOAD_SEEK_HEADER_0_WAIT:
        case LOAD_READ_HEADER_0:
        case LOAD_READ_HEADER_0_WAIT:
        case LOAD_SEEK_HEADER_1:
        case LOAD_SEEK_HEADER_1_WAIT:
        case LOAD_READ_HEADER_1:
        case LOAD_READ_HEADER_1_WAIT:
        case LOAD_SEEK_DATA:
        case LOAD_SEEK_DATA_WAIT:
        case LOAD_READ_DATA:
        case LOAD_READ_DATA_WAIT:
        case LOAD_CHECK_DATA:
        case LOAD_CLOSE:
        case LOAD_CLOSE_WAIT:
            lbl_80488300._18 = 0x512D;
            if (lbl_80488300._28_31) {
                fn_800564B8(1, 0x512D);
            }
            break;
        case LOAD_DELAY:
        case LOAD_DONE:
            if (lbl_80488300._28_31) {
                fn_800564B8(1, lbl_80488300._18);
            }
            break;
    }
    switch (lbl_8063F00C) {
        case LOAD_READ_DIR:
            lbl_8063F018 = false;
            lbl_8063F019 = false;
            lbl_80488300._1d = 3;
            if (lbl_80488340[0] == '\0') {
                s32 result = NANDGetCurrentDir(lbl_80488340);
                if (result != NAND_RESULT_OK) {
                    lbl_8063F00C = LOAD_ERROR;
                    if (result == NAND_RESULT_CORRUPT) {
                        lbl_8063F00C = LOAD_NAND_CORRUPT;
                    }
                    break;
                }
                u32 length = 0;
                for (; length < NAND_MAX_PATH; length++) {
                    lbl_80488380[length] = lbl_80488340[length];
                    if (lbl_80488380[length] == '\0') {
                        break;
                    }
                }
                char *end = lbl_80488380 + length;
                for (u32 i = 0; i < sizeof(lbl_8041EC28); i++) {
                    end[i] = lbl_8041EC28[i];
                }
            }
            lbl_8063F00C = LOAD_READ_DIR_WAIT;
            switch (NANDReadDirAsync(lbl_80488380, NULL, &lbl_8063F01C, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_READ_DIR; break;
                default:               lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_CHECK_SPACE:
            lbl_8063F00C = LOAD_CHECK_SPACE_WAIT;
            switch (fn_802EA66C(SAVE_BLOCK_COUNT, SAVE_INODE_COUNT, &lbl_8063F020, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_CHECK_SPACE; break;
                default:               lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_NO_FILE_DELAY:
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                lbl_80488300._18 = 0x2F11;
                if (--lbl_80488300._1c == 0) {
                    lbl_8063F00C = LOAD_NO_FILE;
                }
            }
            break;
        case LOAD_NO_FILE:
            fn_80161164();
            lbl_8063F019 = true;
            lbl_80488300._28_30 = FALSE;
            fn_80057688();
            return TRUE;
        case LOAD_CHANGE_DIR:
            lbl_8063F00C = LOAD_CHANGE_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488380, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:      break;
                case NAND_RESULT_BUSY:    lbl_8063F00C = LOAD_CHANGE_DIR; break;
                case NAND_RESULT_CORRUPT: lbl_8063F00C = LOAD_NAND_CORRUPT; break;
                default:                  lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_OPEN:
            lbl_8063F00C = LOAD_OPEN_WAIT;
            switch (NANDOpenAsync(lbl_8041EC34, &lbl_804883C0, NAND_ACCESS_READ, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_OPEN; break;
                default:               lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_SEEK_HEADER_0:
            if (lbl_8063F004 == NULL) {
                lbl_8063F004 = static_cast<Unk8015F670_000 *>(
                    GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F670_000), 0x40));
            }
            if (lbl_8063F008 == NULL) {
                lbl_8063F008 = static_cast<Unk8015F670_000 *>(
                    GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F670_000), 0x40));
            }
            memset(lbl_8063F004, 0, sizeof(Unk8015F670_000));
            memset(lbl_8063F008, 0, sizeof(Unk8015F670_000));
            lbl_8063F00C = LOAD_SEEK_HEADER_0_WAIT;
            switch (NANDSeekAsync(&lbl_804883C0, 0, NAND_SEEK_SET, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_SEEK_HEADER_0; break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeHeaders();
                    break;
            }
            break;
        case LOAD_READ_HEADER_0:
            lbl_8063F00C = LOAD_READ_HEADER_0_WAIT;
            switch (NANDReadAsync(&lbl_804883C0, lbl_8063F004, sizeof(Unk8015F670_000), fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_READ_HEADER_0; break;
                case NAND_RESULT_CORRUPT:
                    lbl_8063F00C = LOAD_NAND_CORRUPT;
                    freeHeaders();
                    break;
                case NAND_RESULT_ECC_CRIT:
                case NAND_RESULT_AUTHENTICATION:
                    lbl_8063F00C = LOAD_DATA_CORRUPT;
                    freeHeaders();
                    break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeHeaders();
                    break;
            }
            break;
        case LOAD_SEEK_HEADER_1:
            lbl_8063F00C = LOAD_SEEK_HEADER_1_WAIT;
            switch (NANDSeekAsync(&lbl_804883C0, sizeof(Unk8015F670), NAND_SEEK_SET, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_SEEK_HEADER_1; break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeHeaders();
                    break;
            }
            break;
        case LOAD_READ_HEADER_1:
            lbl_8063F00C = LOAD_READ_HEADER_1_WAIT;
            switch (NANDReadAsync(&lbl_804883C0, lbl_8063F008, sizeof(Unk8015F670_000), fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_READ_HEADER_1; break;
                case NAND_RESULT_CORRUPT:
                    lbl_8063F00C = LOAD_NAND_CORRUPT;
                    freeHeaders();
                    break;
                case NAND_RESULT_ECC_CRIT:
                case NAND_RESULT_AUTHENTICATION:
                    lbl_8063F00C = LOAD_DATA_CORRUPT;
                    freeHeaders();
                    break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeHeaders();
                    break;
            }
            break;
        case LOAD_SEEK_DATA: {
            BOOL valid0 = fn_8015FC3C(lbl_8063F004);
            BOOL valid1 = fn_8015FC3C(lbl_8063F008);
            if (!valid0 && !valid1) {
                lbl_8063F00C = LOAD_DATA_CORRUPT;
                freeHeaders();
                break;
            }
            if (!valid0) {
                lbl_8063F004->_4c = 0;
            }
            if (!valid1) {
                lbl_8063F008->_4c = 0;
            }
            s32 offset;
            if (lbl_8063F004->_4c >= lbl_8063F008->_4c) {
                offset = 0;
                lbl_80488300._1d = 0;
            } else {
                offset = sizeof(Unk8015F670);
                lbl_80488300._1d = 1;
            }
            lbl_8063F00C = LOAD_SEEK_DATA_WAIT;
            switch (NANDSeekAsync(&lbl_804883C0, offset, NAND_SEEK_SET, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_SEEK_DATA; break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeHeaders();
                    break;
            }
            break;
        }
        case LOAD_READ_DATA:
            if (lbl_8063F004 != NULL) {
                GSmem::freeToHeap(gUnkHeap2, lbl_8063F004);
                lbl_8063F004 = NULL;
            }
            if (lbl_8063F008 != NULL) {
                GSmem::freeToHeap(gUnkHeap2, lbl_8063F008);
                lbl_8063F008 = NULL;
            }
            if (lbl_8063F000 == NULL) {
                lbl_8063F000 =
                    static_cast<Unk8015F670 *>(GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F670), 0x40));
            }
            memset(lbl_8063F000, 0, sizeof(Unk8015F670));
            lbl_8063F00C = LOAD_READ_DATA_WAIT;
            switch (NANDReadAsync(&lbl_804883C0, lbl_8063F000, sizeof(Unk8015F670), fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_READ_DATA; break;
                case NAND_RESULT_CORRUPT:
                    lbl_8063F00C = LOAD_NAND_CORRUPT;
                    freeHeaders();
                    break;
                case NAND_RESULT_ECC_CRIT:
                case NAND_RESULT_AUTHENTICATION:
                    lbl_8063F00C = LOAD_DATA_CORRUPT;
                    freeData();
                    break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeData();
                    break;
            }
            break;
        case LOAD_CHECK_DATA:
            if (!fn_8015FA60(lbl_8063F000)) {
                if (lbl_80488300._1d != 2) {
                    s32 offset;
                    if (lbl_80488300._1d == 1) {
                        offset = 0;
                    } else {
                        offset = sizeof(Unk8015F670);
                    }
                    lbl_8063F00C = LOAD_SEEK_DATA_WAIT;
                    switch (NANDSeekAsync(&lbl_804883C0, offset, NAND_SEEK_SET, fn_8016091C, &lbl_80488450)) {
                        case NAND_RESULT_OK:   lbl_80488300._1d = 2; break;
                        case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_CHECK_DATA; break;
                        default:
                            lbl_8063F00C = LOAD_ERROR;
                            freeData();
                            break;
                    }
                } else {
                    lbl_8063F00C = LOAD_DATA_CORRUPT;
                    freeData();
                }
                break;
            }
            *lbl_80488300._00 = *lbl_8063F000;
            freeData();
            lbl_8063F00C = LOAD_CLOSE;
            break;
        case LOAD_CLOSE:
            lbl_8063F00C = LOAD_CLOSE_WAIT;
            switch (NANDCloseAsync(&lbl_804883C0, fn_8016091C, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F00C = LOAD_CLOSE; break;
                case NAND_RESULT_CORRUPT:
                    lbl_8063F00C = LOAD_NAND_CORRUPT;
                    freeData();
                    break;
                default:
                    lbl_8063F00C = LOAD_ERROR;
                    freeData();
                    break;
            }
            break;
        case LOAD_DELAY:
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                lbl_80488300._18 = 0x2F0A;
                if (--lbl_80488300._1c == 0) {
                    lbl_8063F00C = LOAD_DONE;
                }
            }
            break;
        case LOAD_DONE:
            lbl_8063F018 = true;
            lbl_80488300._28_30 = FALSE;
            fn_8016289C(0);
            fn_8016289C(1);
            fn_8016289C(2);
            fn_8016289C(3);
            fn_80057688();
            fn_80161308();
            fn_8007D27C();
            return TRUE;
        case LOAD_NAND_CORRUPT:
            showMessage(0x2F1D);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_ERROR;
            }
            break;
        case LOAD_ERROR:
            showMessage(0x2F0B);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_SAVE_WARNING;
            }
            break;
        case LOAD_NO_SPACE:
            showMessage(0x2F1F);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_SPACE_2;
            }
            break;
        case LOAD_NO_SPACE_2:
            showMessage(0x5262);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_SAVE_WARNING;
            }
            break;
        case LOAD_NO_SAVE_WARNING:
            showMessage(0x3113);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_SAVE;
            }
            break;
        case LOAD_NO_SAVE:
            showMessage(-1);
            lbl_80488300._1c = 1;
            lbl_8063F00C = LOAD_NO_SAVE_DELAY;
            break;
        case LOAD_NO_INODE:
            showMessage(0x3112);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_INODE_2;
            }
            break;
        case LOAD_NO_INODE_2:
            showMessage(0x5261);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_INODE_WARNING;
            }
            break;
        case LOAD_NO_INODE_WARNING:
            showMessage(0x3113);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_NO_INODE_NO_SAVE;
            }
            break;
        case LOAD_NO_INODE_NO_SAVE:
            showMessage(-1);
            lbl_80488300._1c = 1;
            lbl_8063F00C = LOAD_NO_SAVE_DELAY;
            break;
        case LOAD_DATA_CORRUPT:
            showMessage(0x2F1E);
            if (isButtonPressed()) {
                lbl_8063F00C = LOAD_ERASE;
            }
            break;
        case LOAD_ERASE:
            showMessage(0x5269);
            lbl_80488300._1c = (u8)(0.5f + 30.0f * lbl_8063D988) * 2;
            lbl_8063F00C = LOAD_ERASE_DELAY;
            // fall through
        case LOAD_NO_SAVE_DELAY:
            fn_800564B8(1, lbl_80488300._18);
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                if (--lbl_80488300._1c == 0) {
                    lbl_8063F00C = LOAD_NO_SAVE_DONE;
                }
                lbl_80488300._28_30 = FALSE;
            }
            break;
        case LOAD_NO_SAVE_DONE:
            lbl_8063F018 = false;
            lbl_8063F019 = false;
            lbl_80488300._28_30 = FALSE;
            return TRUE;
        case LOAD_ERASE_DELAY:
            fn_800564B8(1, lbl_80488300._18);
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                if (--lbl_80488300._1c == 0) {
                    lbl_8063F00C = LOAD_ERASE_DONE;
                }
            }
            break;
        case LOAD_ERASE_DONE:
            fn_80161164();
            fn_80057688();
            lbl_8063F018 = true;
            lbl_8063F019 = true;
            lbl_80488300._28_30 = FALSE;
            return TRUE;
    }
    switch (lbl_8063F00C) {
        case LOAD_NAND_CORRUPT:
        case LOAD_ERROR:
        case LOAD_NO_SPACE:
        case LOAD_NO_SPACE_2:
        case LOAD_NO_SAVE_WARNING:
        case LOAD_NO_SAVE:
        case LOAD_NO_INODE:
        case LOAD_NO_INODE_2:
        case LOAD_NO_INODE_WARNING:
        case LOAD_NO_INODE_NO_SAVE:
        case LOAD_DATA_CORRUPT:
        case 0x26:
        case LOAD_ERASE:            lbl_80488300._28_30 = FALSE; break;
    }
    return FALSE;
}

// TODO Whether the save data exists or can be created.
BOOL fn_8015E610() {
    if (lbl_8063F018) {
        return TRUE;
    }
    if (lbl_8063F019) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether the save data exists.
BOOL fn_8015E62C() {
    return lbl_8063F018;
}

// TODO Starts a save; fn_8015E784 runs it.
void fn_8015E634(int arg0, BOOL showMessages) {
    lbl_80488300._14 = arg0;
    lbl_80488300._28_31 = showMessages;
    lbl_80488300._28_30 = TRUE;
    lbl_80488300._1c = (u8)(0.5f + 30.0f * lbl_8063D988);
    if (arg0 == 5) {
        SCFlush();
    }
    if (lbl_8063F018) {
        lbl_80488300._00->_000000._4c++;
        lbl_8063F010 = SAVE_UPDATE_INIT_BANNER;
        initHeader();
    } else if (lbl_8063F019) {
        lbl_80488300._00->_000000._4c = 0;
        lbl_8063F010 = SAVE_CREATE_INIT_BANNER;
        initHeader();
        lbl_80488300._14 = 1;
        if (arg0 == 7) {
            lbl_80488300._14 = 2;
        }
    } else {
        lbl_8063F010 = SAVE_ERROR;
    }
}

// TODO Runs the save started by fn_8015E634. Does not match yet: GSvideo::_unkCondition1 is not const.
BOOL fn_8015E784() {
    switch (lbl_8063F010) {
        case SAVE_CREATE_INIT_BANNER:
        case SAVE_CREATE_CHANGE_HOME_DIR:
        case SAVE_CREATE_CHANGE_HOME_DIR_WAIT:
        case SAVE_CREATE_CREATE_BANNER:
        case SAVE_CREATE_CREATE_BANNER_WAIT:
        case SAVE_CREATE_OPEN_BANNER:
        case SAVE_CREATE_OPEN_BANNER_WAIT:
        case SAVE_CREATE_WRITE_BANNER:
        case SAVE_CREATE_WRITE_BANNER_WAIT:
        case SAVE_CREATE_CLOSE_BANNER:
        case SAVE_CREATE_CLOSE_BANNER_WAIT:
        case SAVE_CREATE_FREE_BANNER:
        case SAVE_CREATE_CREATE_DIR:
        case SAVE_CREATE_CREATE_DIR_WAIT:
        case SAVE_CREATE_CHANGE_DIR:
        case SAVE_CREATE_CHANGE_DIR_WAIT:
        case SAVE_CREATE_CREATE_DATA:
        case SAVE_CREATE_CREATE_DATA_WAIT:
        case SAVE_CREATE_OPEN_DATA:
        case SAVE_CREATE_OPEN_DATA_WAIT:
        case SAVE_CREATE_COPY_DATA:
        case SAVE_CREATE_WRITE_DATA:
        case SAVE_CREATE_WRITE_DATA_WAIT:
        case SAVE_CREATE_FREE_DATA:
        case SAVE_CREATE_CLOSE_DATA:
        case SAVE_CREATE_CLOSE_DATA_WAIT:
        case SAVE_CREATE_RESTORE_DIR:
        case SAVE_CREATE_RESTORE_DIR_WAIT:
        case SAVE_CREATE_SOUND:
            lbl_80488300._18 = 0x2F0E;
            if (lbl_80488300._28_31) {
                if (lbl_80488300._14 != 7 && lbl_80488300._14 != 2) {
                    fn_800564B8(1, 0x2F0E);
                } else {
                    fn_800564B8(3, lbl_80488300._18);
                }
            }
            break;
        case SAVE_UPDATE_INIT_BANNER:
        case SAVE_UPDATE_CHANGE_HOME_DIR:
        case SAVE_UPDATE_CHANGE_HOME_DIR_WAIT:
        case SAVE_UPDATE_CREATE_BANNER:
        case SAVE_UPDATE_CREATE_BANNER_WAIT:
        case SAVE_UPDATE_OPEN_BANNER:
        case SAVE_UPDATE_OPEN_BANNER_WAIT:
        case SAVE_UPDATE_WRITE_BANNER:
        case SAVE_UPDATE_WRITE_BANNER_WAIT:
        case SAVE_UPDATE_CLOSE_BANNER:
        case SAVE_UPDATE_CLOSE_BANNER_WAIT:
        case SAVE_UPDATE_FREE_BANNER:
        case SAVE_UPDATE_CHANGE_DIR:
        case SAVE_UPDATE_CHANGE_DIR_WAIT:
        case SAVE_UPDATE_OPEN_DATA:
        case SAVE_UPDATE_OPEN_DATA_WAIT:
        case SAVE_UPDATE_SEEK_DATA:
        case SAVE_UPDATE_SEEK_DATA_WAIT:
        case SAVE_UPDATE_COPY_DATA:
        case SAVE_UPDATE_ENCODE_DATA:
        case SAVE_UPDATE_WRITE_DATA:
        case SAVE_UPDATE_WRITE_DATA_WAIT:
        case SAVE_UPDATE_FREE_DATA:
        case SAVE_UPDATE_CLOSE_DATA:
        case SAVE_UPDATE_CLOSE_DATA_WAIT:
        case SAVE_UPDATE_RESTORE_DIR:
        case SAVE_UPDATE_RESTORE_DIR_WAIT:
        case SAVE_UPDATE_SOUND:
            switch (lbl_80488300._14) {
                case 3:
                default: lbl_80488300._18 = 0x2F18; break;
                case 4:  lbl_80488300._18 = 0x2F18; break;
                case 5:  lbl_80488300._18 = 0x2F12; break;
                case 6:
                case 7:  lbl_80488300._18 = 0x2F15; break;
                case 8:  lbl_80488300._18 = 0x523A; break;
            }
            if (lbl_80488300._28_31) {
                showSaveMessage();
            }
            break;
        case SAVE_DELAY:
        case SAVE_DONE:
            if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
                if (lbl_80488300._28_31) {
                    fn_800564B8(1, lbl_80488300._18);
                }
                break;
            }
            switch (lbl_80488300._14) {
                case 1:
                case 2:  lbl_80488300._18 = 0x2F10; break;
                case 3:
                default: lbl_80488300._18 = 0x2F19; break;
                case 4:  lbl_80488300._18 = 0x2F19; break;
                case 5:  lbl_80488300._18 = 0x2F13; break;
                case 6:
                case 7:  lbl_80488300._18 = 0x2F16; break;
                case 8:  lbl_80488300._18 = 0x523B; break;
            }
            if (lbl_80488300._28_31) {
                showSaveMessage();
            }
            break;
        case SAVE_ERROR: break;
    }
    switch (lbl_8063F010) {
        case SAVE_CREATE_INIT_BANNER:
            fn_80162498();
            lbl_8063F010 = SAVE_CREATE_CHANGE_HOME_DIR;
            break;
        case SAVE_CREATE_CHANGE_HOME_DIR:
            lbl_8063F010 = SAVE_CREATE_CHANGE_HOME_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488598, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_CHANGE_HOME_DIR; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CREATE_BANNER:
            lbl_8063F010 = SAVE_CREATE_CREATE_BANNER_WAIT;
            switch (NANDCreateAsync("banner.bin",
                                    NAND_PERM_RUSR | NAND_PERM_WUSR | NAND_PERM_RGRP,
                                    0,
                                    fn_80160CC0,
                                    &lbl_80488450)) {
                case NAND_RESULT_OK:     break;
                case NAND_RESULT_EXISTS: break;
                case NAND_RESULT_BUSY:   lbl_8063F010 = SAVE_CREATE_CREATE_BANNER; break;
                default:                 lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_OPEN_BANNER:
            lbl_8063F010 = SAVE_CREATE_OPEN_BANNER_WAIT;
            switch (NANDSafeOpenAsync("banner.bin",
                                      &lbl_80488508,
                                      NAND_ACCESS_WRITE,
                                      lbl_804885E0,
                                      sizeof(lbl_804885E0),
                                      fn_80160CC0,
                                      &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_OPEN_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_WRITE_BANNER: {
            u32 size = sizeof(NANDBanner);
            lbl_8063F010 = SAVE_CREATE_WRITE_BANNER_WAIT;
            switch (NANDWriteAsync(&lbl_80488508, lbl_80488300._10, size, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_WRITE_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        }
        case SAVE_CREATE_CLOSE_BANNER:
            lbl_8063F010 = SAVE_CREATE_CLOSE_BANNER_WAIT;
            switch (NANDSafeCloseAsync(&lbl_80488508, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_CLOSE_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_FREE_BANNER:
            fn_80162724();
            lbl_8063F010 = SAVE_CREATE_CREATE_DIR;
            break;
        case SAVE_CREATE_CREATE_DIR:
            lbl_8063F010 = SAVE_CREATE_CREATE_DIR_WAIT;
            switch (NANDCreateDirAsync(lbl_80488380,
                                       NAND_PERM_RUSR | NAND_PERM_WUSR | NAND_PERM_RGRP,
                                       0,
                                       fn_80160CC0,
                                       &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_INIT_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CHANGE_DIR:
            lbl_8063F010 = SAVE_CREATE_CHANGE_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488380, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_CHANGE_DIR; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CREATE_DATA:
            lbl_8063F010 = SAVE_CREATE_CREATE_DATA_WAIT;
            switch (NANDCreateAsync(lbl_8041EC34,
                                    NAND_PERM_RUSR | NAND_PERM_WUSR | NAND_PERM_RGRP,
                                    0,
                                    fn_80160CC0,
                                    &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_CREATE_DATA; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_OPEN_DATA:
            lbl_8063F010 = SAVE_CREATE_OPEN_DATA_WAIT;
            switch (NANDOpenAsync(lbl_8041EC34, &lbl_804883C0, NAND_ACCESS_WRITE, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_OPEN_DATA; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_COPY_DATA:
            // SAVE_CREATE_WRITE_DATA writes twice the size of the save data, and so also what follows this block.
            lbl_8063F000 = static_cast<Unk8015F670 *>(
                GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F670) + sizeof(Unk8015F670_000), 0x40));
            memset(lbl_8063F000, 0, sizeof(Unk8015F670) + sizeof(Unk8015F670_000));
            *lbl_8063F000 = *lbl_80488300._00;
            fn_8015F7DC(lbl_8063F000);
            lbl_8063F010 = SAVE_CREATE_WRITE_DATA;
            break;
        case SAVE_CREATE_WRITE_DATA:
            lbl_8063F010 = SAVE_CREATE_WRITE_DATA_WAIT;
            switch (NANDWriteAsync(&lbl_804883C0, lbl_8063F000, sizeof(Unk8015F670) * 2, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_WRITE_DATA; break;
                default:
                    lbl_8063F010 = SAVE_ERROR;
                    freeData();
                    break;
            }
            break;
        case SAVE_CREATE_FREE_DATA:
            freeData();
            lbl_8063F010 = SAVE_CREATE_CLOSE_DATA;
            break;
        case SAVE_CREATE_CLOSE_DATA:
            lbl_8063F010 = SAVE_CREATE_CLOSE_DATA_WAIT;
            switch (NANDCloseAsync(&lbl_804883C0, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_CLOSE_DATA; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_RESTORE_DIR:
            lbl_8063F010 = SAVE_CREATE_RESTORE_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488340, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_CREATE_RESTORE_DIR; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_SOUND:
            lbl_8063F010 = SAVE_DELAY;
            fn_8000B170(0x25E, 0, 1.0f);
            break;
        case SAVE_UPDATE_INIT_BANNER:
            fn_80162498();
            lbl_8063F010 = SAVE_UPDATE_CHANGE_HOME_DIR;
            break;
        case SAVE_UPDATE_CHANGE_HOME_DIR:
            lbl_8063F010 = SAVE_UPDATE_CHANGE_HOME_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488598, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_CHANGE_HOME_DIR; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_CREATE_BANNER:
            lbl_8063F010 = SAVE_UPDATE_CREATE_BANNER_WAIT;
            switch (NANDCreateAsync("banner.bin",
                                    NAND_PERM_RUSR | NAND_PERM_WUSR | NAND_PERM_RGRP,
                                    0,
                                    fn_80160CC0,
                                    &lbl_80488450)) {
                case NAND_RESULT_OK:     break;
                case NAND_RESULT_EXISTS: break;
                case NAND_RESULT_BUSY:   lbl_8063F010 = SAVE_UPDATE_CREATE_BANNER; break;
                default:                 lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_OPEN_BANNER:
            lbl_8063F010 = SAVE_UPDATE_OPEN_BANNER_WAIT;
            switch (NANDSafeOpenAsync("banner.bin",
                                      &lbl_80488508,
                                      NAND_ACCESS_WRITE,
                                      lbl_804885E0,
                                      sizeof(lbl_804885E0),
                                      fn_80160CC0,
                                      &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_OPEN_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_WRITE_BANNER: {
            u32 size = sizeof(NANDBanner);
            lbl_8063F010 = SAVE_UPDATE_WRITE_BANNER_WAIT;
            switch (NANDWriteAsync(&lbl_80488508, lbl_80488300._10, size, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_WRITE_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        }
        case SAVE_UPDATE_CLOSE_BANNER:
            lbl_8063F010 = SAVE_UPDATE_CLOSE_BANNER_WAIT;
            switch (NANDSafeCloseAsync(&lbl_80488508, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_CLOSE_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_FREE_BANNER:
            fn_80162724();
            lbl_8063F010 = SAVE_UPDATE_CHANGE_DIR;
            break;
        case SAVE_UPDATE_CHANGE_DIR:
            lbl_8063F010 = SAVE_UPDATE_CHANGE_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488380, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_INIT_BANNER; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_OPEN_DATA:
            lbl_8063F010 = SAVE_UPDATE_OPEN_DATA_WAIT;
            switch (NANDOpenAsync(lbl_8041EC34, &lbl_804883C0, NAND_ACCESS_WRITE, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_OPEN_DATA; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_SEEK_DATA:
            lbl_8063F010 = SAVE_UPDATE_SEEK_DATA_WAIT;
            switch (NANDSeekAsync(&lbl_804883C0,
                                  (lbl_80488300._00->_000000._4c % 2) * sizeof(Unk8015F670),
                                  NAND_SEEK_SET,
                                  fn_80160CC0,
                                  &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_SEEK_DATA; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_COPY_DATA:
            lbl_8063F000 =
                static_cast<Unk8015F670 *>(GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(Unk8015F670), 0x40));
            memset(lbl_8063F000, 0, sizeof(Unk8015F670));
            *lbl_8063F000 = *lbl_80488300._00;
            lbl_8063F010 = SAVE_UPDATE_ENCODE_DATA;
            break;
        case SAVE_UPDATE_ENCODE_DATA:
            fn_8015F7DC(lbl_8063F000);
            lbl_8063F010 = SAVE_UPDATE_WRITE_DATA;
            break;
        case SAVE_UPDATE_WRITE_DATA:
            lbl_8063F010 = SAVE_UPDATE_WRITE_DATA_WAIT;
            switch (NANDWriteAsync(&lbl_804883C0, lbl_8063F000, sizeof(Unk8015F670), fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_WRITE_DATA; break;
                default:
                    lbl_8063F010 = SAVE_ERROR;
                    freeData();
                    break;
            }
            break;
        case SAVE_UPDATE_FREE_DATA:
            freeData();
            lbl_8063F010 = SAVE_UPDATE_CLOSE_DATA;
            break;
        case SAVE_UPDATE_CLOSE_DATA:
            lbl_8063F010 = SAVE_UPDATE_CLOSE_DATA_WAIT;
            switch (NANDCloseAsync(&lbl_804883C0, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_CLOSE_DATA; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_RESTORE_DIR:
            lbl_8063F010 = SAVE_UPDATE_RESTORE_DIR_WAIT;
            switch (NANDChangeDirAsync(lbl_80488340, fn_80160CC0, &lbl_80488450)) {
                case NAND_RESULT_OK:   break;
                case NAND_RESULT_BUSY: lbl_8063F010 = SAVE_UPDATE_RESTORE_DIR; break;
                default:               lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_SOUND:
            lbl_8063F010 = SAVE_DELAY;
            fn_8000B170(0x25E, 0, 1.0f);
            break;
        case SAVE_DELAY:
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                if (--lbl_80488300._1c == 0) {
                    lbl_8063F010 = SAVE_DONE;
                }
            }
            break;
        case SAVE_DONE:
            lbl_8063F018 = true;
            lbl_80488300._28_30 = FALSE;
            return TRUE;
        case SAVE_ERROR:
            lbl_8063F010 = SAVE_ERROR_DELAY;
            switch (lbl_80488300._14) {
                case 1:
                case 2:  lbl_80488300._18 = 0x2F0F; break;
                case 3:
                default: lbl_80488300._18 = 0x2F1A; break;
                case 4:  lbl_80488300._18 = 0x2F1A; break;
                case 5:  lbl_80488300._18 = 0x2F14; break;
                case 6:
                case 7:  lbl_80488300._18 = 0x2F17; break;
                case 8:  lbl_80488300._18 = 0x2F1A; break;
            }
            break;
        case SAVE_ERROR_DELAY:
            showSaveMessage();
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                if (--lbl_80488300._1c == 0) {
                    lbl_8063F010 = SAVE_ERROR_DONE;
                }
            }
            break;
        case SAVE_ERROR_DONE: lbl_80488300._28_30 = FALSE; return TRUE;
    }
    return FALSE;
}

// TODO Message of the load or the save.
u32 fn_8015F660() {
    return lbl_80488300._18;
}

// TODO The save data.
Unk8015F670 *fn_8015F670() {
    return lbl_80488300._00;
}

// TODO The end of the save data.
Unk8015F670_1BFF80 *fn_8015F67C() {
    return &lbl_80488300._00->_1bff80;
}

// TODO The settings common to the four objects.
Unk8015F690 *fn_8015F690() {
    return &lbl_80488300._00->_000100._00;
}

// TODO A buffer of 0x100 bytes that fn_801612DC clears.
void *fn_8015F6A0() {
    return lbl_80488300._00->_000180._000;
}

// TODO One of the four objects.
Unk8015F6E0 *fn_8015F6B0(u8 index) {
    if (index >= 4) {
        return NULL;
    }
    return &lbl_80488300._00->_000380[index]._00000;
}

// TODO The current object.
Unk8015F6E0 *fn_8015F6E0() {
    return &lbl_80488300._00->_000380[lbl_80488300._00->_000000._50]._00000;
}

// TODO The buffer of the current object that fn_80164E3C and fn_80164EA8 copy.
void *fn_8015F704() {
    return lbl_80488300._00->_000380[lbl_80488300._00->_000000._50]._00000._66130;
}

// TODO Sets the index of the current object.
void fn_8015F72C(u8 index) {
    if (index >= 4) {
        index = 0;
    }
    lbl_80488300._00->_000000._50 = index;
}

// TODO The index of the current object.
u32 fn_8015F748() {
    return lbl_80488300._00->_000000._50;
}

// TODO Sets the value that fn_800559D4 advances by one frame.
void fn_8015F758(f64 arg0) {
    lbl_80488300._00->_000380[fn_8015F748()]._00000._8 = arg0;
}

// TODO The value that fn_8015F758 sets.
f64 fn_8015F7A0() {
    return lbl_80488300._00->_000380[fn_8015F748()]._00000._8;
}

// TODO Counts the bits of the save data, then hides it with a random key.
void fn_8015F7DC(Unk8015F670 *data) {
    u16 *words = reinterpret_cast<u16 *>(data);
    u32 i;
    for (i = 0; i < 4; i++) {
        words[i] = randomNumber();
        if (words[i] == 0) {
            words[i] = 1;
        }
        lbl_8063F028[i] = words[i];
    }
    for (i = 0; i < 16; i++) {
        data->_000000._08[i] = 0;
    }
    fn_8015FDCC(&data->_000000);
    fn_8016017C(data);
    for (i = 4; i < sizeof(Unk8015F670) / 2; i += 4) {
        for (u32 j = 0; j < 4; j++) {
            words[i + j] += lbl_8063F028[j];
        }
        fn_8015FD30();
    }
}

// TODO The same as fn_8015F7DC for the data of the Wii Remote.
void fn_8015F924(Unk8015F924 *data) {
    u16 *words = reinterpret_cast<u16 *>(data);
    u32 i;
    for (i = 0; i < 4; i++) {
        words[i] = randomNumber();
        if (words[i] == 0) {
            words[i] = 1;
        }
        lbl_8063F028[i] = words[i];
    }
    for (i = 0; i < 16; i++) {
        data->_008[i] = 0;
    }
    fn_8016056C(data);
    for (i = 4; i < sizeof(Unk8015F924) / 2; i += 4) {
        for (u32 j = 0; j < 4; j++) {
            words[i + j] += lbl_8063F028[j];
        }
        fn_8015FD30();
    }
}

// TODO Undoes fn_8015F7DC; returns FALSE when the data is not valid.
BOOL fn_8015FA60(Unk8015F670 *data) {
    u16 *words = reinterpret_cast<u16 *>(data);
    u32 sum = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        lbl_8063F028[i] = words[i];
        sum += words[i];
    }
    if (sum == 0) {
        return FALSE;
    }
    for (i = 4; i < sizeof(Unk8015F670) / 2; i += 4) {
        for (u32 j = 0; j < 4; j++) {
            words[i + j] -= lbl_8063F028[j];
        }
        fn_8015FD30();
    }
    return fn_80160350(data);
}

// TODO Undoes fn_8015F924; returns FALSE when the data is not valid.
BOOL fn_8015FB48(Unk8015F924 *data) {
    u16 *words = reinterpret_cast<u16 *>(data);
    u32 sum = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        lbl_8063F028[i] = words[i];
        sum += words[i];
    }
    if (sum == 0) {
        return FALSE;
    }
    for (i = 4; i < sizeof(Unk8015F924) / 2; i += 4) {
        for (u32 j = 0; j < 4; j++) {
            words[i + j] -= lbl_8063F028[j];
        }
        fn_8015FD30();
    }
    return fn_80160724(data);
}

// TODO Undoes fn_8015F7DC for the first part of the data only.
BOOL fn_8015FC3C(Unk8015F670_000 *data) {
    u16 *words = reinterpret_cast<u16 *>(data);
    u32 sum = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        lbl_8063F028[i] = words[i];
        sum += words[i];
    }
    if (sum == 0) {
        return FALSE;
    }
    for (i = 4; i < sizeof(Unk8015F670_000) / 2; i += 4) {
        for (u32 j = 0; j < 4; j++) {
            words[i + j] -= lbl_8063F028[j];
        }
        fn_8015FD30();
    }
    return fn_8015FF84(data);
}

// TODO Changes the key lbl_8063F028: each half-word gets one digit of each.
void fn_8015FD30() {
    s32 increments[4] = {0x43, 0x29, 0x17, 0x13};
    u16 sums[4];
    for (int i = 0; i < 4; i++) {
        sums[i] = lbl_8063F028[i];
        sums[i] += increments[i];
    }
    lbl_8063F028[0] = (sums[0] & 0xF) | ((sums[1] & 0xF) << 4) | ((sums[2] & 0xF) << 8) | ((sums[3] & 0xF) << 12);
    lbl_8063F028[1] = ((sums[0] & 0xF0) >> 4) | (sums[1] & 0xF0) | ((sums[2] & 0xF0) << 4) | ((sums[3] & 0xF0) << 8);
    lbl_8063F028[2] =
        ((sums[0] & 0xF00) >> 8) | ((sums[1] & 0xF00) >> 4) | (sums[2] & 0xF00) | ((sums[3] & 0xF00) << 4);
    lbl_8063F028[3] =
        ((sums[0] & 0xF000) >> 12) | ((sums[1] & 0xF000) >> 8) | ((sums[2] & 0xF000) >> 4) | (sums[3] & 0xF000);
}

// TODO Counts how many half-words of the first part of the data have each bit set.
void fn_8015FDCC(Unk8015F670_000 *data) {
    const u16 *words = reinterpret_cast<const u16 *>(data);
    u32 counts[16];
    for (u32 i = 0; i < 16; i++) {
        counts[i] = 0;
        data->_08[i] = 0;
    }
    for (u32 i = 0; i < sizeof(Unk8015F670_000) / 2; i++) {
        u32 j, mask;
        mask = 1;
        for (j = 0; j < 16; j++) {
            if (words[i] & mask) {
                counts[j]++;
            }
            mask <<= 1;
        }
    }
    for (u32 i = 0; i < 16; i++) {
        data->_08[i] = counts[i];
    }
}

// TODO Checks the numbers of fn_8015FDCC.
BOOL fn_8015FF84(Unk8015F670_000 *data) {
    const u16 *words = reinterpret_cast<const u16 *>(data);
    u32 counts[16];
    u32 expected[16];
    for (u32 i = 0; i < 16; i++) {
        counts[i] = 0;
        expected[i] = data->_08[i];
        data->_08[i] = 0;
    }
    for (u32 i = 0; i < sizeof(Unk8015F670_000) / 2; i++) {
        u32 j, mask;
        mask = 1;
        for (j = 0; j < 16; j++) {
            if (words[i] & mask) {
                counts[j]++;
            }
            mask <<= 1;
        }
    }
    for (u32 i = 0; i < 16; i++) {
        if (expected[i] != counts[i]) {
            return FALSE;
        }
        data->_08[i] = expected[i];
    }
    return TRUE;
}

// TODO Counts how many half-words of the save data have each bit set.
void fn_8016017C(Unk8015F670 *data) {
    const u16 *words = reinterpret_cast<const u16 *>(data);
    u32 counts[16];
    u32 i;
    for (i = 0; i < 16; i++) {
        counts[i] = 0;
        data->_1bff80._00[i] = 0;
    }
    for (i = 0; i < sizeof(Unk8015F670) / 2; i++) {
        u32 j, mask;
        mask = 1;
        for (j = 0; j < 16; j++) {
            if (words[i] & mask) {
                counts[j]++;
            }
            mask <<= 1;
        }
    }
    for (i = 0; i < 16; i++) {
        data->_1bff80._00[i] = counts[i];
    }
}

// TODO Checks the numbers of fn_8016017C.
BOOL fn_80160350(Unk8015F670 *data) {
    const u16 *words = reinterpret_cast<const u16 *>(data);
    u32 counts[16];
    u32 expected[16];
    for (u32 i = 0; i < 16; i++) {
        counts[i] = 0;
        expected[i] = data->_1bff80._00[i];
        data->_1bff80._00[i] = 0;
    }
    for (u32 i = 0; i < sizeof(Unk8015F670) / 2; i++) {
        u32 j, mask;
        mask = 1;
        for (j = 0; j < 16; j++) {
            if (words[i] & mask) {
                counts[j]++;
            }
            mask <<= 1;
        }
    }
    for (u32 i = 0; i < 16; i++) {
        if (expected[i] != counts[i]) {
            return FALSE;
        }
        data->_1bff80._00[i] = expected[i];
    }
    return TRUE;
}

// TODO Counts how many half-words of the data of the Wii Remote have each bit set.
void fn_8016056C(Unk8015F924 *data) {
    const u16 *words = reinterpret_cast<const u16 *>(data);
    u32 counts[16];
    for (u32 i = 0; i < 16; i++) {
        counts[i] = 0;
        data->_008[i] = 0;
    }
    for (u32 i = 0; i < sizeof(Unk8015F924) / 2; i++) {
        u32 j, mask;
        mask = 1;
        for (j = 0; j < 16; j++) {
            if (words[i] & mask) {
                counts[j]++;
            }
            mask <<= 1;
        }
    }
    for (u32 i = 0; i < 16; i++) {
        data->_008[i] = counts[i];
    }
}

// TODO Checks the numbers of fn_8016056C.
BOOL fn_80160724(Unk8015F924 *data) {
    const u16 *words = reinterpret_cast<const u16 *>(data);
    u32 counts[16];
    u32 expected[16];
    for (u32 i = 0; i < 16; i++) {
        counts[i] = 0;
        expected[i] = data->_008[i];
        data->_008[i] = 0;
    }
    for (u32 i = 0; i < sizeof(Unk8015F924) / 2; i++) {
        u32 j, mask;
        mask = 1;
        for (j = 0; j < 16; j++) {
            if (words[i] & mask) {
                counts[j]++;
            }
            mask <<= 1;
        }
    }
    for (u32 i = 0; i < 16; i++) {
        if (expected[i] != counts[i]) {
            return FALSE;
        }
        data->_008[i] = expected[i];
    }
    return TRUE;
}

// TODO Ends a *_WAIT state of fn_8015D580.
static void fn_8016091C(s32 result, NANDCommandBlock *) {
    switch (lbl_8063F00C) {
        case LOAD_READ_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK:       lbl_8063F00C = LOAD_CHANGE_DIR; break;
                case NAND_RESULT_NOEXISTS: lbl_8063F00C = LOAD_CHECK_SPACE; break;
                default:                   lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_CHECK_SPACE_WAIT:
            if (result != NAND_RESULT_OK) {
                lbl_8063F00C = LOAD_ERROR;
            } else if (lbl_8063F020 == NAND_CHECK_SUCCESS) {
                lbl_8063F00C = LOAD_NO_FILE_DELAY;
            } else if (lbl_8063F020 & (NAND_CHECK_HOME_INSSPACE | NAND_CHECK_SYS_INSSPACE)) {
                lbl_8063F00C = LOAD_NO_SPACE;
            } else if (lbl_8063F020 & (NAND_CHECK_HOME_INSINODE | NAND_CHECK_SYS_INSINODE)) {
                lbl_8063F00C = LOAD_NO_INODE;
            }
            break;
        case LOAD_CHANGE_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK:      lbl_8063F00C = LOAD_OPEN; break;
                case NAND_RESULT_CORRUPT: lbl_8063F00C = LOAD_NAND_CORRUPT; break;
                default:                  lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_OPEN_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F00C = LOAD_SEEK_HEADER_0; break;
                default:             lbl_8063F00C = LOAD_ERROR; break;
            }
            break;
        case LOAD_SEEK_HEADER_0_WAIT:
            if (result >= 0) {
                lbl_8063F00C = LOAD_READ_HEADER_0;
            } else {
                lbl_8063F00C = LOAD_ERROR;
                freeHeaders();
            }
            break;
        case LOAD_READ_HEADER_0_WAIT:
            if (result >= 0) {
                lbl_8063F00C = LOAD_SEEK_HEADER_1;
            } else {
                lbl_8063F00C = LOAD_ERROR;
                freeHeaders();
                switch (result) {
                    case NAND_RESULT_CORRUPT:        lbl_8063F00C = LOAD_NAND_CORRUPT; break;
                    case NAND_RESULT_ECC_CRIT:
                    case NAND_RESULT_AUTHENTICATION: lbl_8063F00C = LOAD_DATA_CORRUPT; break;
                }
            }
            break;
        case LOAD_SEEK_HEADER_1_WAIT:
            if (result >= 0) {
                lbl_8063F00C = LOAD_READ_HEADER_1;
            } else {
                lbl_8063F00C = LOAD_ERROR;
                freeHeaders();
            }
            break;
        case LOAD_READ_HEADER_1_WAIT:
            if (result >= 0) {
                lbl_8063F00C = LOAD_SEEK_DATA;
            } else {
                lbl_8063F00C = LOAD_ERROR;
                freeHeaders();
                switch (result) {
                    case NAND_RESULT_CORRUPT:        lbl_8063F00C = LOAD_NAND_CORRUPT; break;
                    case NAND_RESULT_ECC_CRIT:
                    case NAND_RESULT_AUTHENTICATION: lbl_8063F00C = LOAD_DATA_CORRUPT; break;
                }
            }
            break;
        case LOAD_SEEK_DATA_WAIT:
            if (result >= 0) {
                lbl_8063F00C = LOAD_READ_DATA;
            } else {
                lbl_8063F00C = LOAD_ERROR;
                freeHeaders();
            }
            break;
        case LOAD_READ_DATA_WAIT:
            if (result >= 0) {
                lbl_8063F00C = LOAD_CHECK_DATA;
            } else {
                lbl_8063F00C = LOAD_ERROR;
                freeData();
                switch (result) {
                    case NAND_RESULT_CORRUPT:        lbl_8063F00C = LOAD_NAND_CORRUPT; break;
                    case NAND_RESULT_ECC_CRIT:
                    case NAND_RESULT_AUTHENTICATION: lbl_8063F00C = LOAD_DATA_CORRUPT; break;
                }
            }
            break;
        case LOAD_CLOSE_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F00C = LOAD_DELAY; break;
                default:
                    freeData();
                    lbl_8063F00C = LOAD_ERROR;
                    if (result == NAND_RESULT_CORRUPT) {
                        lbl_8063F00C = LOAD_NAND_CORRUPT;
                    }
                    break;
            }
            break;
    }
}

// TODO Ends a *_WAIT state of fn_8015E784.
static void fn_80160CC0(s32 result, NANDCommandBlock *) {
    switch (lbl_8063F010) {
        case SAVE_CREATE_CHANGE_HOME_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_CREATE_BANNER; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CREATE_BANNER_WAIT:
            switch (result) {
                case NAND_RESULT_OK:
                case NAND_RESULT_EXISTS: lbl_8063F010 = SAVE_CREATE_OPEN_BANNER; break;
                default:                 lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_OPEN_BANNER_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_WRITE_BANNER; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_WRITE_BANNER_WAIT:
            if (result >= 0) {
                lbl_8063F010 = SAVE_CREATE_CLOSE_BANNER;
            } else {
                lbl_8063F010 = SAVE_ERROR;
                freeData();
            }
            break;
        case SAVE_CREATE_CLOSE_BANNER_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_FREE_BANNER; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_CHANGE_HOME_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_CREATE_BANNER; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_CREATE_BANNER_WAIT:
            switch (result) {
                case NAND_RESULT_OK:
                case NAND_RESULT_EXISTS: lbl_8063F010 = SAVE_UPDATE_OPEN_BANNER; break;
                default:                 lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_OPEN_BANNER_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_WRITE_BANNER; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_WRITE_BANNER_WAIT:
            if (result >= 0) {
                lbl_8063F010 = SAVE_UPDATE_CLOSE_BANNER;
            } else {
                lbl_8063F010 = SAVE_ERROR;
                freeData();
            }
            break;
        case SAVE_UPDATE_CLOSE_BANNER_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_FREE_BANNER; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CREATE_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK:
                case NAND_RESULT_EXISTS: lbl_8063F010 = SAVE_CREATE_CHANGE_DIR; break;
                default:                 lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CHANGE_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_CREATE_DATA; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_CREATE_DATA_WAIT:
            switch (result) {
                case NAND_RESULT_OK:
                case NAND_RESULT_EXISTS: lbl_8063F010 = SAVE_CREATE_OPEN_DATA; break;
                default:                 lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_OPEN_DATA_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_COPY_DATA; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_WRITE_DATA_WAIT:
            if (result >= 0) {
                lbl_8063F010 = SAVE_CREATE_FREE_DATA;
            } else {
                lbl_8063F010 = SAVE_ERROR;
                freeData();
            }
            break;
        case SAVE_CREATE_CLOSE_DATA_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_RESTORE_DIR; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_CREATE_RESTORE_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_CREATE_SOUND; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_CHANGE_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_OPEN_DATA; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_OPEN_DATA_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_SEEK_DATA; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_SEEK_DATA_WAIT:
            if (result >= 0) {
                lbl_8063F010 = SAVE_UPDATE_COPY_DATA;
            } else {
                lbl_8063F010 = SAVE_ERROR;
            }
            break;
        case SAVE_UPDATE_WRITE_DATA_WAIT:
            if (result >= 0) {
                lbl_8063F010 = SAVE_UPDATE_FREE_DATA;
            } else {
                lbl_8063F010 = SAVE_ERROR;
                freeData();
            }
            break;
        case SAVE_UPDATE_CLOSE_DATA_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_RESTORE_DIR; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
        case SAVE_UPDATE_RESTORE_DIR_WAIT:
            switch (result) {
                case NAND_RESULT_OK: lbl_8063F010 = SAVE_UPDATE_SOUND; break;
                default:             lbl_8063F010 = SAVE_ERROR; break;
            }
            break;
    }
}

// TODO Ends REMOTE_WRITE_WAIT.
static void fn_801610A4(s32, s32 result) {
    switch (result) {
        case WPAD_ERR_NONE:          lbl_8063F014 = REMOTE_WRITE_DONE; break;
        case WPAD_ERR_NO_CONTROLLER: lbl_8063F014 = REMOTE_NO_CONTROLLER; break;
        case WPAD_ERR_TRANSFER:      lbl_8063F014 = REMOTE_NO_CONTROLLER; break;
        default:                     lbl_8063F014 = REMOTE_ERROR; break;
    }
}

// TODO Ends REMOTE_READ_WAIT.
static void fn_801610F4(s32, s32 result) {
    switch (result) {
        case WPAD_ERR_NONE:          lbl_8063F014 = REMOTE_READ_CHECK; break;
        case WPAD_ERR_NO_CONTROLLER: lbl_8063F014 = REMOTE_NO_CONTROLLER; break;
        case WPAD_ERR_TRANSFER:      lbl_8063F014 = REMOTE_NO_CONTROLLER; break;
        case WPAD_ERR_NOPERM:        lbl_8063F014 = REMOTE_ERROR; break;
        case WPAD_ERR_BUSY:
        case WPAD_ERR_INVALID:
        default:                     lbl_8063F014 = REMOTE_ERROR; break;
    }
}

// TODO Resets the save data.
void fn_80161164() {
    Unk8015F670 *data = fn_8015F670();
    fn_8015F67C();
    data->_000000._48 = 3;
    data->_000000._54 = 0x11;
    data->_000000._60 = 0;
    data->_000000._58 = 0;
    data->_000000._5c = 1;
    data->_000000._4c = 0;
    data->_000000._50 = 0;
    fn_801611CC();
    fn_80161294();
    fn_801612DC();
}

// TODO Resets the four objects.
void fn_801611CC() {
    fn_80161208(0);
    fn_80161208(1);
    fn_80161208(2);
    fn_80161208(3);
}

// TODO Resets one of the four objects.
void fn_80161208(u8 index) {
    Unk8015F6E0 *obj = fn_8015F6B0(index);
    memset(obj, 0, sizeof(Unk8015F6E0));
    obj->_4 = 0;
    obj->_0_31 = 0;
    obj->_8 = 0.0;
    fn_80054490(index);
    fn_800E4234(obj);
    fn_8016281C(index);
    fn_8016289C(index);
    fn_8016205C(obj);
}

// TODO Resets the settings common to the four objects.
void fn_80161294() {
    Unk8015F690 *obj = fn_8015F690();
    memset(obj, 0, sizeof(Unk8015F690));
    fn_8007D224();
    obj->_45 = 1;
    fn_80161308();
}

// TODO Clears the buffer of fn_8015F6A0.
void fn_801612DC() {
    memset(fn_8015F6A0(), 0, sizeof(lbl_80488300._00->_000180._000));
}

// TODO Sets the sound mode to the one of the console.
void fn_80161308() {
    Unk8015F690 *obj = fn_8015F690();
    switch (SCGetSoundMode()) {
        case SC_SOUND_MODE_MONO:
            obj->_43 = 0;
            fn_802544D8(nw4r::snd::OUTPUT_MODE_MONO);
            fn_80259408(FALSE);
            break;
        case SC_SOUND_MODE_STEREO:
            obj->_43 = 1;
            fn_802544D8(nw4r::snd::OUTPUT_MODE_STEREO);
            fn_80259408(TRUE);
            break;
        case SC_SOUND_MODE_SURROUND:
            obj->_43 = 1;
            fn_802544D8(nw4r::snd::OUTPUT_MODE_STEREO);
            fn_80259408(TRUE);
            lbl_8063F01A = true;
            break;
    }
}

// TODO Starts a write of a team to a Wii Remote (arg1 1 or 2), or a read (3 or 4); fn_80161504 runs it.
void fn_801613BC(Unk80058EA0 *team, s32 arg1, BOOL showMessages) {
    lbl_80488300._24 = team;
    lbl_80488300._28_31 = showMessages;
    lbl_80488300._0c =
        static_cast<Unk8015F924 *>(GSmem::allocFromHeapAligned(gUnkHeap2, 2 * sizeof(Unk8015F924), 0x40));
    memset(lbl_80488300._0c, 0, 2 * sizeof(Unk8015F924));
    switch (arg1) {
        case 1:
        case 3: lbl_80488300._1e = 0; break;
        case 2:
        case 4: lbl_80488300._1e = 1; break;
    }
    switch (arg1) {
        case 1:
        case 2:
            lbl_8063F014 = REMOTE_WRITE_INIT;
            lbl_80488300._1f = 3;
            break;
        case 3:
        case 4:
            lbl_8063F014 = REMOTE_READ_DELAY;
            lbl_80488300._1f = 3;
            lbl_80488300._21 = (u8)(0.5f + 60.0f * lbl_8063D988);
            break;
    }
    if (team == NULL) {
        lbl_8063F014 = REMOTE_NO_TEAM;
    }
}

// TODO Runs the transfer started by fn_801613BC; returns 1 once it is done, or a negative number for an error.
s8 fn_80161504() {
    switch (lbl_8063F014) {
        case REMOTE_WRITE_INIT:
        case REMOTE_WRITE:
        case REMOTE_WRITE_WAIT:
            lbl_80488300._18 = 0x514A;
            if (lbl_80488300._28_31) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_80488300._1e + 1));
                fn_800564B8(1, lbl_80488300._18);
            }
            break;
        case REMOTE_WRITE_DONE:
            lbl_80488300._18 = 0;
            if (lbl_80488300._28_31) {
                fn_800564B8(1, 0);
            }
            break;
        case REMOTE_READ_DELAY:
        case REMOTE_READ:
        case REMOTE_READ_WAIT:
        case REMOTE_READ_CHECK:
            lbl_80488300._18 = 0;
            if (lbl_80488300._28_31) {
                fn_800564B8(1, 0);
            }
            break;
        case REMOTE_READ_DONE:
            lbl_80488300._18 = 0;
            if (lbl_80488300._28_31) {
                fn_800564B8(1, 0);
            }
            break;
    }
    switch (lbl_8063F014) {
        case REMOTE_WRITE_INIT: {
            Unk80058EA0 team;
            team = *lbl_80488300._24;
            fn_80162210(&team);
            team._548._a5 = lbl_8063D5A8[0];
            team._548._a6 = lbl_8063D5A8[1];
            team._548._a7 = lbl_8063D5A8[2];
            team._548._a8 = lbl_8063D5A8[3];
            fn_80058CBC(&team);
            for (u16 i = 0; i < 2; i++) {
                lbl_80488300._0c[i]._050 = team;
                lbl_80488300._0c[i]._048 = fn_80162A90(0x3A);
                lbl_80488300._0c[i]._04c = fn_80162A90(0x3B);
                fn_8015F924(&lbl_80488300._0c[i]);
            }
            lbl_8063F014 = REMOTE_WRITE;
            break;
        }
        case REMOTE_WRITE:
            fn_802B37A8(reinterpret_cast<const u16 *>(lbl_8041EC10));
            lbl_8063F014 = REMOTE_WRITE_WAIT;
            switch (fn_802B306C(lbl_80488300._1e, lbl_80488300._0c, 2 * sizeof(Unk8015F924), 0, fn_801610A4)) {
                case WPAD_ERR_NO_CONTROLLER: lbl_8063F014 = REMOTE_NO_CONTROLLER; break;
                case WPAD_ERR_BUSY:
                    if (lbl_80488300._1f != 0) {
                        lbl_80488300._1f--;
                        lbl_8063F014 = REMOTE_WRITE;
                    } else {
                        lbl_8063F014 = REMOTE_BUSY;
                    }
                    break;
            }
            break;
        case REMOTE_WRITE_DONE:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return 1;
        case REMOTE_READ_DELAY:
            if (lbl_80488300._21 != 0) {
                lbl_80488300._21--;
                break;
            }
            if (fn_80059A6C(0x20000000, lbl_80488300._1e, 0, 1) == 0) {
                lbl_8063F014 = REMOTE_NO_CONTROLLER;
                break;
            }
            fn_802B37A8(reinterpret_cast<const u16 *>(lbl_8041EC10));
            if (fn_802B3708(lbl_80488300._1e, &lbl_8063F030) == WPAD_ERR_NONE) {
                lbl_8063F014 = REMOTE_READ;
                lbl_80488300._20 = 0;
            } else {
                lbl_8063F014 = REMOTE_NO_DATA;
            }
            break;
        case REMOTE_READ: {
            s32 result;
            lbl_8063F014 = REMOTE_READ_WAIT;
            if (lbl_80488300._20 == 0) {
                result = fn_802B341C(lbl_80488300._1e, lbl_80488300._0c, sizeof(Unk8015F924), 0, fn_801610F4);
            } else {
                result = fn_802B341C(lbl_80488300._1e,
                                     &lbl_80488300._0c[1],
                                     sizeof(Unk8015F924),
                                     sizeof(Unk8015F924),
                                     fn_801610F4);
            }
            switch (result) {
                case WPAD_ERR_NO_CONTROLLER: lbl_8063F014 = REMOTE_NO_CONTROLLER; break;
                case WPAD_ERR_BUSY:
                    if (lbl_80488300._1f != 0) {
                        lbl_80488300._1f--;
                        lbl_8063F014 = REMOTE_WRITE;
                    } else {
                        lbl_8063F014 = REMOTE_BUSY;
                    }
                    break;
                case WPAD_ERR_NOPERM: lbl_8063F014 = REMOTE_NO_DATA; break;
                case WPAD_ERR_BROKEN: lbl_8063F014 = REMOTE_NO_DATA; break;
            }
            break;
        }
        case REMOTE_READ_CHECK:
            switch (lbl_80488300._20) {
                case 0:
                    if (fn_8015FB48(&lbl_80488300._0c[0])) {
                        if (lbl_80488300._0c[0]._050._548._a5 != lbl_8063D5A8[0] ||
                            lbl_80488300._0c[0]._050._548._a6 != lbl_8063D5A8[1] ||
                            lbl_80488300._0c[0]._050._548._a7 != lbl_8063D5A8[2] ||
                            lbl_80488300._0c[0]._050._548._a8 != lbl_8063D5A8[3]) {
                            lbl_8063F014 = REMOTE_NO_DATA;
                            break;
                        }
                        lbl_8063F014 = REMOTE_READ_DONE;
                        if (lbl_80488300._0c[0]._048 == fn_80162A90(0x3A) &&
                            lbl_80488300._0c[0]._04c == fn_80162A90(0x3B)) {
                            lbl_8063F014 = REMOTE_SAME_SAVE;
                        }
                    } else {
                        lbl_80488300._20 = 1;
                        lbl_8063F014 = REMOTE_READ;
                    }
                    break;
                case 1:
                    if (fn_8015FB48(&lbl_80488300._0c[1])) {
                        if (lbl_80488300._0c[1]._050._548._a5 != lbl_8063D5A8[0] ||
                            lbl_80488300._0c[1]._050._548._a6 != lbl_8063D5A8[1] ||
                            lbl_80488300._0c[1]._050._548._a7 != lbl_8063D5A8[2] ||
                            lbl_80488300._0c[1]._050._548._a8 != lbl_8063D5A8[3]) {
                            lbl_8063F014 = REMOTE_NO_DATA;
                            break;
                        }
                        lbl_8063F014 = REMOTE_READ_DONE;
                        if (lbl_80488300._0c[1]._048 == fn_80162A90(0x3A) &&
                            lbl_80488300._0c[1]._04c == fn_80162A90(0x3B)) {
                            lbl_8063F014 = REMOTE_SAME_SAVE;
                        }
                    } else {
                        lbl_8063F014 = REMOTE_DATA_CORRUPT;
                    }
                    break;
            }
            break;
        case REMOTE_READ_DONE:
            *lbl_80488300._24 = lbl_80488300._0c[lbl_80488300._20]._050;
            fn_80058E34(lbl_80488300._24);
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return 1;
        case REMOTE_NO_TEAM:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -1;
        case REMOTE_NO_CONTROLLER:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -2;
        case REMOTE_BUSY:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -3;
        case REMOTE_ERROR:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -4;
        case REMOTE_NO_DATA:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -5;
        case REMOTE_DATA_CORRUPT:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -6;
        case REMOTE_SAME_SAVE:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -7;
        case REMOTE_FAILED:
            freeRemoteData();
            lbl_8063F014 = REMOTE_IDLE;
            return -8;
    }
    return 0;
}

// TODO Sets the rules of one of the four objects to three rows of the table, and their names.
void fn_8016205C(Unk8015F6E0 *arg0) {
    for (u16 i = 0; i < 3; i++) {
        Unk803978A8 *rules = &arg0->_660b8[i];
        u16 row = lbl_8063D5AC[i];
        rules->_00 = lbl_8063CE34._5c.fn_803978DC(row);
        rules->_02 = lbl_8063CE34._5c.fn_80397910(row);
        rules->_04 = lbl_8063CE34._5c.fn_80397944(row);
        rules->_06 = lbl_8063CE34._5c.fn_80397978(row);
        rules->_08 = lbl_8063CE34._5c.fn_803979AC(row);
        rules->_0a = lbl_8063CE34._5c.fn_803979E0(row);
        rules->_0c_0 = lbl_8063CE34._5c.fn_80397A14(row);
        rules->_0c_1 = lbl_8063CE34._5c.fn_80397A4C(row);
        rules->_0c_2 = lbl_8063CE34._5c.fn_80397A84(row);
        rules->_0c_3 = lbl_8063CE34._5c.fn_80397ABC(row);
        rules->_0c_4 = lbl_8063CE34._5c.fn_80397AF4(row);
        rules->_0c_5 = lbl_8063CE34._5c.fn_80397B2C(row);
        rules->_0c_6 = lbl_8063CE34._5c.fn_80397B64(row);
        rules->_0c_7 = lbl_8063CE34._5c.fn_80397B9C(row);
    }
    fn_802503D8(0x306C, arg0->_660e2[0]);
    fn_802503D8(0x306D, arg0->_660e2[1]);
    fn_802503D8(0x306E, arg0->_660e2[2]);
}

// TODO Copies the player of the current object into a team.
void fn_80162210(Unk80058EA0 *team) {
    Unk8015F6E0 *obj = fn_8015F6E0();
    team->_6c4[0] = fn_80162A90(0xB);
    team->_6c4[1] = fn_80162A90(0xC);
    team->_6c4[2] = fn_80162A90(0xD);
    team->_6d0[0] = fn_80162A90(0xE);
    team->_6d0[1] = fn_80162A90(0xF);
    team->_6d0[2] = fn_80162A90(0x10);
    team->_6d0[3] = fn_80162A90(0x11);
    team->_6d0[4] = fn_80162A90(0x12);
    team->_6d0[5] = fn_80162A90(0x13);
    team->_6d0[6] = fn_80162A90(0x14);
    team->_6d0[7] = fn_80162A90(0x15);
    team->_6d8 = fn_80162A90(0x16);
    team->_6d9 = fn_80162A90(0x17);
    team->_6dc = fn_80162A90(0x3A);
    team->_6e0 = fn_80162A90(0x3B);
    team->_548 = obj->_00010;
}

// TODO Makes the banner of the save data.
void fn_80162498() {
    if (lbl_80488300._10 == NULL) {
        lbl_80488300._10 = static_cast<NANDBanner *>(GSmem::allocFromHeapAligned(gUnkHeap2, sizeof(NANDBanner), 0x40));
    }
    memset(lbl_80488300._10, 0, sizeof(NANDBanner));
    NANDInitBanner(lbl_80488300._10, 1, lbl_803FC460, lbl_80641608);
    memcpy(lbl_80488300._10->bannerTexture, fn_8005AC60(14, 0x277A0C00) + 1, NAND_BANNER_TEXTURE_SIZE);
    memcpy(lbl_80488300._10->iconTexture[0], fn_8005AC60(14, 0x277B0C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[1], fn_8005AC60(14, 0x277C0C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[2], fn_8005AC60(14, 0x277D0C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[3], fn_8005AC60(14, 0x277E0C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[4], fn_8005AC60(14, 0x277F0C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[5], fn_8005AC60(14, 0x27800C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[6], fn_8005AC60(14, 0x27810C00) + 1, NAND_BANNER_ICON_SIZE);
    memcpy(lbl_80488300._10->iconTexture[7], fn_8005AC60(14, 0x27820C00) + 1, NAND_BANNER_ICON_SIZE);
    NANDSetIconSpeed(lbl_80488300._10, 0, 2);
    NANDSetIconSpeed(lbl_80488300._10, 1, 2);
    NANDSetIconSpeed(lbl_80488300._10, 2, 2);
    NANDSetIconSpeed(lbl_80488300._10, 3, 2);
    NANDSetIconSpeed(lbl_80488300._10, 4, 2);
    NANDSetIconSpeed(lbl_80488300._10, 5, 2);
    NANDSetIconSpeed(lbl_80488300._10, 6, 2);
    NANDSetIconSpeed(lbl_80488300._10, 7, 2);
    NANDGetHomeDir(lbl_80488598);
}

// TODO Frees the banner of the save data.
void fn_80162724() {
    GSmem::freeToHeap(gUnkHeap2, lbl_80488300._10);
    lbl_80488300._10 = NULL;
}
