#pragma once

#include <revolution/so/SOBasic.h>
#include <revolution/types.h>

struct Unk803231FC;
struct Unk80336828;
struct Unk80349DE8;
struct Unk80349DB8;

// Result of the functions that open a socket, start a connection or send a message.
enum Unk8034D060Result {
    UNK_8034D060_SUCCESS       = 0,
    UNK_8034D060_OUT_OF_MEMORY = 1,
    UNK_8034D060_SOCKET_ERROR  = 3,
    UNK_8034D060_BAD_ADDRESS   = 4, // fn_8034DC30 cannot read the address
    UNK_8034D060_NOT_OPEN      = 8, // the state is not UNK_80349DB8_OPEN
    UNK_8034D060_BAD_LENGTH    = 9, // the length in front of the message is not its own
    UNK_8034D060_SEND_FAILED   = 10
};

// What each message of a socket starts with. fn_8034D060 takes any other value as a number of bytes.
enum Unk80349DE8Prefix {
    UNK_80349DE8_LENGTH_IN_FRONT = 2, // length of the rest of the message, as a u16
    UNK_80349DE8_NO_ADDRESS      = 3  // nothing in front, and the socket is not bound to an address
};

// State of a connection.
enum Unk80349DB8State {
    UNK_80349DB8_STARTED_HERE    = 0,
    UNK_80349DB8_STARTED_BY_PEER = 2,
    UNK_80349DB8_UNDECIDED       = 4, // the only state in which fn_80349498 and fn_8034953C answer
    UNK_80349DB8_OPEN            = 5,
    UNK_80349DB8_CLOSING         = 6, // a message of type UNK_8034C1C4_REFUSE or UNK_8034C1C4_END was sent
    UNK_80349DB8_CLOSED          = 7
};

// State of a connection as fn_80349D84 returns it.
enum Unk80349D84State {
    UNK_80349D84_STARTING = 0,
    UNK_80349D84_OPEN     = 1,
    UNK_80349D84_CLOSING  = 2,
    UNK_80349D84_CLOSED   = 3
};

// Type of a message, the byte after lbl_8063E580. Messages with a type below 8 have a number and are kept.
enum Unk8034C1C4Type {
    UNK_8034C1C4_DATA                = 0,
    UNK_8034C1C4_QUESTION            = 1, // 32 bytes for which fn_80348644 computes the answer
    UNK_8034C1C4_QUESTION_AND_ANSWER = 2,
    UNK_8034C1C4_ACCEPT              = 4,
    UNK_8034C1C4_REFUSE              = 5,
    UNK_8034C1C4_END                 = 6,
    UNK_8034C1C4_EMPTY               = 7,   // sent when nothing was sent for 30 seconds
    UNK_8034C1C4_RECEIVED            = 100, // the next number that is expected
    UNK_8034C1C4_MISSING             = 101, // the number of a message to send again, or the first and the last
    UNK_8034C1C4_TIME                = 102, // "time" and the value of fn_80338FD8
    UNK_8034C1C4_NO_CONNECTION       = 104
};

typedef void (*Unk80335DB8FreeCallback)(void *element);
typedef int (*Unk80336430CompareCallback)(const void *element0, const void *element1);
typedef void (*Unk803365C8Callback)(void *element, void *param);
typedef BOOL (*Unk80336664Callback)(void *element, void *param);
typedef s32 (*Unk80336828HashCallback)(const void *element, s32 bucketCount);

typedef void (*Unk803499F0Callback)(Unk80349DE8 *socket);
typedef void (*Unk80349A88Callback)(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 time, void *message, s32 length);
typedef void (*Unk80348C18Callback)(Unk80349DB8 *connection, s32 result, void *message, s32 length);
typedef void (*Unk80348CF4Callback)(Unk80349DB8 *connection, void *message, s32 length, s32 numbered);
typedef void (*Unk80348DCCCallback)(Unk80349DB8 *connection, s32 arg1);
typedef void (*Unk80348E88Callback)(Unk80349DB8 *connection, s32 time);
typedef void (*Unk80348F44Callback)(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered);
typedef void (*Unk80349154Callback)(Unk80349DE8 *socket,
                                    Unk80349DB8 *connection,
                                    u32 address,
                                    u16 port,
                                    BOOL noMessage,
                                    const void *message,
                                    s32 length);
typedef BOOL (*Unk80349DF0Callback)(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 length);

// Array of elements of any type.
// size: 0x18
struct Unk80335EE8 {
    /* 0x00 */ s32 _00; // number of elements
    /* 0x04 */ s32 _04; // number of elements that fit in _14
    /* 0x08 */ s32 _08; // size of an element
    /* 0x0C */ s32 _0C; // number of elements that fn_80335F20 adds to _04
    /* 0x10 */ Unk80335DB8FreeCallback _10;
    /* 0x14 */ void *_14;
};

// Hash table.
// size: 0x14
struct Unk80336828 {
    /* 0x00 */ Unk80335EE8 **_00; // buckets
    /* 0x04 */ s32 _04;           // number of buckets
    /* 0x08 */ Unk80335DB8FreeCallback _08;
    /* 0x0C */ Unk80336828HashCallback _0C;
    /* 0x10 */ Unk80336430CompareCallback _10;
};

// State of the hash of fn_80336CA4.
// size: 0x58
struct Unk80336CA4 {
    /* 0x00 */ u32 _00[4];
    /* 0x10 */ u32 _10[2]; // number of bits so far, low word first
    /* 0x18 */ u8 _18[0x40];
};

// Byte buffer that is filled from its start.
// size: 0xC
struct Unk80348950 {
    /* 0x0 */ u8 *mData;
    /* 0x4 */ s32 mSize;
    /* 0x8 */ s32 mLength;
};

// Message in the buffer at 0x50 of a connection.
// size: 0x10
struct Unk8034CE0C {
    /* 0x0 */ s32 mStart;
    /* 0x4 */ s32 mLength;
    /* 0x8 */ u16 _8; // number
    /* 0xC */ u32 _C; // time at which it was last sent
};

// Functions that are called for a connection.
// size: 0x10
struct Unk80349A8C {
    /* 0x0 */ Unk80348C18Callback _0;
    /* 0x4 */ Unk80348CF4Callback _4;
    /* 0x8 */ Unk80348DCCCallback _8;
    /* 0xC */ Unk80348E88Callback _C;
};

// UDP socket shared by several connections.
// size: 0x4C
struct Unk80349DE8 {
    /* 0x00 */ s32 _00;          // result of fn_80337BC4
    /* 0x04 */ u32 _04;          // IP address
    /* 0x08 */ u16 _08;          // port
    /* 0x0C */ Unk80336828 *_0C; // connections by address and port
    /* 0x10 */ Unk80335EE8 *_10; // connections in state UNK_80349DB8_CLOSED
    /* 0x14 */ BOOL _14;         // to be freed when _1C is 0 again
    /* 0x18 */ u8 _unk18[0x4];
    /* 0x1C */ s32 _1C; // number of functions of the socket and its connections that are running
    /* 0x20 */ Unk80349A88Callback _20;
    /* 0x24 */ Unk803499F0Callback _24;
    /* 0x28 */ Unk80349154Callback _28;
    /* 0x2C */ Unk80349154Callback _2C;
    /* 0x30 */ Unk80349DF0Callback _30;
    /* 0x34 */ u8 _unk34[0x4];
    /* 0x38 */ s32 _38; // size of the buffer at 0x50 of a connection
    /* 0x3C */ s32 _3C; // size of the buffer at 0x44 of a connection
    /* 0x40 */ s32 _40; // Unk80349DE8Prefix, or a number of bytes
    /* 0x44 */ s32 _44; // number of bytes in front of each message
    /* 0x48 */ u8 _unk48[0x4];
};

// Connection of a socket.
// size: 0xA0
struct Unk80349DB8 {
    /* 0x00 */ u32 _00; // IP address of the other side
    /* 0x04 */ u16 _04; // port of the other side
    /* 0x08 */ Unk80349DE8 *_08;
    /* 0x0C */ Unk80349DB8State _0C;
    /* 0x10 */ BOOL _10; // whether this side started the connection
    /* 0x14 */ BOOL _14; // fn_8034D57C does nothing while it is set
    /* 0x18 */ Unk8034D060Result _18;
    /* 0x1C */ u8 _unk1C[0x8];
    /* 0x24 */ s32 _24; // number of functions of the connection that are running
    /* 0x28 */ Unk80349A8C _28;
    /* 0x38 */ void *_38;
    /* 0x3C */ u8 _unk3C[0x4];
    /* 0x40 */ Unk803231FC *_40;
    /* 0x44 */ Unk80348950 _44;
    /* 0x50 */ Unk80348950 _50; // messages of fn_8034C1C4
    /* 0x5C */ Unk80335EE8 *_5C;
    /* 0x60 */ Unk80335EE8 *_60; // Unk8034CE0C of each message in _50
    /* 0x64 */ u8 _unk64[0x2];
    /* 0x66 */ u16 _66; // next number that is expected from the other side
    /* 0x68 */ u8 _unk68[0x20];
    /* 0x88 */ u32 _88;  // time at which a message was last sent
    /* 0x8C */ u32 _8C;  // time at which UNK_8034C1C4_QUESTION_AND_ANSWER was last sent
    /* 0x90 */ BOOL _90; // whether a message of type UNK_8034C1C4_RECEIVED is due
    /* 0x94 */ u8 _unk94[0x4];
    /* 0x98 */ Unk80335EE8 *_98; // Unk80348F44Callback
    /* 0x9C */ Unk80335EE8 *_9C; // Unk80348F44Callback
};

// The library is C code.
extern "C" {
Unk80335EE8 *fn_80335DB8(s32 elementSize, s32 count, Unk80335DB8FreeCallback freeCallback);
void fn_80335E54(Unk80335EE8 *array);
s32 fn_80335EE8(const Unk80335EE8 *array);
void *fn_80335EF0(const Unk80335EE8 *array, s32 index);
void fn_80335F20(Unk80335EE8 *array, const void *element);
void fn_80336270(Unk80335EE8 *array, s32 index);
void fn_80336360(Unk80335EE8 *array, const void *element, s32 index);
void fn_80336418(Unk80335EE8 *array, Unk80336430CompareCallback compareCallback);
s32 fn_80336430(
    Unk80335EE8 *array, const void *element, Unk80336430CompareCallback compareCallback, s32 arg3, s32 arg4);
void fn_803365C8(Unk80335EE8 *array, Unk803365C8Callback callback, void *param);
void *fn_80336664(Unk80335EE8 *array, Unk80336664Callback callback, void *param);
Unk80336828 *fn_8033680C(s32 elementSize,
                         s32 bucketCount,
                         Unk80336828HashCallback hashCallback,
                         Unk80336430CompareCallback compareCallback,
                         Unk80335DB8FreeCallback freeCallback);
Unk80336828 *fn_80336828(s32 elementSize,
                         s32 bucketCount,
                         s32 bucketSize,
                         Unk80336828HashCallback hashCallback,
                         Unk80336430CompareCallback compareCallback,
                         Unk80335DB8FreeCallback freeCallback);
void fn_803368CC(Unk80336828 *table);
s32 fn_80336948(const Unk80336828 *table);
void fn_803369D0(Unk80336828 *table, const void *element);
BOOL fn_80336A78(Unk80336828 *table, const void *element);
void *fn_80336B1C(const Unk80336828 *table, const void *element);
void fn_80336BBC(Unk80336828 *table, Unk803365C8Callback callback, void *param);
void *fn_80336C28(Unk80336828 *table, Unk80336664Callback callback, void *param);
void fn_80336CA4(Unk80336CA4 *state);
void fn_80336CE4(Unk80336CA4 *state, const u8 *data, u32 size);
void fn_80336DD0(u8 *digest, Unk80336CA4 *state);
void fn_80336F54(u32 *state, const u8 *block);

s32 fn_80337BC4(s32 family, s32 type, s32 protocol);
s32 fn_80337BFC(s32 socket);
u32 fn_80337F70(const char *address);
s32 fn_80337C64(s32 socket, const SOSockAddrIn *address, s32 length);
s32 fn_80337F14(s32 socket, SOSockAddrIn *address, s32 *length);
SOHostEnt *fn_803380D8(const char *name);
void fn_80338FD0();
void fn_80338FD4();
u32 fn_80338FD8();
void *fn_80339314(u32 size);
void fn_80339338(void *block);

BOOL fn_80348834(const u8 *answer0, const u8 *answer1);
BOOL fn_803488F8(Unk80348950 *buffer, s32 size);
s32 fn_80348950(const Unk80348950 *buffer);
void fn_80348960(Unk80348950 *buffer, u8 value);
void fn_80348978(Unk80348950 *buffer, u16 value);
void fn_803489A4(Unk80348950 *buffer, const void *data, s32 length);
void fn_80348A30(Unk80348950 *buffer, s32 start, s32 length);
BOOL fn_80348A9C(Unk80349DE8 *socket);
BOOL fn_80348B30(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 time, void *message, s32 length);
BOOL fn_80348C18(Unk80349DB8 *connection, Unk8034D060Result result, void *message, s32 length);
BOOL fn_80348CF4(Unk80349DB8 *connection, void *message, s32 length, BOOL numbered);
BOOL fn_80348DCC(Unk80349DB8 *connection, s32 arg1);
BOOL fn_80348E88(Unk80349DB8 *connection, s32 time);
BOOL fn_80348F44(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered);
BOOL fn_8034904C(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered);
BOOL fn_80349154(Unk80349DE8 *socket,
                 Unk80349DB8 *connection,
                 u32 address,
                 u16 port,
                 BOOL noMessage,
                 const void *message,
                 s32 length,
                 BOOL sent);
BOOL fn_80349250(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 length, BOOL *handled);
Unk8034D060Result fn_8034931C(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port);
Unk8034D060Result fn_80349370(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port);
BOOL fn_80349498(Unk80349DB8 *connection, const Unk80349A8C *callbacks);
void fn_8034953C(Unk80349DB8 *connection, const void *message, s32 length);
BOOL fn_803495A4(Unk80349DB8 *connection, const void *message, s32 length);
void fn_80349848(Unk80349DB8 *connection, BOOL now);
void fn_803498F0(Unk80349DB8 *connection);
void fn_8034994C(Unk80349DB8 *connection);
Unk8034D060Result fn_803499F0(Unk80349DE8 **socket,
                              const char *ownAddress,
                              s32 sendBufferSize,
                              s32 receiveBufferSize,
                              Unk803499F0Callback callback);
void fn_803499F8(Unk80349DE8 *socket);
void fn_80349A3C(Unk80349DE8 *socket);
void fn_80349A88(Unk80349DE8 *socket, Unk80349A88Callback callback);
BOOL fn_80349A8C(Unk80349DB8 *connection, const Unk80349A8C *callbacks);
void fn_80349A90(Unk80349DB8 *connection, const void *message, s32 length);
Unk8034D060Result fn_80349C3C(Unk80349DB8 *connection, const void *message, s32 length, BOOL numbered);
BOOL fn_80349D38(Unk80349DB8 *connection);
void fn_80349D3C(Unk80349DB8 *connection);
void fn_80349D44(void *element, void *);
void fn_80349D50(Unk80349DE8 *socket);
void fn_80349D64(void *element, void *);
void fn_80349D70(Unk80349DE8 *socket);
Unk80349D84State fn_80349D84(const Unk80349DB8 *connection);
u32 fn_80349DB8(const Unk80349DB8 *connection);
u16 fn_80349DC0(const Unk80349DE8 *socket);
s32 fn_80349DC8(const Unk80349DB8 *connection);
s32 fn_80349DD8(const Unk80349DB8 *connection);
s32 fn_80349DE8(const Unk80349DE8 *socket);
void fn_80349DF0(Unk80349DE8 *socket, Unk80349DF0Callback callback);
void fn_80349DF8(Unk80349DB8 *connection, Unk803231FC *data);
Unk803231FC *fn_80349E00(const Unk80349DB8 *connection);
BOOL fn_80349E08(Unk80349DB8 *connection, u16 number);
BOOL fn_8034BF94(Unk80349DE8 *socket);
BOOL fn_8034C1C4(Unk80349DB8 *connection, s32 type, s32 length, BOOL *overflow);
BOOL fn_8034C558(Unk80349DB8 *connection, const char *question);
BOOL fn_8034C63C(Unk80349DB8 *connection);
BOOL fn_8034C704(Unk80349DB8 *connection, const void *message, s32 length);
BOOL fn_8034C7F8(Unk80349DB8 *connection);
BOOL fn_8034C8C0(Unk80349DB8 *connection);
BOOL fn_8034C988(Unk80349DB8 *connection, const void *message, s32 length);
BOOL fn_8034CAB4(Unk80349DB8 *connection);
BOOL fn_8034CB78(Unk80349DB8 *connection, u16 first, u16 last);
BOOL fn_8034CC6C(Unk80349DB8 *connection);
BOOL fn_8034CD54(Unk80349DB8 *connection);
BOOL fn_8034CE0C(Unk80349DB8 *connection, Unk8034CE0C *message);
BOOL fn_8034CEC8(Unk80349DB8 *connection, const void *message, s32 length, BOOL numbered);
s32 fn_8034CFB8(const void *element, s32 bucketCount);
int fn_8034CFD8(const void *element0, const void *element1);
void fn_8034D00C(void *element);
Unk80349DB8 *fn_8034D014(Unk80349DE8 *socket, u32 address, u16 port);
Unk8034D060Result fn_8034D060(Unk80349DE8 **socket,
                              const char *ownAddress,
                              s32 sendBufferSize,
                              s32 receiveBufferSize,
                              Unk803499F0Callback callback,
                              s32 prefix);
void fn_8034D29C(Unk80349DE8 *socket);
void fn_8034D300(Unk80349DE8 *socket, Unk80349A88Callback callback);
Unk8034D060Result fn_8034D308(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port);
void fn_8034D57C(Unk80349DB8 *connection);
BOOL fn_8034D648(Unk80349DE8 *socket, u32 address, u16 port, const void *message, s32 length);
BOOL fn_8034D864(void *element, void *param);
BOOL fn_8034D980(Unk80349DE8 *socket);
void fn_8034D9CC(Unk80349DE8 *socket);
const char *fn_8034DB4C(u32 address, u16 port, char *string);
BOOL fn_8034DC30(const char *string, u32 *address, u16 *port);
void fn_8034DDD4(const void **message, s32 *length);
void fn_8035D454(void *element);
}
