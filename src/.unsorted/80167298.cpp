#include ".unsorted/80167298.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80167820.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/80168C1C.hpp"
#include "gs/GSthread.hpp"

#include <revolution/sc.h>
#include <revolution/vi.h>
#include <stdio.h>
#include <string.h>

#include "common.hpp"

// Data that another console sends.
// size: 0xC
struct Unk8041F444 {
    /* 0x0 */ const char *_0; // name of the data, NULL at the end of the table
    /* 0x4 */ s32 (*_4)(u16 idx, const char *name, s32 size);
    /* 0x8 */ s32 (*_8)(u16 idx, const char *name, void *data, s32 size);
};

// Data that another console asks for.
// size: 0x10
struct Unk8041F500 {
    /* 0x0 */ const char *_0; // name of the data, NULL at the end of the table
    /* 0x4 */ s32 (*_4)(const char *name, s32 size, s32 arg2);
    /* 0x8 */ s32 (*_8)(const char *name, void *buffer, s32 size, s32 arg3);
    /* 0xC */ s32 _C; // last argument of _4 and _8
};

extern const char *lbl_8063D2D0;

/* 0x8048C928 */ static char lbl_8048C928[0x200]; // data of "pseudo:config/version"

// TODO Name: called through lbl_8041F444; accepts data of any size
s32 fn_80167298(u16 idx, const char *name, s32 size) {
    return size;
}

// TODO Name: called through lbl_8041F500; writes the date and region of the build and the languages, and returns the
// size of "pseudo:config/version"
s32 fn_801672A0(const char *name, s32 size, s32 arg2) {
    strcpy(lbl_8048C928, lbl_8063D2D0);
    char *end = lbl_8048C928 + strlen(lbl_8048C928);
    sprintf(end, ";lang=%d", fn_80058BA4());
    end = lbl_8048C928 + strlen(lbl_8048C928);
    sprintf(end, ";sclang=%d", SCGetLanguage());
    u32 dataSize = strlen(lbl_8048C928) + 1;
    if (dataSize > size) {
        dataSize = size;
    }
    return dataSize;
}

// TODO Name: called through lbl_8041F500; copies "pseudo:config/version"
s32 fn_80167354(const char *name, void *buffer, s32 size, s32 arg3) {
    u32 dataSize = strlen(lbl_8048C928) + 1;
    if (dataSize > size) {
        dataSize = size;
    }
    memcpy(buffer, lbl_8048C928, dataSize);
    return dataSize;
}

// TODO Name: called through lbl_8041F500; returns the size of "pseudo:config/protocol"
s32 fn_801673C4(const char *name, s32 size, s32 arg2) {
    return size < sizeof(u32) ? size : sizeof(u32);
}

// TODO Name: called through lbl_8041F500; copies "pseudo:config/protocol"
s32 fn_801673D8(const char *name, void *buffer, s32 size, s32 arg3) {
    u32 data = fn_801687D0();
    memcpy(buffer, &data, sizeof(data));
    return sizeof(data);
}

// TODO Name: called through lbl_8041F500; returns the size of "pseudo:battle/params"
s32 fn_8016741C(const char *name, s32 size, s32 arg2) {
    return size < sizeof(Unk80167430) ? size : sizeof(Unk80167430);
}

// TODO Name: called through lbl_8041F500; copies "pseudo:battle/params"
s32 fn_80167430(const char *name, void *buffer, s32 size, s32 arg3) {
    Unk80167430 data;
    data._0 = fn_80168AFC();
    data._4 = fn_80168B0C();
    memcpy(buffer, &data, sizeof(data));
    return sizeof(data);
}

// TODO Name: called through lbl_8041F500; returns the size of "pseudo:battle/battlepass"
s32 fn_8016747C(const char *name, s32 size, s32 arg2) {
    return size < sizeof(Unk80058EA0) ? size : sizeof(Unk80058EA0);
}

// TODO Name: called through lbl_8041F500; copies "pseudo:battle/battlepass"
s32 fn_80167490(const char *name, void *buffer, s32 size, s32 arg3) {
    Unk80058EA0 *data = fn_801689A0();
    fn_80168B6C(fn_801689A0());
    memcpy(buffer, data, sizeof(*data));
    return sizeof(*data);
}

/* 0x8041F444 */ static Unk8041F444 lbl_8041F444[] = {
    {"pseudo:fight/result", fn_80167298, fn_80167820},
    {"pseudo:fight/battleselect", fn_80167298, fn_80167874},
    {"pseudo:fight/usermsg", fn_80167298, fn_801678B4},
    {"pseudo:fight/userstat", fn_80167298, fn_801678F4},
    {"pseudo:fight/wcompack_chain", fn_80168DF4, fn_80168E58},
    {"pseudo:battle/pbrcheck_result", fn_80167298, fn_80167934},
    {NULL},
};

/* 0x8041F500 */ static Unk8041F500 lbl_8041F500[] = {
    {"pseudo:config/version", fn_801672A0, fn_80167354},
    {"pseudo:config/protocol", fn_801673C4, fn_801673D8},
    {"pseudo:battle/battlepass", fn_8016747C, fn_80167490},
    {"pseudo:battle/params", fn_8016741C, fn_80167430},
    {NULL},
};

// TODO Name: compares a name with the one of a table entry, as strcmp does
static inline s32 compareName(const char *name, const char *const &entryName) {
    return strcmp(name, entryName);
}

// TODO Name: gsapi::WiFi callback, set with fn_8025EB58; the size that the receiver accepts, or -1
s32 fn_801674E4(u16 idx, const char *name, s32 size) {
    if (fn_80162B70() == 1) {
        VIEnableDimming(FALSE);
        GSthreadManager::sInstance->sleepCurrentThread();
        VIEnableDimming(TRUE);
    }
    for (s32 i = 0; lbl_8041F444[i]._0 != NULL; i++) {
        if (compareName(name, lbl_8041F444[i]._0) == 0) {
            if (lbl_8041F444[i]._4 != NULL) {
                return lbl_8041F444[i]._4(idx, name, size);
            }
            return -1;
        }
    }
    return -1;
}

// TODO Name: gsapi::WiFi callback, set with fn_8025EB50; takes the received data
s32 fn_801675B8(u8 idx, const char *name, void *data, s32 size) {
    for (s32 i = 0; lbl_8041F444[i]._0 != NULL; i++) {
        if (compareName(name, lbl_8041F444[i]._0) == 0) {
            if (lbl_8041F444[i]._8 != NULL) {
                return lbl_8041F444[i]._8(idx, name, data, size);
            }
            return -1;
        }
    }
    return -1;
}

// TODO Name: gsapi::WiFi callback, set with fn_8025EB48; the size of the data to send, or -1
s32 fn_80167670(const char *name, s32 size) {
    for (s32 i = 0; lbl_8041F500[i]._0 != NULL; i++) {
        if (compareName(name, lbl_8041F500[i]._0) == 0 || compareName("*", lbl_8041F500[i]._0) == 0) {
            if (lbl_8041F500[i]._4 != NULL) {
                return lbl_8041F500[i]._4(name, size, lbl_8041F500[i]._C);
            }
            return -1;
        }
    }
    return -1;
}

// TODO Name: gsapi::WiFi callback, set with fn_8025EB40; copies the data to send
s32 fn_80167734(const char *name, void *buffer, s32 size) {
    for (s32 i = 0; lbl_8041F500[i]._0 != NULL; i++) {
        if (compareName(name, lbl_8041F500[i]._0) == 0 || compareName("*", lbl_8041F500[i]._0) == 0) {
            if (lbl_8041F500[i]._8 != NULL) {
                return lbl_8041F500[i]._8(name, buffer, size, lbl_8041F500[i]._C);
            }
            return -1;
        }
    }
    return -1;
}
