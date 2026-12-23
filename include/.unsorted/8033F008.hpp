#pragma once

#include <revolution/so/SOBasic.h>
#include <revolution/types.h>

struct Unk803231FC;
struct Unk80336828;
struct Unk8033DB54;
struct Unk80345578;
struct Unk80349DE8;
struct Unk80349DB8;

// Errors of fn_80337FA8 after which the data is sent or read later.
enum Unk80337FA8Error {
    UNK_80337FA8_6  = -6,
    UNK_80337FA8_26 = -26,
    UNK_80337FA8_76 = -76
};

// Result of the functions of a server connection.
enum Unk8033FC68Result {
    UNK_8033FC68_SUCCESS       = 0,
    UNK_8033FC68_OUT_OF_MEMORY = 1,
    UNK_8033FC68_2             = 2, // fn_8033F1A0 returns it when fn_803458D0 does not find the profile
    UNK_8033FC68_SOCKET_ERROR  = 3, // also for data that is not understood
    UNK_8033FC68_SERVER_ERROR  = 4  // the server refused the connection or sent an error
};

// Boolean of the library. The type is deduced from the code: the compiler drops `? TRUE : FALSE` after a condition, but
// `? :` between two enumerators gives the neg, or and srwi of the DOL.
enum Unk80345CC4Bool {
    UNK_80345CC4_FALSE = 0,
    UNK_80345CC4_TRUE  = 1
};

// Number stored with the text of an error. The server sends others after "\err\".
enum Unk80348408Error {
    UNK_80348408_UNEXPECTED_DATA = 0x1,
    UNK_80348408_SOCKET_ERROR    = 0x5,
    UNK_80348408_REFUSED         = 0x107,
    UNK_80348408_201             = 0x201 // the profile id is given to the callback
};

// State of a server connection.
enum Unk80341390State {
    UNK_80341390_CLOSED       = 0,
    UNK_80341390_CONNECTING   = 1,
    UNK_80341390_CONNECTED    = 2,
    UNK_80341390_LOGGED_IN    = 3, // "\logout\" is only sent in this state
    UNK_80341390_DISCONNECTED = 4
};

// What fn_80348138 finds about a socket that connects.
enum Unk80348138State {
    UNK_80348138_WAITING   = 0,
    UNK_80348138_CONNECTED = 3,
    UNK_80348138_FAILED    = 4
};

// What a request asks for.
enum Unk80343EDCType {
    UNK_80343EDC_LOGIN   = 0, // "\login\"
    UNK_80343EDC_NPR     = 1, // answered by "\npr\"
    UNK_80343EDC_PROFILE = 2, // "\getprofile\"
    UNK_80343EDC_SEARCH  = 3, // has its own socket
    UNK_80343EDC_RN      = 4, // answered by "\rn\"
    UNK_80343EDC_DPR     = 5  // answered by "\dpr\"
};

// What fn_8033FDF8 frees with the data of a call.
enum Unk8033FD28Type {
    UNK_8033FD28_NOTHING = 0,
    UNK_8033FD28_ERROR   = 1,  // Unk8033FC68. fn_80340000 makes these calls whatever the request
    UNK_8033FD28_2       = 2,  // member of Unk8033E4C0
    UNK_8033FD28_3       = 3,  // members of Unk80346F10
    UNK_8033FD28_4       = 4,  // member of Unk803471CC
    UNK_8033FD28_7       = 7,  // member of Unk8033FDF8. No code passes this type to fn_8033FD28
    UNK_8033FD28_8       = 8,  // member of Unk803476CC
    UNK_8033FD28_9       = 9,  // members of Unk803479D8
    UNK_8033FD28_11      = 11, // member of Unk8033E4C0
    UNK_8033FD28_12      = 12  // Unk8033E8C8: nothing, but fn_8033F1A0 is called
};

// State of a connection to a peer.
enum Unk80344F40State {
    UNK_80344F40_CREATED           = 100,
    UNK_80344F40_PROFILE_REQUESTED = 101,
    UNK_80344F40_OPEN              = 105
};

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

typedef void (*Unk8033CE74Callback)(Unk8033DB54 **connection, void *data, void *param);
typedef BOOL (*Unk80345BF0Callback)(Unk8033DB54 **connection, Unk80345578 *profile, void *param);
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

// Function to call, with its parameter.
// size: 0x8
struct Unk8033CE74 {
    /* 0x0 */ Unk8033CE74Callback _0;
    /* 0x4 */ void *_4;
};

// Text that is received or to be sent.
// size: 0x10
struct Unk8033F31C {
    /* 0x0 */ char *mData;
    /* 0x4 */ s32 mSize;
    /* 0x8 */ s32 mLength;
    /* 0xC */ s32 _C; // number of bytes at the start that were sent or read
};

// Data of a call of type UNK_8033FD28_2 or UNK_8033FD28_11.
// size: 0xC
struct Unk8033E4C0 {
    /* 0x0 */ s32 _0;
    /* 0x4 */ s32 _4;
    /* 0x8 */ char *_8;
};

// Data of a call of type UNK_8033FD28_12.
// size: 0x8
struct Unk8033E8C8 {
    /* 0x0 */ s32 _0; // profile id
    /* 0x4 */ s32 _4;
};

// State of a profile. fn_8033E350 allocates it.
// size: 0x18
struct Unk8033F178 {
    /* 0x00 */ s32 _00; // index
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ char *_08;
    /* 0x0C */ char *_0C;
    /* 0x10 */ u8 _unk10[0x8];
};

// Data of a call of type UNK_8033FD28_ERROR.
// size: 0x10
struct Unk8033FC68 {
    /* 0x0 */ Unk8033FC68Result _0;
    /* 0x4 */ s32 _4;             // number of the error
    /* 0x8 */ const char *_8;     // text of the error
    /* 0xC */ Unk80345CC4Bool _C; // whether the connection ends
};

// Call that waits for fn_80340000.
// size: 0x18
struct Unk8033FD28 {
    /* 0x00 */ Unk8033CE74 _00;
    /* 0x08 */ void *_08; // first parameter
    /* 0x0C */ Unk8033FD28Type _0C;
    /* 0x10 */ s32 _10;          // number of the request, or 0
    /* 0x14 */ Unk8033FD28 *_14; // next
};

// Data of a call of type UNK_8033FD28_7.
// size: >= 0x14
struct Unk8033FDF8 {
    /* 0x00 */ u8 _unk0[0x10];
    /* 0x10 */ void *_10;
};

// Answer to a request of type UNK_80343EDC_LOGIN.
// size: 0x20
struct Unk80340D04 {
    /* 0x00 */ Unk8033FC68Result _00;
    /* 0x04 */ s32 _04; // profile id
    /* 0x08 */ u8 _unk8[0x18];
};

// Answer to a request of type UNK_80343EDC_PROFILE.
// size: 0x204
struct Unk80343854 {
    /* 0x000 */ Unk8033FC68Result _000;
    /* 0x004 */ u8 _unk4[0x200];
};

// What "\pi\" gives about a profile.
// size: 0xF0
struct Unk80343A90 {
    /* 0x00 */ char *_00;
    /* 0x04 */ char *_04;
    /* 0x08 */ char *_08;
    /* 0x0C */ char *_0C;
    /* 0x10 */ char *_10;
    /* 0x14 */ char *_14;
    /* 0x18 */ u8 _unk18[0xB0];
    /* 0xC8 */ char *_C8;
    /* 0xCC */ u8 _unkCC[0x24];
};

// Request to the server.
// size: 0x24
struct Unk80343EDC {
    /* 0x00 */ Unk80343EDCType _00;
    /* 0x04 */ void *_04; // Unk80345EE4 for UNK_80343EDC_SEARCH
    /* 0x08 */ BOOL _08;  // whether fn_8033DEC8 waits for its end
    /* 0x0C */ Unk8033CE74 _0C;
    /* 0x14 */ s32 _14; // fn_80347BEC skips a search when it is 5
    /* 0x18 */ s32 _18; // number, sent and received after "\id\"
    /* 0x1C */ Unk8033FC68Result _1C;
    /* 0x20 */ Unk80343EDC *_20; // next
};

// Connection to a peer.
// size: 0x48
struct Unk80344F40 {
    /* 0x00 */ Unk80344F40State _00;
    /* 0x04 */ BOOL _04; // whether this side started it
    /* 0x08 */ s32 _08;  // socket
    /* 0x0C */ s32 _0C;  // profile id
    /* 0x10 */ s64 _10;  // time in seconds at which fn_80344C7C gives it up
    /* 0x18 */ u8 _unk18[0x4];
    /* 0x1C */ Unk8033F31C _1C;  // received
    /* 0x2C */ Unk8033F31C _2C;  // to be sent
    /* 0x3C */ Unk80335EE8 *_3C; // Unk80345290 to be sent after _2C
    /* 0x40 */ Unk80344F40 *_40; // next
    /* 0x44 */ u8 _unk44[0x4];
};

// Message to a peer.
// size: 0x18
struct Unk80345290 {
    /* 0x00 */ Unk8033F31C _00;
    /* 0x10 */ s32 _10; // type, the number after "\m\"
    /* 0x14 */ s32 _14; // position of the text after the header
};

// Profile in the table of a server connection.
// size: 0x1C
struct Unk80345578 {
    /* 0x00 */ s32 _00; // profile id
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ Unk8033F178 *_08;
    /* 0x0C */ Unk80343A90 *_0C;
    /* 0x10 */ char *_10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ char *_18; // sent after "\sig\"
};

// Answer to a request of type UNK_80343EDC_NPR or UNK_80343EDC_DPR.
// size: 0x8
struct Unk80345674 {
    /* 0x0 */ Unk8033FC68Result _0;
    /* 0x4 */ s32 _4; // profile id
};

// What fn_80345ABC looks for.
// size: 0x10
struct Unk80345ABC {
    /* 0x0 */ const char *_0;
    /* 0x4 */ const char *_4;
    /* 0x8 */ Unk80345578 **_8; // receives the profile
    /* 0xC */ BOOL _C;          // whether it was found
};

// Parameter of fn_80345BD0.
// size: 0xC
struct Unk80345BD0 {
    /* 0x0 */ Unk8033DB54 **_0;
    /* 0x4 */ Unk80345BF0Callback _4;
    /* 0x8 */ void *_8;
};

// What fn_80345C38 looks for.
// size: 0x8
struct Unk80345C38 {
    /* 0x0 */ s32 _0;          // index of the state of the profile
    /* 0x4 */ Unk80345578 *_4; // receives the profile
};

// Data of a request of type UNK_80343EDC_SEARCH.
// size: 0x14C
struct Unk80345EE4 {
    /* 0x000 */ s32 _000;
    /* 0x004 */ s32 _004; // socket
    /* 0x008 */ Unk8033F31C _008;
    /* 0x018 */ Unk8033F31C _018;
    /* 0x028 */ u8 _unk28[0x118];
    /* 0x140 */ BOOL _140; // set while fn_80347BEC handles it
    /* 0x144 */ BOOL _144; // to be freed by fn_80347BEC
    /* 0x148 */ u8 _unk148[0x4];
};

// Data of a call of type UNK_8033FD28_3. fn_80346260 allocates it, like the next three.
// size: 0x44
struct Unk80346F10 {
    /* 0x00 */ u8 _unk0[0x38];
    /* 0x38 */ s32 _38; // length of the two arrays
    /* 0x3C */ char **_3C;
    /* 0x40 */ char **_40;
};

// Data of a call of type UNK_8033FD28_4, also the answer to a request of type UNK_80343EDC_SEARCH that failed.
// size: 0x10
struct Unk803471CC {
    /* 0x0 */ Unk8033FC68Result _0;
    /* 0x4 */ u8 _unk4[0x8];
    /* 0xC */ void *_C;
};

// Data of a call of type UNK_8033FD28_8.
// size: 0xC
struct Unk803476CC {
    /* 0x0 */ u8 _unk0[0x8];
    /* 0x8 */ void *_8;
};

// Data of a call of type UNK_8033FD28_9.
// size: 0xC
struct Unk803479D8 {
    /* 0x0 */ u8 _unk0[0x4];
    /* 0x4 */ s32 _4; // length of the array
    /* 0x8 */ char **_8;
};

// The three numbers after "\xfer\".
// size: 0xC
struct Unk80347D3C {
    /* 0x0 */ s32 _0;
    /* 0x4 */ u32 _4;
    /* 0x8 */ u32 _8;
};

// Answer to a request of type UNK_80343EDC_RN.
// size: 0x4
struct Unk80347E24 {
    /* 0x0 */ Unk8033FC68Result _0;
};

// Connection to the server. fn_8033DB54 allocates it.
// size: 0x4A8
struct Unk8033DB54 {
    /* 0x000 */ char _000[0x100]; // text of the last error
    /* 0x100 */ u8 _unk100[0x4];
    /* 0x104 */ BOOL _104; // whether fn_80341430 keeps the Unk8033F178 of the profiles
    /* 0x108 */ u8 _unk108[0x90];
    /* 0x198 */ s32 _198; // sent after "\sesskey\"
    /* 0x19C */ s32 _19C;
    /* 0x1A0 */ s32 _1A0; // profile id, sent after "\pid\" to a peer
    /* 0x1A4 */ u8 _unk1A4[0x4];
    /* 0x1A8 */ Unk8033CE74 _1A8[9]; // set by fn_8033CE74. fn_8033FC68 calls the first
    /* 0x1F0 */ s32 _1F0;            // socket
    /* 0x1F4 */ Unk80341390State _1F4;
    /* 0x1F8 */ Unk8033F31C _1F8; // received
    /* 0x208 */ char *_208;       // answer that fn_8033DEC8 reads
    /* 0x20C */ s32 _20C;         // size of _208
    /* 0x210 */ Unk8033F31C _210; // to be sent
    /* 0x220 */ s32 _220;         // socket on which peers connect
    /* 0x224 */ s32 _224;         // port of _220
    /* 0x228 */ s32 _228;         // number of the next request
    /* 0x22C */ s32 _22C;         // number of requests of type UNK_80343EDC_SEARCH
    /* 0x230 */ u8 _unk230[0x204];
    /* 0x434 */ s32 _434;  // number of the last error
    /* 0x438 */ BOOL _438; // whether fn_8033E1AC ends the connection
    /* 0x43C */ u8 _unk43C[0x4];
    /* 0x440 */ Unk80343EDC *_440; // requests
    /* 0x444 */ Unk80336828 *_444; // profiles by profile id
    /* 0x448 */ s32 _448;          // number of profiles
    /* 0x44C */ s32 _44C;          // number of profiles with an Unk8033F178
    /* 0x450 */ Unk80344F40 *_450; // connections to peers
    /* 0x454 */ Unk8033FD28 *_454; // first call that waits
    /* 0x458 */ Unk8033FD28 *_458; // last call that waits
    /* 0x45C */ Unk8033F31C _45C;  // written by fn_80342440
    /* 0x46C */ Unk8033F31C _46C;  // written by fn_80342440
    /* 0x47C */ u8 _unk47C[0x2C];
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
s32 fn_80337C30(s32 socket, s32 how);
s32 fn_80337C64(s32 socket, const SOSockAddrIn *address, s32 length);
s32 fn_80337DD0(s32 socket, void *data, s32 length, s32 flags);
s32 fn_80337E60(s32 socket, const void *data, s32 length, s32 flags);
s32 fn_80337F14(s32 socket, SOSockAddrIn *address, s32 *length);
u32 fn_80337F70(const char *address);
SOHostEnt *fn_803380D8(const char *name);
s64 fn_80338B08(s64 *time);
void fn_80338FD0();
void fn_80338FD4();
u32 fn_80338FD8();
void fn_80339060(u32 seed);
s32 fn_80339078(s32 low, s32 high);
void fn_803390EC(const char *source, char *destination, s32 length, s32 alphabet);
void *fn_80339314(u32 size);
void *fn_80339324(void *block, u32 size);
void fn_80339338(void *block);
BOOL fn_8033F178(Unk8033DB54 **, Unk80345578 *profile, void *index);
Unk8033FC68Result fn_8033F1A0(Unk8033DB54 **connection, s32 profileId, BOOL send);
Unk8033FC68Result fn_8033F31C(Unk8033DB54 **connection, Unk8033F31C *buffer, char value);
Unk8033FC68Result fn_8033F3C4(Unk8033DB54 **connection, Unk8033F31C *buffer, const char *source, int sourceLength);
Unk8033FC68Result fn_8033F4A0(Unk8033DB54 **connection, Unk8033F31C *buffer, const char *string);
Unk8033FC68Result fn_8033F4FC(Unk8033DB54 **connection, Unk8033F31C *buffer, s32 value);
Unk8033FC68Result fn_8033F55C(
    Unk8033DB54 **connection, s32 socket, const char *data, s32 length, BOOL *closed, s32 *sent, const char *kind);
Unk8033FC68Result fn_8033F660(Unk8033DB54 **connection, Unk80344F40 *peer, char value);
Unk8033FC68Result fn_8033F70C(Unk8033DB54 **connection, Unk80344F40 *peer, const char *data, s32 length);
Unk8033FC68Result fn_8033F7F8(Unk8033DB54 **connection, Unk80344F40 *peer, const char *string);
Unk8033FC68Result
fn_8033F854(Unk8033DB54 **connection, s32 socket, Unk8033F31C *buffer, s32 *received, BOOL *closed, const char *);
Unk8033FC68Result
fn_8033F994(Unk8033DB54 **connection, s32 socket, Unk8033F31C *buffer, BOOL *closed, BOOL remove, const char *kind);
Unk8033FC68Result fn_8033FA94(Unk8033DB54 **, Unk8033F31C *buffer, char **message, s32 *type, s32 *length);
Unk8033FC68Result fn_8033FBE8(Unk8033DB54 **, Unk8033F31C *buffer);
void fn_8033FC68(Unk8033DB54 **connection, Unk8033FC68Result result, Unk80345CC4Bool fatal);
Unk8033FC68Result fn_8033FD28(
    Unk8033DB54 **connection, Unk8033CE74 callback, void *callData, const Unk80343EDC *request, Unk8033FD28Type type);
void fn_8033FDF8(Unk8033DB54 **connection, Unk8033FD28 *call);
Unk8033FC68Result fn_80340D04(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
Unk8033FC68Result fn_80341390(Unk8033DB54 **connection);
BOOL fn_80341430(Unk8033DB54 **connection, Unk80345578 *profile, void *);
void fn_80341520(Unk8033DB54 **connection, BOOL tell);
Unk8033FC68Result fn_80341A6C(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
Unk8033FC68Result fn_80343790(Unk8033DB54 **connection, s32 profileId, s32 id);
void fn_80343A90(Unk80345578 *profile);
Unk8033FC68Result fn_80343B64(Unk8033DB54 **connection, const Unk80343EDC *request);
Unk8033FC68Result fn_80343EDC(Unk8033DB54 **connection,
                              Unk80343EDCType type,
                              void *requestData,
                              Unk80343EDC **request,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param);
void fn_80343FBC(Unk8033DB54 **connection, Unk80343EDC *request);
void fn_8034405C(Unk8033DB54 **connection, Unk80343EDC *request);
BOOL fn_803440A8(Unk8033DB54 **connection, Unk80343EDC **request, s32 id);
BOOL fn_803440F8(Unk8033DB54 **connection);
Unk8033FC68Result fn_80344138(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
void fn_80344AEC(Unk8033DB54 **, Unk80344F40 *peer);
Unk80344F40 *fn_80344ED0(Unk8033DB54 **connection, s32 profileId);
void fn_80344F08(void *element);
Unk80344F40 *fn_80344F40(Unk8033DB54 **connection, s32 profileId, BOOL here);
Unk8033FC68Result fn_80345010(Unk8033DB54 **connection, Unk80344F40 *peer);
Unk8033FC68Result fn_80345290(Unk8033DB54 **connection, Unk80344F40 *peer, s32 type, const char *text);
Unk8033FC68Result fn_803453EC(Unk8033DB54 **connection, Unk80344F40 *peer, s32 type, const Unk80347D3C *transfer);
Unk8033FC68Result fn_80345454(Unk8033DB54 **connection, Unk80344F40 *peer, const char *text, s32 length);
s32 fn_80345554(const void *element, s32 bucketCount);
int fn_80345568(const void *element0, const void *element1);
void fn_80345578(void *element);
BOOL fn_8034560C(Unk8033DB54 **connection);
Unk8033FC68Result fn_80345674(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
BOOL fn_803458D0(Unk8033DB54 **connection, s32 profileId, Unk80345578 **profile);
Unk8033FC68Result fn_80345924(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
void fn_80345A64(Unk8033DB54 **connection, s32 profileId);
void fn_80345AB0(Unk8033DB54 **connection, Unk80345578 *profile);
BOOL fn_80345ABC(Unk8033DB54 **, Unk80345578 *profile, void *param);
BOOL fn_80345BD0(void *element, void *param);
BOOL fn_80345BF0(Unk8033DB54 **connection, Unk80345BF0Callback callback, void *param);
BOOL fn_80345C38(Unk8033DB54 **, Unk80345578 *profile, void *param);
Unk80345CC4Bool fn_80345CC4(const Unk80345578 *profile);
Unk8033FC68Result fn_80345EE4(Unk8033DB54 **connection, Unk80345EE4 **search, s32 type);
Unk8033FC68Result fn_80346260(Unk8033DB54 **connection, Unk80343EDC *request);
Unk8033FC68Result fn_80347BEC(Unk8033DB54 **connection);
void fn_80347D3C(Unk8033DB54 **connection, Unk80344F40 *peer, s32, const char *text, const char *, s32);
Unk8033FC68Result fn_80347E24(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
void fn_80347F50(char *destination, const char *source, s32 size);
BOOL fn_80347F94(Unk8033DB54 **connection, const char *text, BOOL report);
BOOL fn_8034808C(const char *text, const char *key, char *value, s32 size);
Unk8033FC68Result fn_80348138(Unk8033DB54 **connection, s32 socket, Unk80348138State *state);
void fn_80348408(Unk8033DB54 **connection, s32 errorCode, const char *text);
void fn_80348458(Unk8033DB54 **connection, const char *text);
void fn_80348494(const char *source, char *destination);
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
