// Imported from doldecomp/ogws (CC0), src/revolution/NdevExi2AD/DebuggerDriver.c and exi2.c; names adapted to our
// SDK headers, helpers marked inline and defined before their first use
#include <private/NdevExi2AD/DebuggerDriver.h>
#include <private/NdevExi2AD/ODEMU.h>
#include <private/NdevExi2AD/exi2.h>
#include <private/exi.h>
#include <private/hollywood.h>
#include <private/os.h>

#define ROUND_UP(x, align) (((x) + (align) - 1) & (-(align)))

// DebuggerDriver.c
/* 0x8063F2C0 */ static u32 __DBRecvDataSize;
/* 0x8063F2BC */ static u32 __DBRecvMail;
/* 0x8063F2B8 */ static u8 __DBEXIInputFlag;
/* 0x8063F2B4 */ static __OSInterruptHandler __DBDbgCallback;
/* 0x8063F2B0 */ static __OSInterruptHandler __DBMtrCallback;

void __DBMtrHandler(s16 type, OSContext *ctx) {
    __DBEXIInputFlag = TRUE;

    if (__DBMtrCallback != NULL) {
        __DBMtrCallback(0, ctx);
    }
}

void __DBIntrHandler(s16 type, OSContext *ctx) {
    PI_WRITE_REG(PI_INTERRUPT_CAUSE, 1 << PI_INTERRUPT_DEBUG);
    if (__DBDbgCallback != NULL) {
        __DBDbgCallback(type, ctx);
    }
}

static inline u8 __DBReadUSB_CSR(void) {
    u8 val;
    __DBEXIReadReg(0x34000000, &val, sizeof(val));
    return val;
}

static inline void __DBWaitForSendMail(void) {
    while (__DBReadUSB_CSR() & 0x4) {}
}

static inline void __DBCheckMailBox(void) {
    u8 csr = __DBReadUSB_CSR();
    if (!(csr & 0x8)) {
        u32 mail;
        __DBReadMailbox(&mail);
        if (ODEMUIsValidMail(mail)) {
            __DBRecvMail = mail;
            __DBRecvDataSize = ODEMUGetSize(mail);
            __DBEXIInputFlag = TRUE;
        }
    }
}

void DBInitComm(u8 **flagOut, __OSInterruptHandler handler) {
    BOOL enabled = OSDisableInterrupts();

    *flagOut = &__DBEXIInputFlag;
    __DBMtrCallback = handler;
    __DBEXIInit();

    OSRestoreInterrupts(enabled);
}

void DBInitInterrupts(void) {
    __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_2_EXI | OS_INTERRUPTMASK_EXI_2_TC);
    __OSMaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
    __DBDbgCallback = __DBMtrHandler;
    __OSSetInterruptHandler(__OS_INTERRUPT_PI_DEBUG, __DBIntrHandler);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
}

u32 DBQueryData(void) {
    __DBEXIInputFlag = FALSE;

    if (__DBRecvDataSize == 0) {
        BOOL enabled = OSDisableInterrupts();
        __DBCheckMailBox();
        OSRestoreInterrupts(enabled);
    }

    return __DBRecvDataSize;
}

BOOL DBRead(void *dst, u32 size) {
    BOOL enabled = OSDisableInterrupts();

    __DBRead(ODEMUGetPc2NngcOffset(__DBRecvMail) + 0x1000, dst, ROUND_UP(size, 4));
    __DBRecvDataSize = 0;
    __DBEXIInputFlag = FALSE;

    OSRestoreInterrupts(enabled);

    return FALSE;
}

BOOL DBWrite(const void *src, u32 size) {
    /* 0x8063D6C8 */ static u8 l_byOffsetCounter = 128;

    BOOL enabled = OSDisableInterrupts();

    u32 ofs, mail;

    __DBWaitForSendMail();

    ofs = 0;
    if (!(++l_byOffsetCounter & 0x1)) {
        ofs = 0;
    } else {
        ofs = 0x800;
    }

    while (__DBWrite(ofs, src, ROUND_UP(size, 4)) == 0) {}

    __DBWaitForSendMail();

    mail = ODEMUGenMailData(l_byOffsetCounter, size);
    while (__DBWriteMailbox(mail) == 0) {}

    __DBWaitForSendMail();

    OSRestoreInterrupts(enabled);

    return FALSE;
}

void DBOpen(void) {}

void DBClose(void) {}

// include/revolution/EXI/EXIHardware.h
typedef struct EXIChannelParam {
    u32 cpr;    // at 0x0
    void *mar;  // at 0x4
    u32 length; // at 0x8
    u32 cr;     // at 0xC
    u32 data;   // at 0x10
} EXIChannelParam;

volatile EXIChannelParam EXI_CHAN_PARAMS[EXI_CHAN_MAX] ADDRESS(0xCD006800);

// CPR - Channel Parameter Register
#define EXI_CPR_EXIINTMASK (1 << 0)
#define EXI_CPR_EXIINT (1 << 1)
#define EXI_CPR_TCINTMASK (1 << 2)
#define EXI_CPR_TCINT (1 << 3)
#define EXI_CPR_CLK (1 << 4 | 1 << 5 | 1 << 6)
#define EXI_CPR_CS0B (1 << 7)
#define EXI_CPR_CS1B (1 << 8)
#define EXI_CPR_CS2B (1 << 9)
#define EXI_CPR_EXTINTMASK (1 << 10)
#define EXI_CPR_EXTINT (1 << 11)
#define EXI_CPR_EXT (1 << 12)
#define EXI_CPR_ROMDIS (1 << 13)

// CR - Control Register
#define EXI_CR_TSTART (1 << 0)
#define EXI_CR_DMA (1 << 1)
#define EXI_CR_RW (1 << 2 | 1 << 3)
#define EXI_CR_TLEN (1 << 4 | 1 << 5)

// include/revolution/EXI/EXICommon.h
static inline u32 __EXISwap32(u32 val) {
    return val >> 24 & 0x000000FF | val >> 8 & 0x0000FF00 | val << 8 & 0x00FF0000 | val << 24 & 0xFF000000;
}

// exi2.c
static inline BOOL __EXI2Select(void) {
    u32 cpr = EXI_CHAN_PARAMS[EXI_CHAN_2].cpr;

    // @bug Maybe bug? 0x40 is LSB bit of CLK. Surely meant to be CS1B
    EXI_CHAN_PARAMS[EXI_CHAN_2].cpr =
        ((cpr & (EXI_CPR_EXIINTMASK | EXI_CPR_TCINTMASK | EXI_CPR_EXTINTMASK)) | 0x40 | EXI_CPR_CS0B);

    return TRUE;
}

static inline BOOL __EXI2Deselect(void) {
    u32 cpr = EXI_CHAN_PARAMS[EXI_CHAN_2].cpr;

    EXI_CHAN_PARAMS[EXI_CHAN_2].cpr = cpr & (EXI_CPR_EXIINTMASK | EXI_CPR_TCINTMASK | EXI_CPR_EXTINTMASK);

    return TRUE;
}

static inline BOOL __EXI2Sync(void) {
    while (EXI_CHAN_PARAMS[EXI_CHAN_2].cr & EXI_CR_TSTART) {
        ;
    }

    return TRUE;
}

BOOL __EXI2Imm(void *mem, s32 size, u32 type) {
    int i;

    if (type != EXI_READ) {
        u32 imm = 0;

        for (i = 0; i < size; i++) {
            const u8 *bmem = (const u8 *)mem;
            imm |= bmem[i] << (3 - i) * 8;
        }

        EXI_CHAN_PARAMS[EXI_CHAN_2].data = imm;
    }

    EXI_CHAN_PARAMS[EXI_CHAN_2].cr = type << 2 | EXI_CR_TSTART | (size - 1) * 16;

    __EXI2Sync();

    if (type == EXI_READ) {
        u32 imm = EXI_CHAN_PARAMS[EXI_CHAN_2].data;

        u8 *bmem = (u8 *)mem;
        for (i = 0; i < size; i++, bmem++) {
            *bmem = imm >> (3 - i) * 8;
        }
    }

    return TRUE;
}

void __DBEXIInit(void) {
    u32 val0, val1;

    __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_2_EXI | OS_INTERRUPTMASK_EXI_2_TC);
    while ((EXI_CHAN_PARAMS[EXI_CHAN_2].cr & EXI_CR_TSTART) == 1) {}
    EXI_CHAN_PARAMS[EXI_CHAN_2].cpr = 0;

    val0 = 0xB4000000;
    val1 = 0xD4000000;

    __EXI2Select();
    __EXI2Imm(&val0, 4, EXI_WRITE);
    __EXI2Sync();

    __EXI2Imm(&val1, 4, EXI_WRITE);
    __EXI2Sync();
    __EXI2Deselect();
}

BOOL __DBEXIReadReg(u32 cmd, void *mem, s32 size) {
    BOOL error = FALSE;
    u32 read_val = 0;

    error = error | !__EXI2Select();
    error = error | !__EXI2Imm(&cmd, sizeof(cmd), EXI_WRITE);
    error = error | !__EXI2Sync();
    error = error | !__EXI2Imm(&read_val, sizeof(read_val), EXI_READ);
    error = error | !__EXI2Sync();
    error = error | !__EXI2Deselect();

    switch (size) {
        case 1:  *(u8 *)mem = read_val >> 24; break;
        case 2:  *(u16 *)mem = read_val >> 24 | read_val >> 8 & 0xFF00; break;
        default: *(u32 *)mem = __EXISwap32(read_val); break;
    }

    return error == FALSE;
}

BOOL __DBEXIWriteReg(u32 cmd, const void *mem, s32 size) {
    BOOL error = FALSE;
    u32 write_val = 0;

    switch (size) {
        case 1:  write_val = *(u8 *)mem << 24; break;
        case 2:  write_val = *(u16 *)mem << 24 | (*(u16 *)mem & 0xFF00) << 8; break;
        default: write_val = __EXISwap32(*(u32 *)mem); break;
    }

    error = error | !__EXI2Select();
    error = error | !__EXI2Imm(&cmd, sizeof(cmd), EXI_WRITE);
    error = error | !__EXI2Sync();
    error = error | !__EXI2Imm(&write_val, sizeof(write_val), EXI_WRITE);
    error = error | !__EXI2Sync();
    error = error | !__EXI2Deselect();

    return error == FALSE;
}

BOOL __DBEXIReadRam(u32 cmd, void *mem, s32 size) {
    BOOL error = FALSE;
    u32 read_val;
    u32 *lmem = (u32 *)mem;

    error = error | !__EXI2Select();
    error = error | !__EXI2Imm(&cmd, sizeof(cmd), EXI_WRITE);
    error = error | !__EXI2Sync();

    for (; size > 0; size -= 4) {
        error = error | !__EXI2Imm(&read_val, sizeof(read_val), EXI_READ);
        error = error | !__EXI2Sync();
        *lmem++ = read_val;
    }

    error = error | !__EXI2Deselect();

    return error == FALSE;
}

BOOL __DBEXIWriteRam(u32 cmd, const void *mem, s32 size) {
    BOOL error = FALSE;
    u32 *lmem = (u32 *)mem;

    error = error | !__EXI2Select();
    error = error | !__EXI2Imm(&cmd, sizeof(cmd), EXI_WRITE);
    error = error | !__EXI2Sync();

    for (; size > 0; size -= 4) {
        u32 write_val = *lmem++;
        error = error | !__EXI2Imm(&write_val, sizeof(write_val), EXI_WRITE);
        error = error | !__EXI2Sync();
    }

    error = error | !__EXI2Deselect();

    return error == FALSE;
}
