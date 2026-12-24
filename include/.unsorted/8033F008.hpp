#pragma once

#include <cstdio>
#include <revolution/so/SOBasic.h>
#include <revolution/types.h>

struct Unk803231FC;
struct Unk80336828;
struct Unk8033DB54;
struct Unk80345578;
struct Unk80349DE8;
struct Unk80349DB8;
struct Unk8034E5C0;
struct Unk8034E6D4;
struct Unk8034E714;
struct Unk80350C2C;
struct Unk80351284;
struct Unk8035A8F4;
struct Unk8035CC1C;
struct Unk8035D660;
struct Unk8035E8B0;
struct Unk8035F028;

// Errors of fn_80337FA8. After the first three, the data is sent or read later.
enum Unk80337FA8Error {
    UNK_80337FA8_6  = -6,
    UNK_80337FA8_26 = -26,
    UNK_80337FA8_76 = -76,
    UNK_80337FA8_56 = -56 // the connection is closed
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
    UNK_80341390_DISCONNECTED = 4,
    UNK_80341390_5            = 5 // fn_8033DEC8 does not report that the server closed the connection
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
    UNK_80344F40_OPEN              = 105,
    UNK_80344F40_CLOSED            = 106
};

// Result of the functions that open a socket, start a connection or send a message.
enum Unk8034D060Result {
    UNK_8034D060_SUCCESS       = 0,
    UNK_8034D060_OUT_OF_MEMORY = 1,
    UNK_8034D060_REFUSED       = 2, // the other side ended it, or fn_8034BC4C closed it, before it was open
    UNK_8034D060_SOCKET_ERROR  = 3,
    UNK_8034D060_BAD_ADDRESS   = 4, // fn_8034DC30 cannot read the address, or fn_80349A94 does not accept it
    UNK_8034D060_EXISTS        = 5, // fn_8034D308 finds a connection to the same address and port
    UNK_8034D060_NO_ANSWER     = 6, // time limit, or closed by fn_8034BC4C or fn_8034BE64
    UNK_8034D060_BAD_MESSAGE   = 7, // a message that cannot be right in this state
    UNK_8034D060_NOT_OPEN      = 8, // the state is not UNK_80349DB8_OPEN
    UNK_8034D060_BAD_LENGTH    = 9, // the length in front of the message is not its own
    UNK_8034D060_SEND_FAILED   = 10
};

// Why the connection is closed, for the function at 0x30.
enum Unk80348DCCReason {
    UNK_80348DCC_OWN_END     = 0, // this side ended it
    UNK_80348DCC_OTHER_END   = 1, // the other side ended it, or fn_8034BC4C or fn_8034BE64 closed it
    UNK_80348DCC_BAD_MESSAGE = 2, // a message that cannot be right
    UNK_80348DCC_NO_SPACE    = 4  // no space for a message in a buffer
};

// What each message of a socket starts with. fn_8034D060 takes any other value as a number of bytes.
enum Unk80349DE8Prefix {
    UNK_80349DE8_LENGTH_IN_FRONT = 2, // length of the rest of the message, as a u16
    UNK_80349DE8_NO_ADDRESS      = 3  // nothing in front, and the socket is not bound to an address
};

// State of a connection.
enum Unk80349DB8State {
    UNK_80349DB8_STARTED_HERE    = 0,
    UNK_80349DB8_ANSWER_SENT     = 1, // a message of type UNK_8034C1C4_ANSWER was sent
    UNK_80349DB8_STARTED_BY_PEER = 2,
    UNK_80349DB8_QUESTION_SENT   = 3, // a message of type UNK_8034C1C4_QUESTION_AND_ANSWER was sent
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
    UNK_8034C1C4_ANSWER              = 3, // with the data at 0x38 of the connection
    UNK_8034C1C4_ACCEPT              = 4,
    UNK_8034C1C4_REFUSE              = 5,
    UNK_8034C1C4_END                 = 6,
    UNK_8034C1C4_EMPTY               = 7,   // sent when nothing was sent for 30 seconds
    UNK_8034C1C4_NUMBERED_COUNT      = 8,   // the types before this one carry a number, see fn_8034B7F0
    UNK_8034C1C4_RECEIVED            = 100, // the next number that is expected
    UNK_8034C1C4_MISSING             = 101, // the number of a message to send again, or the first and the last
    UNK_8034C1C4_TIME                = 102, // "time" and the value of fn_80338FD8
    UNK_8034C1C4_TIME_BACK           = 103, // the same message, sent back
    UNK_8034C1C4_NO_CONNECTION       = 104
};

// Result of the functions that start to report a server.
enum Unk8034DE38Result {
    UNK_8034DE38_SUCCESS      = 0,
    UNK_8034DE38_NO_SOCKET    = 1,
    UNK_8034DE38_SOCKET_ERROR = 2, // the socket cannot be bound to a port, or its port cannot be read
    UNK_8034DE38_NO_HOST      = 3  // the address of the master server is not found
};

// Whose keys fn_8034EEB4 sends. For the last two, the callback at 0x98 returns a number of elements, and the callback
// of the values gets the index of one.
enum Unk8034EEB4Type {
    UNK_8034EEB4_SERVER    = 0, // callback at 0x88
    UNK_8034EEB4_INDEXED_1 = 1, // callback at 0x8C
    UNK_8034EEB4_INDEXED_2 = 2, // callback at 0x90
    UNK_8034EEB4_COUNT     = 3
};

// Bits of the byte after the keys in a packet of fn_8034F518.
enum Unk8034F518Flag {
    UNK_8034F518_SPLIT = 0x1 // fn_8034F1C8 cuts the answer into several packets
};

// What fn_8035008C reports.
enum Unk8035008CType {
    UNK_8035008C_AGAIN  = 0, // every 60 seconds
    UNK_8035008C_CHANGE = 1,
    UNK_8035008C_END    = 2,
    UNK_8035008C_START  = 3 // repeated until the master server answers
};

// Result of the callbacks of Unk80350C2C.
enum Unk80350C2CResult {
    UNK_80350C2C_SUCCESS  = 1,
    UNK_80350C2C_NO_SPACE = 2, // the destination is too small
    UNK_80350C2C_FAILED   = 3
};

// First byte of what is sent on an encrypted connection.
enum Unk80352998Type {
    UNK_80352998_ENCRYPTED = 0x14, // what follows is encrypted
    UNK_80352998_SKIPPED   = 0x15,
    UNK_80352998_SETUP     = 0x16, // handled by fn_80352BB0
    UNK_80352998_DATA      = 0x17
};

// Result of fn_80351444.
enum Unk80351444Result {
    UNK_80351444_DATA    = 0,
    UNK_80351444_NOTHING = 1,
    UNK_80351444_CLOSED  = 2,
    UNK_80351444_FAILED  = 3
};

// Result of the functions that send data.
enum Unk80351638Result {
    UNK_80351638_FAILED = 0,
    UNK_80351638_SENT   = 1,
    UNK_80351638_LATER  = 2, // some of the data waits to be sent
    UNK_80351638_3      = 3  // only from fn_803556F0, when 0x17C of the request is set
};

// Result of an http request.
enum Unk80353C6CResult {
    UNK_80353C6C_SUCCESS       = 0,
    UNK_80353C6C_OUT_OF_MEMORY = 1,
    UNK_80353C6C_BUFFER_FULL   = 2, // the buffer cannot grow
    UNK_80353C6C_BAD_ADDRESS   = 3,
    UNK_80353C6C_NO_HOST       = 4,
    UNK_80353C6C_SOCKET_ERROR  = 5,
    UNK_80353C6C_NOT_CONNECTED = 6,
    UNK_80353C6C_BAD_ANSWER    = 7,
    UNK_80353C6C_4XX           = 8, // status 400 to 499, except the next three
    UNK_80353C6C_401           = 9,
    UNK_80353C6C_403           = 10,
    UNK_80353C6C_404           = 11, // also for 410, and for an answer 3xx after more than 10 redirections
    UNK_80353C6C_5XX           = 12,
    UNK_80353C6C_13            = 13, // data came for a request of kind UNK_803567B0_1
    UNK_80353C6C_FILE_ERROR    = 14, // a file to send cannot be read
    UNK_80353C6C_INCOMPLETE    = 15, // the connection was closed before the end of the data
    UNK_80353C6C_TOO_LONG      = 16, // the number in "Content-Length:" is not below 2147483647
    UNK_80353C6C_ENCRYPTION    = 17,
    UNK_80353C6C_18            = 18 // the request ends once there is nothing left to read
};

// State of an http request. fn_80353D2C calls one function for each of them.
enum Unk80353D2CState {
    UNK_80353D2C_START         = 0,
    UNK_80353D2C_FIND_HOST     = 1,
    UNK_80353D2C_WAIT_HOST     = 2, // a thread looks for the address of the host
    UNK_80353D2C_CONNECT       = 3,
    UNK_80353D2C_ENCRYPT       = 4, // only when the connection is encrypted
    UNK_80353D2C_SEND          = 5,
    UNK_80353D2C_SEND_ELEMENTS = 6,
    UNK_80353D2C_WAIT_ANSWER   = 7,
    UNK_80353D2C_STATUS        = 8, // waits for the first line of the answer
    UNK_80353D2C_HEADERS       = 9,
    UNK_80353D2C_DATA          = 10
};

// Type of an element that is sent with an http request.
enum Unk803542DCType {
    UNK_803542DC_TEXT   = 0,
    UNK_803542DC_FILE   = 1,
    UNK_803542DC_2      = 2,
    UNK_803542DC_BUFFER = 3 // Unk8033CDDC
};

// What is done with the data that an http request receives.
enum Unk803567B0Kind {
    UNK_803567B0_KEEP = 0, // kept in the buffer at 0xE4
    UNK_803567B0_1    = 1, // any data is an error
    UNK_803567B0_GIVE = 2  // only given to the callback at 0x40
};

// How a server is asked for its keys.
enum Unk8035CC1CKind {
    UNK_8035CC1C_TEXT   = 0, // with "\basic\\info\" or "\status\"
    UNK_8035CC1C_BINARY = 1  // with bytes that start with 0xFE and 0xFD
};

// What the function at 0x44 of a Unk8035CC1C is called for.
enum Unk8035CC1CEvent {
    UNK_8035CC1C_ANSWER    = 0,
    UNK_8035CC1C_NO_ANSWER = 1,
    UNK_8035CC1C_END       = 2, // no server is left to ask
    UNK_8035CC1C_NUMBER    = 3  // the number that UNK_8035D660_NUMBER_FIRST stands for came
};

// What fn_8035CD38 asks a server for.
enum Unk8035CD38Type {
    UNK_8035CD38_SOME_KEYS = 0,
    UNK_8035CD38_ALL_KEYS  = 1,
    UNK_8035CD38_NOTHING   = 2 // fn_8035C99C sends no packet for it
};

// Bits at 0x14 of a server.
enum Unk8035D660State {
    UNK_8035D660_SOME_KEYS     = 0x01, // some keys are known
    UNK_8035D660_ALL_KEYS      = 0x02, // all keys are known
    UNK_8035D660_ASK_SOME_KEYS = 0x04, // UNK_8035CD38_SOME_KEYS
    UNK_8035D660_ASK_ALL_KEYS  = 0x08, // UNK_8035CD38_ALL_KEYS
    UNK_8035D660_NO_ANSWER     = 0x10, // fn_8035D1E8 sets it, but at 0x15
    UNK_8035D660_ASK_NOTHING   = 0x20, // UNK_8035CD38_NOTHING
    UNK_8035D660_ANSWERED      = 0x40, // the server itself sent the keys
    UNK_8035D660_NUMBER_FIRST  = 0x80, // the server is first asked for the number at 0x20
    UNK_8035D660_ASK           = UNK_8035D660_ASK_SOME_KEYS | UNK_8035D660_ASK_ALL_KEYS,
    UNK_8035D660_ANY_ASK       = UNK_8035D660_ASK | UNK_8035D660_ASK_NOTHING,
    UNK_8035D660_KEYS          = UNK_8035D660_SOME_KEYS | UNK_8035D660_ALL_KEYS
};

// Bits at 0x15 of a server: the first byte of the server in the list, which tells fn_803605F0 what follows.
enum Unk803605F0Flag {
    UNK_803605F0_1               = 0x01, // without it, fn_8035E084 calls fn_8035CD38 with UNK_8035CD38_NOTHING
    UNK_803605F0_PRIVATE_ADDRESS = 0x02,
    UNK_803605F0_ADDRESS_10      = 0x08, // address at 0x10 of the server
    UNK_803605F0_PORT            = 0x10,
    UNK_803605F0_PRIVATE_PORT    = 0x20,
    UNK_803605F0_SOME_KEYS       = 0x40, // value of each key of Unk8035F028::_008
    UNK_803605F0_ALL_KEYS        = 0x80  // names and values
};

// What the function of fn_8035E3B8 is called for.
enum Unk8035E3B8Event {
    UNK_8035E3B8_ADDED   = 0,
    UNK_8035E3B8_KEYS    = 1, // keys of the server came
    UNK_8035E3B8_NO_KEYS = 2, // no keys came
    UNK_8035E3B8_REMOVED = 3,
    UNK_8035E3B8_END     = 4, // the list is complete and no server is left to ask
    UNK_8035E3B8_ERROR   = 5, // 0x6B0 of the list is the text of the error
    UNK_8035E3B8_NUMBER  = 6
};

// Bits of the options of fn_8035E4DC.
enum Unk8035E4DCOption {
    UNK_8035E4DC_LIMIT = 0x80 // fn_8035F880 sends the limit
};

// What fn_8035E86C returns.
enum Unk8035E86CState {
    UNK_8035E86C_CLOSED  = 0,
    UNK_8035E86C_LIST    = 1, // the list is read
    UNK_8035E86C_SERVERS = 2, // servers are asked for their keys
    UNK_8035E86C_OPEN    = 3
};

// Type of a message of type UNK_80352998_SETUP, the byte after the header.
enum Unk80352BB0Type {
    UNK_80352BB0_ANSWER           = 2,  // answer to the first message
    UNK_80352BB0_KEY              = 11, // list. The first element holds the public key of the other side
    UNK_80352BB0_LAST             = 14, // the other side waits for UNK_80352BB0_ENCRYPTED_NUMBER
    UNK_80352BB0_ENCRYPTED_NUMBER = 16, // _6A4 of the state, encrypted with the public key
    UNK_80352BB0_HASHES           = 20  // two hashes of all the messages
};

// What fn_80356894 reads next in an answer with "Transfer-Encoding: chunked".
enum Unk80356894State {
    UNK_80356894_SIZE     = 0, // line with the size of a part
    UNK_80356894_DATA     = 1, // data of the part
    UNK_80356894_DATA_END = 2, // end of the line after the data
    UNK_80356894_END      = 3  // a size of 0 came
};

// Type of the value of an Unk803571CC.
enum Unk803571CCType {
    UNK_803571CC_INTEGER = 0,
    UNK_803571CC_FLOAT   = 1,
    UNK_803571CC_STRING  = 2
};

// Type of an Unk80359C10, from the text that starts the answer.
enum Unk80359C10Type {
    UNK_80359C10_PAUTHR  = 0,
    UNK_80359C10_GETPDR  = 1,
    UNK_80359C10_SETPDR  = 2,
    UNK_80359C10_GETPIDR = 3
};

// Type of a message that fn_8035A5CC reads.
enum Unk8035A5CCType {
    UNK_8035A5CC_ANSWER  = 2,
    UNK_8035A5CC_ADDRESS = 11 // an IP address and a port
};

// What fn_8035A8F4 finds in the received addresses. "No answer" is said of the messages of type UNK_8035A5CC_ANSWER
// with the numbers 2 and 3.
enum Unk8035A8F4Kind {
    UNK_8035A8F4_OWN_ADDRESS           = 0, // the first received address is the own address
    UNK_8035A8F4_OWN_ADDRESS_NO_ANSWER = 1, // the same, but at least one of the two answers did not come
    UNK_8035A8F4_SAME_PORT             = 2, // the second and the third received port are the same
    UNK_8035A8F4_SAME_PORT_NO_ANSWER_2 = 3,
    UNK_8035A8F4_SAME_PORT_NO_ANSWER_3 = 4,
    UNK_8035A8F4_OTHER_PORT            = 5, // the second and the third received port are different
    UNK_8035A8F4_UNKNOWN               = 6
};

// Which answers came, only for UNK_8035A8F4_OTHER_PORT.
enum Unk8035A8F4Answers {
    UNK_8035A8F4_ANSWERS_2_AND_3 = 0,
    UNK_8035A8F4_NO_ANSWER       = 1,
    UNK_8035A8F4_ANSWER_3        = 2,
    UNK_8035A8F4_ANSWER_2        = 3,
    UNK_8035A8F4_ANSWERS_UNUSED  = 4
};

// What fn_8035A8F4 finds in the first three received ports.
enum Unk8035A8F4Ports {
    UNK_8035A8F4_PORTS_UNKNOWN       = 0,
    UNK_8035A8F4_PORTS_OWN           = 1, // each is the own port
    UNK_8035A8F4_PORTS_SAME          = 2, // all are the same
    UNK_8035A8F4_PORTS_NEXT          = 3, // the third is the second plus 1
    UNK_8035A8F4_PORTS_OWN_THEN_NEXT = 4  // the same, and the first is the own port
};

// State of an Unk8035B548. The comments tell what fn_8035B5F4 does when the time at 0x2C is over. 0x24 is the number of
// tries, and 0x28 the largest one.
enum Unk8035B548State {
    UNK_8035B548_0   = 0, // calls fn_8035AE78 again, and ends it after the last try
    UNK_8035B548_1   = 1, // ends it
    UNK_8035B548_2   = 2, // sends a message of type 7 again; after the last try, one of type 13, for UNK_8035B548_5
    UNK_8035B548_3   = 3, // if 0x4 is -1, sends a message of type 13, for UNK_8035B548_5
    UNK_8035B548_END = 4, // removes it from lbl_80640410, without waiting for the time
    UNK_8035B548_5   = 5, // sends a message of type 13 again, and ends it after the last try
    UNK_8035B548_6   = 6  // nothing. fn_8035C138 stores it for a message of type 14, then UNK_8035B548_END
};

// How fn_8035E948 compares the values of two servers.
enum Unk8035ED94Type {
    UNK_8035ED94_INTEGER                 = 0,
    UNK_8035ED94_FLOAT                   = 1,
    UNK_8035ED94_STRING                  = 2,
    UNK_8035ED94_STRING_CASE_INSENSITIVE = 3
};

// State of a list of servers.
enum Unk8035F028State {
    UNK_8035F028_LOCAL  = 0, // servers of the local network are searched
    UNK_8035F028_CLOSED = 1,
    UNK_8035F028_OPEN   = 2, // the list is complete and the connection is kept
    UNK_8035F028_LIST   = 3  // the list is read
};

// Bits at 0x7D0 of a list of servers.
enum Unk8035F028Flag {
    UNK_8035F028_NUMBER_FIRST = 0x80 // UNK_8035D660_NUMBER_FIRST for each server
};

// What the function at 0x488 of a list of servers is called for.
enum Unk8035F028Event {
    UNK_8035F028_ADDED        = 0,
    UNK_8035F028_UPDATED      = 1,
    UNK_8035F028_REMOVED      = 2,
    UNK_8035F028_END          = 3,
    UNK_8035F028_DISCONNECTED = 4,
    UNK_8035F028_ERROR        = 5, // 0x6B0 of the list is the text of the error
    UNK_8035F028_OWN_ADDRESS  = 6, // 0x6A4 of the list is set
    UNK_8035F028_7            = 7  // fn_8035E084 takes it, but no code passes it
};

// Result of the functions of a list of servers.
enum Unk8035F028Result {
    UNK_8035F028_SUCCESS           = 0,
    UNK_8035F028_NO_SOCKET         = 1,
    UNK_8035F028_NO_HOST           = 2, // fn_803380D8 does not find the host
    UNK_8035F028_CONNECTION_FAILED = 3,
    UNK_8035F028_BAD_DATA          = 4,
    UNK_8035F028_OUT_OF_MEMORY     = 5,
    UNK_8035F028_TOO_LONG          = 6 // a parameter of fn_8035F880 has more than 256 characters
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
typedef void (*Unk80348DCCCallback)(Unk80349DB8 *connection, s32 reason); // Unk80348DCCReason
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
typedef void (*Unk8034DE38KeyCallback)(s32 key, Unk8034E714 *text, void *param);
typedef void (*Unk8034DE38IndexedKeyCallback)(s32 key, s32 index, Unk8034E714 *text, void *param);
typedef void (*Unk8034DE38KeyListCallback)(Unk8034EEB4Type type, Unk8034E6D4 *keys, void *param);
typedef s32 (*Unk8034DE38CountCallback)(Unk8034EEB4Type type, void *param);
typedef void (*Unk8034DE38ErrorCallback)(s32 error, const char *text, void *param);
typedef void (*Unk8034DE38DataCallback)(char *data, s32 length, const SOSockAddrIn *address);
typedef void (*Unk8034E2A4Callback)(s32 cookie, void *param);
typedef void (*Unk8034E2B8Callback)(char *data, s32 length, void *param);
typedef void (*Unk8034E2CCCallback)(u32 address, u16 port, void *param);
typedef Unk80350C2CResult (*Unk80350C2CCallback)(Unk80351284 *request, Unk80350C2C *encryption);
typedef Unk80350C2CResult (*Unk80350C2CEncryptCallback)(Unk80351284 *request,
                                                        Unk80350C2C *encryption,
                                                        const char *source,
                                                        s32 sourceLength,
                                                        char *destination,
                                                        s32 *length);
typedef Unk80350C2CResult (*Unk80350C2CDecryptCallback)(Unk80351284 *request,
                                                        Unk80350C2C *encryption,
                                                        const char *source,
                                                        s32 *sourceLength,
                                                        char *destination,
                                                        s32 *length);
typedef BOOL (*Unk803511C4Callback)(s32 index, Unk80353C6CResult result, const char *data, s32 length, void *param);
typedef void (*Unk8035124CCallback)(
    s32 index, Unk80353D2CState state, const char *data, s32 length, s32 received, s32 total, void *param);
typedef void (*Unk80351284Callback)(s32 index, s32 sent, s32 total, s32 element, s32 elementCount, void *param);
typedef BOOL (*Unk80351C08Callback)(Unk80351284 *request);
typedef void *(*Unk80359D64Callback)(Unk80336828 **table, const char *name, const void *value);
typedef void (*Unk80359C10PauthrCallback)(s32 localId, s32 profileId, s32 success, const char *message, void *param);
typedef void (*Unk80359C10GetpdrCallback)(
    s32 localId, s32 profileId, s32 arg2, s32 arg3, s32 success, s64 time, const char *data, s32 length, void *param);
typedef void (*Unk80359C10SetpdrCallback)(
    s32 localId, s32 profileId, s32 arg2, s32 arg3, s32 success, s64 time, void *param);
typedef void (*Unk80359C10GetpidrCallback)(s32 localId, s32 profileId, s32 success, void *param);
typedef void (*Unk8035B128Callback)(BOOL success, Unk8035A8F4 result);
typedef void (*Unk8035CC1CCallback)(Unk8035CC1C *query, Unk8035CC1CEvent event, Unk8035D660 *server, void *param);
typedef void (*Unk8035E3B8Callback)(Unk8035E8B0 *browser, Unk8035E3B8Event event, Unk8035D660 *server, void *param);
typedef void (*Unk8035F028Callback)(Unk8035F028 *list, Unk8035F028Event event, Unk8035D660 *server, void *param);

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
    /* 0x04 */ s32 _04;
    /* 0x08 */ char *_08;
    /* 0x0C */ char *_0C;
    /* 0x10 */ u32 _10; // IP address
    /* 0x14 */ s32 _14; // port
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
    /* 0x004 */ s32 _004;
    /* 0x008 */ char _008[31];
    /* 0x027 */ char _027[21];
    /* 0x03C */ char _03C[51];
    /* 0x06F */ char _06F[31];
    /* 0x08E */ char _08E[31];
    /* 0x0AD */ char _0AD[76];
    /* 0x0FC */ s32 _0FC;
    /* 0x100 */ char _100[11];
    /* 0x10B */ char _10B[3];
    /* 0x110 */ f32 _110;
    /* 0x114 */ f32 _114;
    /* 0x118 */ char _118[128];
    /* 0x198 */ s32 _198;
    /* 0x19C */ s32 _19C;
    /* 0x1A0 */ s32 _1A0;
    /* 0x1A4 */ s32 _1A4;
    /* 0x1A8 */ s32 _1A8;
    /* 0x1AC */ char _1AC[51];
    /* 0x1E0 */ s32 _1E0;
    /* 0x1E4 */ s32 _1E4;
    /* 0x1E8 */ s32 _1E8;
    /* 0x1EC */ s32 _1EC;
    /* 0x1F0 */ s32 _1F0;
    /* 0x1F4 */ s32 _1F4;
    /* 0x1F8 */ s32 _1F8;
    /* 0x1FC */ s32 _1FC;
    /* 0x200 */ s32 _200;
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
    /* 0x18 */ s32 _18;
    /* 0x1C */ char _1C[11];
    /* 0x27 */ char _27[3];
    /* 0x2C */ f32 _2C;
    /* 0x30 */ f32 _30;
    /* 0x34 */ char _34[128];
    /* 0xB4 */ s32 _B4;
    /* 0xB8 */ s32 _B8;
    /* 0xBC */ s32 _BC;
    /* 0xC0 */ s32 _C0;
    /* 0xC4 */ s32 _C4;
    /* 0xC8 */ char *_C8;
    /* 0xCC */ s32 _CC;
    /* 0xD0 */ s32 _D0;
    /* 0xD4 */ s32 _D4;
    /* 0xD8 */ s32 _D8;
    /* 0xDC */ s32 _DC;
    /* 0xE0 */ s32 _E0;
    /* 0xE4 */ s32 _E4;
    /* 0xE8 */ s32 _E8;
    /* 0xEC */ s32 _EC;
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
    /* 0x04 */ s32 _04;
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

// What a request of type UNK_80343EDC_SEARCH sends.
enum Unk80345EE4Type {
    UNK_80345EE4_SEARCH       = 1, // "\search\"
    UNK_80345EE4_VALID        = 2, // "\valid\"
    UNK_80345EE4_NICKS        = 3, // "\nicks\"
    UNK_80345EE4_PMATCH       = 4, // "\pmatch\"
    UNK_80345EE4_CHECK        = 5, // "\check\"
    UNK_80345EE4_NEWUSER      = 6, // "\newuser\"
    UNK_80345EE4_OTHERS       = 7, // "\others\"
    UNK_80345EE4_UNIQUESEARCH = 8  // "\uniquesearch\"
};

// Data of a request of type UNK_80343EDC_SEARCH.
// size: 0x14C
struct Unk80345EE4 {
    /* 0x000 */ Unk80345EE4Type _000;
    /* 0x004 */ s32 _004;         // socket
    /* 0x008 */ Unk8033F31C _008; // received
    /* 0x018 */ Unk8033F31C _018; // to be sent
    /* 0x028 */ char _028[31];    // sent after "\nick\"
    /* 0x047 */ char _047[21];    // sent after "\uniquenick\" or "\preferrednick\"
    /* 0x05C */ char _05C[51];    // sent after "\email\"
    /* 0x08F */ char _08F[31];    // sent after "\firstname\"
    /* 0x0AE */ char _0AE[31];    // sent after "\lastname\"
    /* 0x0CD */ u8 _unkCD[0x67];
    /* 0x134 */ s32 _134; // sent after "\icquin\"
    /* 0x138 */ s32 _138; // sent after "\skip\"
    /* 0x13C */ u8 _unk13C[0x4];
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

// Whether fn_80346260 has more answers to a search.
enum Unk80346AC0More {
    UNK_80346AC0_MORE = 0x600,
    UNK_80346AC0_DONE = 0x601
};

// Answer to a search that fn_80345FD0 starts.
// size: 0x10
struct Unk80346AC0 {
    /* 0x0 */ u8 _unk0[0x8];
    /* 0x8 */ Unk80346AC0More _8; // fn_80346260 searches again if the callback keeps UNK_80346AC0_MORE
    /* 0xC */ u8 _unkC[0x4];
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
    /* 0x100 */ BOOL _100;        // whether fn_8033D46C keeps the profiles
    /* 0x104 */ BOOL _104;        // whether fn_80341430 keeps the Unk8033F178 of the profiles
    /* 0x108 */ BOOL _108;        // whether nothing is sent: the callbacks get no data of the server
    /* 0x10C */ BOOL _10C;
    /* 0x110 */ char _110[31];
    /* 0x12F */ char _12F[21];
    /* 0x144 */ char _144[51];
    /* 0x177 */ char _177[31];
    /* 0x198 */ s32 _198; // sent after "\sesskey\"
    /* 0x19C */ s32 _19C;
    /* 0x1A0 */ s32 _1A0;            // profile id, sent after "\pid\" to a peer
    /* 0x1A4 */ s32 _1A4;            // last parameter of fn_8033DB54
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
    /* 0x230 */ s32 _230;         // sent after "\status\"
    /* 0x234 */ char _234[0x100]; // sent after "\statstring\"
    /* 0x334 */ char _334[0x100]; // sent after "\locstring\"
    /* 0x434 */ s32 _434;         // number of the last error
    /* 0x438 */ BOOL _438;        // whether fn_8033E1AC ends the connection
    /* 0x43C */ s32 _43C;
    /* 0x440 */ Unk80343EDC *_440; // requests
    /* 0x444 */ Unk80336828 *_444; // profiles by profile id
    /* 0x448 */ s32 _448;          // number of profiles
    /* 0x44C */ s32 _44C;          // number of profiles with an Unk8033F178
    /* 0x450 */ Unk80344F40 *_450; // connections to peers
    /* 0x454 */ Unk8033FD28 *_454; // first call that waits
    /* 0x458 */ Unk8033FD28 *_458; // last call that waits
    /* 0x45C */ Unk8033F31C _45C;  // written by fn_80342440
    /* 0x46C */ Unk8033F31C _46C;  // written by fn_80342440
    /* 0x47C */ u8 _unk47C[0x8];
    /* 0x484 */ s32 _484; // second parameter of fn_8033DB54
    /* 0x488 */ s32 _488; // third parameter of fn_8033DB54
    /* 0x48C */ u8 _unk48C[0x1C];
};

// Byte buffer that is filled from its start.
// size: 0xC
struct Unk80348950 {
    /* 0x0 */ u8 *mData;
    /* 0x4 */ s32 mSize;
    /* 0x8 */ s32 mLength;
};

// Message in the buffer at 0x44 of a connection.
// size: 0x10
struct Unk8034AD44 {
    /* 0x0 */ s32 mStart;
    /* 0x4 */ s32 mLength;
    /* 0x8 */ s32 _8; // Unk8034C1C4Type
    /* 0xC */ u16 _C; // number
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
    /* 0x1C */ u32 _1C; // time at which it was started
    /* 0x20 */ u32 _20; // time in ms after which it is given up when this side started it, 0 for never
    /* 0x24 */ s32 _24; // number of functions of the connection that are running
    /* 0x28 */ Unk80349A8C _28;
    /* 0x38 */ void *_38;
    /* 0x3C */ s32 _3C; // length of _38
    /* 0x40 */ Unk803231FC *_40;
    /* 0x44 */ Unk80348950 _44;
    /* 0x50 */ Unk80348950 _50; // messages of fn_8034C1C4
    /* 0x5C */ Unk80335EE8 *_5C;
    /* 0x60 */ Unk80335EE8 *_60; // Unk8034CE0C of each message in _50
    /* 0x64 */ u16 _64;          // number of the next message
    /* 0x66 */ u16 _66;          // next number that is expected from the other side
    /* 0x68 */ u8 _68[0x20];     // answer that is expected from the other side
    /* 0x88 */ u32 _88;          // time at which a message was last sent
    /* 0x8C */ u32 _8C;          // time at which UNK_8034C1C4_QUESTION_AND_ANSWER was last sent
    /* 0x90 */ BOOL _90;         // whether a message of type UNK_8034C1C4_RECEIVED is due
    /* 0x94 */ u32 _94;          // time at which _90 was set
    /* 0x98 */ Unk80335EE8 *_98; // Unk80348F44Callback
    /* 0x9C */ Unk80335EE8 *_9C; // Unk80348F44Callback
};

// Address that fn_8034F81C answered, kept for 4 seconds.
// size: 0x10
struct Unk8034E2E0 {
    /* 0x0 */ SOSockAddrIn _0; // the IP address is 0 when the element is free
    /* 0x8 */ s32 _8;          // random number
    /* 0xC */ u32 _C;          // time
};

// QR2 state: a server that is reported to the master server. fn_8034DE38 allocates it.
// size: 0x394
struct Unk8034E5C0 {
    /* 0x000 */ s32 _000;        // socket
    /* 0x004 */ char _004[0x40]; // sent after "gamename"
    /* 0x044 */ char _044[0x40];
    /* 0x084 */ u8 _084[4]; // random bytes that the master server sends back
    /* 0x088 */ Unk8034DE38KeyCallback _088;
    /* 0x08C */ Unk8034DE38IndexedKeyCallback _08C;
    /* 0x090 */ Unk8034DE38IndexedKeyCallback _090;
    /* 0x094 */ Unk8034DE38KeyListCallback _094;
    /* 0x098 */ Unk8034DE38CountCallback _098;
    /* 0x09C */ Unk8034DE38ErrorCallback _09C;
    /* 0x0A0 */ Unk8034E2A4Callback _0A0;
    /* 0x0A4 */ Unk8034E2B8Callback _0A4;
    /* 0x0A8 */ Unk8034E2CCCallback _0A8;
    /* 0x0AC */ u32 _0AC;          // time at which fn_8035008C was last called
    /* 0x0B0 */ u32 _0B0;          // time at which fn_8035008C or fn_80350018 was last called
    /* 0x0B4 */ BOOL _0B4;         // whether a change waits to be reported
    /* 0x0B8 */ s32 _0B8;          // number of reports without an answer, -1 after an error
    /* 0x0BC */ BOOL _0BC;         // whether the server is reported
    /* 0x0C0 */ s32 _0C0;          // sent after "localport"
    /* 0x0C4 */ BOOL _0C4;         // whether the socket is read here, and closed at the end
    /* 0x0C8 */ BOOL _0C8;         // sent after "natneg"
    /* 0x0CC */ SOSockAddrIn _0CC; // address of the master server
    /* 0x0D4 */ Unk8034DE38DataCallback _0D4;
    /* 0x0D8 */ s32 _0D8[10]; // last numbers received
    /* 0x100 */ s32 _100;     // index in _0D8 of the last number that was written
    /* 0x104 */ u32 _104;     // sent after "publicip"
    /* 0x108 */ u16 _108;     // sent after "publicport"
    /* 0x10C */ void *_10C;   // last parameter of the callbacks
    /* 0x110 */ u8 _110;
    /* 0x114 */ Unk8034E2E0 _114[40];
};

// Numbers of the keys to send.
// size: 0x104
struct Unk8034E6D4 {
    /* 0x000 */ u8 mData[0x100];
    /* 0x100 */ s32 mLength;
};

// Message to send. Each text in it ends with '\0'.
// size: 0x57C
struct Unk8034E714 {
    /* 0x000 */ char mData[0x578];
    /* 0x578 */ int mLength;
};

// What fn_8034F1C8 already sent of an answer that is cut into several packets.
// size: 0x118
struct Unk8034F1C8 {
    /* 0x000 */ Unk8034EEB4Type _000;
    /* 0x004 */ s32 _004; // number of the packet
    /* 0x008 */ s32 _008;
    /* 0x00C */ s32 _00C;
    /* 0x010 */ s32 _010;
    /* 0x014 */ Unk8034E6D4 _014;
};

// Data that is received or to be sent.
// size: 0x24
struct Unk80350ABC {
    /* 0x00 */ Unk80351284 *_00;
    /* 0x04 */ char *mData;
    /* 0x08 */ s32 mSize;
    /* 0x0C */ s32 mLength;
    /* 0x10 */ s32 _10;  // number of bytes at the start that were sent or read
    /* 0x14 */ s32 _14;  // number of bytes that are added to mSize when mData is full
    /* 0x18 */ BOOL _18; // whether mData cannot grow
    /* 0x1C */ BOOL _1C; // whether mData is not to be freed
    /* 0x20 */ BOOL _20; // whether mData cannot change
};

// Encryption of a connection.
// size: 0x20
struct Unk80350C2C {
    /* 0x00 */ void *_00;               // fn_80352724 frees it
    /* 0x04 */ BOOL _04;                // whether the connection is encrypted
    /* 0x08 */ BOOL _08;                // whether function _14 is to be called at the end
    /* 0x0C */ BOOL _0C;                // whether data can be encrypted
    /* 0x10 */ Unk80350C2CCallback _10; // starts
    /* 0x14 */ Unk80350C2CCallback _14; // ends
    /* 0x18 */ Unk80350C2CEncryptCallback _18;
    /* 0x1C */ Unk80350C2CDecryptCallback _1C;
};

// RC4 state: the two indices and the permutation.
// size: 0x102
struct Unk8033C2A4 {
    /* 0x000 */ u8 _000;
    /* 0x001 */ u8 _001;
    /* 0x002 */ u8 _002[0x100];
};

// State of a hash that fn_8033C430 starts with the five constants of SHA-1.
// size: 0x68
struct Unk8033C430 {
    /* 0x00 */ u32 _00[5];
    /* 0x14 */ u32 _14; // low word of the number of bits
    /* 0x18 */ u32 _18; // high word of the number of bits
    /* 0x1C */ s16 _1C; // number of bytes in _1E
    /* 0x1E */ u8 _1E[0x40];
    /* 0x60 */ BOOL _60; // whether the hash is ended
    /* 0x64 */ s32 _64;  // error, returned by the next calls
};

// Big number, lowest word first. fn_8033BF10 reverses its bytes.
// size: 0x104
struct Unk8033BF10 {
    /* 0x000 */ u32 _000; // number of words
    /* 0x004 */ u32 _004[64];
};

// Public key of the other side.
// size: 0x208
struct Unk80339694 {
    /* 0x000 */ Unk8033BF10 _000;
    /* 0x104 */ Unk8033BF10 _104;
};

// State of an encrypted connection.
// size: 0x704
struct Unk80352550 {
    /* 0x000 */ s32 _000; // length of _004
    /* 0x004 */ u8 _004[0x100];
    /* 0x104 */ u16 _104; // _0 of the element of lbl_80402560 that the other side took
    /* 0x108 */ Unk80339694 _108;
    /* 0x310 */ u8 _310[8]; // number of what was sent encrypted, highest byte first, see fn_8035277C
    /* 0x318 */ u8 _unk318[8];
    /* 0x320 */ u8 _320[0x14]; // key of the hash of what is sent
    /* 0x334 */ u8 _334[0x14];
    /* 0x348 */ u8 _348[0x10]; // key of _3A0
    /* 0x358 */ u8 _358[0x10]; // key of _4A2
    /* 0x368 */ u8 _unk368[0x20];
    /* 0x388 */ s32 _388; // length of _320
    /* 0x38C */ s32 _38C; // length of _334
    /* 0x390 */ s32 _390; // length of _348
    /* 0x394 */ s32 _394; // length of _358
    /* 0x398 */ u8 _unk398[8];
    /* 0x3A0 */ Unk8033C2A4 _3A0; // for what is sent
    /* 0x4A2 */ Unk8033C2A4 _4A2; // for what is received
    /* 0x5A4 */ Unk80336CA4 _5A4; // hash of the messages of type UNK_80352998_SETUP, then of what fn_80352BB0 sends
    /* 0x5FC */ Unk8033C430 _5FC; // second hash of the same messages
    /* 0x664 */ u8 _664[0x20];    // received by fn_80352BB0
    /* 0x684 */ u8 _684[0x20];    // _0B and _0F of the first message
    /* 0x6A4 */ u8 _6A4[0x30];    // sent encrypted with _108
    /* 0x6D4 */ u8 _6D4[0x30];    // made by fn_803520FC from _6A4, _684 and _664
};

// Element of lbl_80402560.
// size: 0x10
struct Unk80402560 {
    /* 0x0 */ s32 _0; // number that is sent for it
    /* 0x4 */ s32 _4;
    /* 0x8 */ s32 _8;
    /* 0xC */ s32 _C;
};

// First message of an encrypted connection.
// size: 0x32
struct Unk80352550Message {
    /* 0x00 */ u8 _00;    // Unk80352998Type
    /* 0x01 */ u8 _01;    // 3
    /* 0x02 */ u8 _02;    // 0
    /* 0x03 */ u8 _03[2]; // length of what follows, like _06
    /* 0x05 */ u8 _05;    // 1
    /* 0x06 */ u8 _06[3];
    /* 0x09 */ u8 _09;     // 3
    /* 0x0A */ u8 _0A;     // 0
    /* 0x0B */ u8 _0B[4];  // 0
    /* 0x0F */ u8 _0F[28]; // random bytes
    /* 0x2B */ u8 _2B;     // 0
    /* 0x2C */ u16 _2C;    // size of _2E
    /* 0x2E */ u16 _2E[1]; // from lbl_80402560
    /* 0x30 */ u8 _30;     // 1
    /* 0x31 */ u8 _31;     // 0
};

// Element that is sent with an http request. fn_803550E0 writes the strings after "name=", "filename=" and
// "Content-Type:".
// size: >= 0x18
struct Unk803542DC {
    /* 0x00 */ Unk803542DCType _00;
    /* 0x04 */ const char *_04; // "name="
    /* 0x08 */ void *_08;       // the data, Unk8033CDDC for UNK_803542DC_BUFFER
    union {
        // UNK_803542DC_TEXT
        struct {
            /* 0x0C */ s32 _0C;  // length of the data
            /* 0x10 */ BOOL _10; // whether some characters of the data are to be written as '%' and two digits
            /* 0x14 */ s32 _14;  // number of these characters
        } mText;
        // UNK_803542DC_FILE
        struct {
            /* 0x0C */ const char *_0C; // "filename="
            /* 0x10 */ const char *_10; // "Content-Type:"
        } mFile;
        // UNK_803542DC_2
        struct {
            /* 0x0C */ s32 _0C;         // length of the data
            /* 0x10 */ const char *_10; // "filename="
            /* 0x14 */ const char *_14; // "Content-Type:"
        } m2;
    };
};

// Elements that are sent with an http request.
// size: >= 0x1C
struct Unk80354240 {
    /* 0x00 */ Unk80335EE8 *_00; // Unk803542DC
    /* 0x04 */ Unk80351284Callback _04;
    /* 0x08 */ void *_08; // copied to 0x178 of the request
    /* 0x0C */ BOOL _0C;  // whether "--Qr4G823s23d---<<><><<<>--7d118e0536" separates the elements, unless _14 is set
    /* 0x10 */ BOOL _10;
    /* 0x14 */ BOOL _14; // whether zeros are added after the data, up to a multiple of 4
    /* 0x18 */ BOOL _18; // whether fn_80351A24 frees it
};

// Element of an http request while it is sent.
// size: 0x10
struct Unk80354720 {
    /* 0x0 */ Unk803542DC *_0;
    /* 0x4 */ s32 _4;   // number of bytes that were sent, -1 before the start
    /* 0x8 */ FILE *_8; // for UNK_803542DC_FILE
    /* 0xC */ s32 _C;   // length of the file
};

// Http request.
// size: 0x1B4
struct Unk80351284 {
    /* 0x000 */ BOOL _000; // whether it is in use
    /* 0x004 */ s32 _004;  // index in lbl_80640394
    /* 0x008 */ s32 _008;  // number of requests made before
    /* 0x00C */ Unk803567B0Kind _00C;
    /* 0x010 */ Unk80353D2CState _010;
    /* 0x014 */ char *_014; // address, "http://" or "https://" included
    /* 0x018 */ char *_018; // host in _014
    /* 0x01C */ u32 _01C;   // IP address
    /* 0x020 */ u16 _020;   // port in _014
    /* 0x024 */ char *_024; // what follows the host and the port in _014
    /* 0x028 */ s32 _028;   // 1 for "https://", 0 for "http://"
    /* 0x02C */ char *_02C; // headers to add
    /* 0x030 */ s32 _030;
    /* 0x034 */ BOOL _034; // whether fn_80353FB8 waits for the end
    /* 0x038 */ BOOL _038; // whether "Connection" is "Keep-Alive" and not "close"
    /* 0x03C */ Unk80353C6CResult _03C;
    /* 0x040 */ Unk8035124CCallback _040; // called when the state changes or data comes
    /* 0x044 */ Unk803511C4Callback _044; // called at the end
    /* 0x048 */ void *_048;               // last parameter of the callbacks
    /* 0x04C */ s32 _04C;                 // socket
    /* 0x050 */ s32 _050;                 // error of the socket
    /* 0x054 */ Unk80350ABC _054;         // data to send
    /* 0x078 */ Unk80350ABC _078;         // data to encrypt
    /* 0x09C */ Unk80350ABC _09C;         // first line and headers of the answer, and all that is decrypted
    /* 0x0C0 */ Unk80350ABC _0C0;         // data to decrypt
    /* 0x0E4 */ Unk80350ABC _0E4;         // data for UNK_803567B0_KEEP
    /* 0x108 */ BOOL _108;                // whether the memory of _0E4 was given to fn_80353FB8
    /* 0x10C */ s32 _10C;                 // version of http in the answer, before the dot
    /* 0x110 */ s32 _110;                 // version of http in the answer, after the dot
    /* 0x114 */ s32 _114;                 // status in the answer
    /* 0x118 */ s32 _118;                 // offset of the text after the status
    /* 0x11C */ s32 _11C;                 // offset of the headers
    /* 0x120 */ BOOL _120;                // whether the request is over
    /* 0x124 */ s32 _124;                 // number of bytes of data that were received
    /* 0x128 */ s32 _128;                 // number in "Content-Length:", -1 without it
    /* 0x12C */ char *_12C;               // address to go to, from "Location:"
    /* 0x130 */ s32 _130;                 // number of times that _12C was followed
    /* 0x134 */ BOOL _134;                // whether the answer has "Transfer-Encoding: chunked"
    /* 0x138 */ char _138[11];            // size of the next part of the data, in hexadecimal
    /* 0x144 */ s32 _144;                 // length of _138
    /* 0x148 */ s32 _148; // number of bytes of the part that did not come yet, -1 if _138 is not a number
    /* 0x14C */ Unk80356894State _14C;
    /* 0x150 */ BOOL _150; // whether fn_80353D2C is running
    /* 0x154 */ BOOL _154; // whether the connection was closed or failed
    /* 0x158 */ BOOL _158; // whether the speed is limited
    /* 0x15C */ u32 _15C;  // time at which data was last read when the speed is limited
    /* 0x160 */ Unk80354240 *_160;
    /* 0x164 */ Unk80335EE8 *_164; // Unk80354720 of each element of _160
    /* 0x168 */ s32 _168;          // index of the element that is sent
    /* 0x16C */ s32 _16C;          // number of bytes of _160 that were sent
    /* 0x170 */ s32 _170;          // number of bytes to send for _160
    /* 0x174 */ Unk80351284Callback _174;
    /* 0x178 */ void *_178;
    /* 0x17C */ BOOL _17C;  // cleared before the first element is sent, also by an answer with the status 100
    /* 0x180 */ BOOL _180;  // whether _160 was sent
    /* 0x184 */ u32 _184;   // time in ms after which fn_80357074 stops reading until it is called again
    /* 0x188 */ char *_188; // host to connect to instead of _018
    /* 0x18C */ u16 _18C;   // port to connect to with _188
    /* 0x190 */ Unk80350C2C _190;
    /* 0x1B0 */ void *_1B0; // fn_80338C14 stores it, for fn_80338E10
};

// Value with a name.
// size: 0x18
struct Unk803571CC {
    /* 0x00 */ char *_00; // name
    /* 0x04 */ Unk803571CCType _04;
    /* 0x08 */ s32 _08; // number of values of which it is the average, see fn_803580A0
    union {
        s32 mInteger;
        f64 mFloat;
        char *mString;
    } /* 0x10 */ _10;
};

// Request to "gamestats.gs.nintendowifi.net" that waits for its answer.
// size: >= 0x1C
struct Unk80359C10 {
    /* 0x00 */ Unk80359C10Type _00;
    /* 0x04 */ s32 _04; // number after "\lid\"
    // number after "\pid\". For UNK_80359C10_PAUTHR and UNK_80359C10_GETPIDR, 0 until the answer, then the number after
    // "\pauthr\" or "\getpidr\"
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;   // third parameter of the callback
    /* 0x10 */ s32 _10;   // fourth parameter of the callback
    /* 0x14 */ void *_14; // last parameter of the callback
    union {
        void *mAny;
        Unk80359C10PauthrCallback mPauthr;
        Unk80359C10GetpdrCallback mGetpdr;
        Unk80359C10SetpdrCallback mSetpdr;
        Unk80359C10GetpidrCallback mGetpidr;
    } /* 0x18 */ _18;
};

// Object that holds a table of values. The functions from fn_80359D64 to fn_8035A370 take it.
// size: >= 0x24
struct Unk80359D64 {
    /* 0x00 */ u8 _unk0[0xC];
    /* 0x0C */ Unk80336828 **_0C; // Unk803571CC
    /* 0x10 */ u8 _unk10[0x14];
};

// IP address and port.
// size: 0x8
struct Unk8035A8F4Address {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u16 _4;
};

// Address of a socket, and address in the message of type UNK_8035A5CC_ADDRESS that the socket receives.
// size: 0x10
struct Unk8035A8F4Addresses {
    /* 0x0 */ Unk8035A8F4Address _0; // own
    /* 0x8 */ Unk8035A8F4Address _8; // received
};

// Received messages, and what fn_8035A8F4 finds in them.
// size: 0xD8
struct Unk8035A8F4 {
    /* 0x00 */ u8 _unk0[0x80];
    /* 0x80 */ BOOL _80; // cleared when the answer 2 comes. No code sets it
    /* 0x84 */ BOOL _84; // cleared when the answer 3 comes. No code sets it
    /* 0x88 */ Unk8035A8F4Answers _88;
    /* 0x8C */ Unk8035A8F4Kind _8C;
    /* 0x90 */ Unk8035A8F4Ports _90;
    /* 0x94 */ Unk8035A8F4Addresses _94[4];
    /* 0xD4 */ BOOL _D4; // cleared by fn_8035A8F4 when the fourth received port came and is not the first
};

// Message of the NAT negotiation ("natneg1.gs.nintendowifi.net").
// size: 0x49, as fn_8035AC84 sends it. fn_8035A5CC receives only the first 0x15 bytes
// What follows _08 depends on the type. The members are those of the types 0, 1, 2 and 11. In the types 5 and 7, the IP
// address is at 0xC and the port at 0x10. In type 13, lbl_8063E778 is at 0xF and a value of 32 bits at 0x13.
#pragma pack(push, 1)
struct Unk8035A5CC {
    /* 0x00 */ u8 _00[6]; // lbl_8063E768
    /* 0x06 */ u8 _06;    // 3 in what is sent
    /* 0x07 */ u8 _07;    // type
    /* 0x08 */ s32 _08;   // number
    /* 0x0C */ u8 _0C;    // types 0, 1 and 2: 0 to 3
    /* 0x0D */ u8 _0D[2];
    /* 0x0F */ u32 _0F; // types 0 and 11: IP address
    /* 0x13 */ u16 _13; // types 0 and 11: port
    /* 0x15 */ u8 _unk15[0x34];
};
#pragma pack(pop)

// NAT negotiation.
// size: 0x54
struct Unk8035B548 {
    /* 0x00 */ s32 _00; // socket
    /* 0x04 */ s32 _04; // another socket, or -1
    /* 0x08 */ s32 _08; // number
    /* 0x0C */ u8 _unkC[0x4];
    /* 0x10 */ Unk8035B548State _10;
    /* 0x14 */ u8 _unk14[0x40];
};

// State of a stream cipher: a permutation of the 256 values of a byte and five indices in it.
// size: 0x105
struct Unk8035C848 {
    /* 0x000 */ u8 _000[256];
    /* 0x100 */ u8 _100;
    /* 0x101 */ u8 _101;
    /* 0x102 */ u8 _102;
    /* 0x103 */ u8 _103; // last byte that was decrypted
    /* 0x104 */ u8 _104; // last byte before it was decrypted
};

// Linked list of servers. fn_8035CC1C and fn_8035CCC4 empty it without freeing them.
// size: 0xC
struct Unk8035C928 {
    /* 0x0 */ Unk8035D660 *mFirst;
    /* 0x4 */ Unk8035D660 *mLast;
    /* 0x8 */ s32 mCount;
};

// What asks servers for their keys.
// size: 0x4C
struct Unk8035CC1C {
    /* 0x00 */ Unk8035CC1CKind _00;
    /* 0x04 */ s32 _04;         // largest number of servers in _08
    /* 0x08 */ Unk8035C928 _08; // servers that were asked
    /* 0x14 */ Unk8035C928 _14; // servers to ask
    /* 0x20 */ s32 _20;         // socket
    /* 0x24 */ u8 _unk24[0x4];
    /* 0x28 */ u32 _28;    // own IP address, from fn_8035CCBC
    /* 0x2C */ u8 _2C[20]; // keys to ask for, as indices in lbl_8044BB78
    /* 0x40 */ s32 _40;    // number of elements of _2C
    /* 0x44 */ Unk8035CC1CCallback _44;
    /* 0x48 */ void *_48; // last parameter of _44
};

// String that is shared, and the number of its uses.
// size: 0x8
struct Unk8035F12C {
    /* 0x0 */ const char *_0;
    /* 0x4 */ s32 _4;
};

// Key of a server and its value.
// size: 0x8
struct Unk8035D538 {
    /* 0x0 */ const char *_0;
    /* 0x4 */ const char *_4;
};

// Server in the list of fn_8035E8B0. The addresses and ports are in network order; fn_8032F5D0 prints what each is.
// size: 0x2C
struct Unk8035D660 {
    /* 0x00 */ u32 _00; // public IP address
    /* 0x04 */ u16 _04; // public port
    /* 0x08 */ u32 _08; // private IP address
    /* 0x0C */ u16 _0C; // private port
    /* 0x10 */ u32 _10; // another IP address. Only fn_8035D00C with discard compares it, and then drops the answer
    /* 0x14 */ u8 _14;  // Unk8035D660State
    /* 0x15 */ u8 _15;  // Unk803605F0Flag
    /* 0x18 */ Unk80336828 *_18; // Unk8035D538
    /* 0x1C */ u32 _1C;          // time at which it was asked, then time it took to answer: the key "ping"
    /* 0x20 */ u32 _20;          // number that the server sent for UNK_8035D660_NUMBER_FIRST
    /* 0x24 */ Unk8035D660 *_24; // next server of a linked list
    /* 0x28 */ u8 _28;           // bit of each part of the answer that came, for "splitnum"
};

// Key by which servers are sorted.
// size: 0x104
struct Unk8035ED94 {
    /* 0x000 */ char _000[0x100];
    /* 0x100 */ Unk8035ED94Type _100;
};

// List of servers.
// size: 0x7DC
struct Unk8035F028 {
    /* 0x000 */ Unk8035F028State _000;
    /* 0x004 */ Unk80335EE8 *_004; // pointers to Unk8035D660
    /* 0x008 */ Unk80335EE8 *_008; // Unk8035F028Key
    /* 0x00C */ char _00C[0x24];   // name in the host, "%s.ms%d.gs.nintendowifi.net"
    /* 0x030 */ char _030[0x24];
    /* 0x054 */ char _054[0x20]; // mixed with the data that sets up _6C0
    /* 0x074 */ char _074[8];    // random characters, mixed with the data that sets up _6C0
    /* 0x07C */ char *_07C;      // data that was received
    /* 0x080 */ s32 _080;        // length of _07C
    /* 0x084 */ const char *_084[255];
    /* 0x480 */ s32 _480; // number of elements of _084
    /* 0x484 */ s32 _484; // number of elements to read for _008 or _084, -1 until it is known
    /* 0x488 */ Unk8035F028Callback _488;
    /* 0x48C */ void *_48C; // function that fn_8036173C calls
    /* 0x490 */ void *_490; // function that fn_80361578 calls
    /* 0x494 */ void *_494; // last parameter of _488, _48C and _490
    /* 0x498 */ Unk8035ED94 _498;
    /* 0x59C */ Unk8035ED94 _59C; // for servers that _498 finds equal
    /* 0x6A0 */ BOOL _6A0;        // whether the order is ascending
    /* 0x6A4 */ u32 _6A4;         // own IP address, as the other side sees it
    /* 0x6A8 */ u32 _6A8;
    /* 0x6AC */ u16 _6AC;         // port of the servers that come without one
    /* 0x6B0 */ const char *_6B0; // text of the last error
    /* 0x6B4 */ s32 _6B4;         // socket
    /* 0x6B8 */ u32 _6B8;         // time at which fn_8035FD80 was called
    /* 0x6BC */ s32 _6BC;
    /* 0x6C0 */ Unk8035C848 _6C0;  // decrypts what comes from the socket
    /* 0x7C8 */ s32 _7C8;          // seventh parameter of fn_8035E4DC
    /* 0x7CC */ s32 _7CC;          // part of the list that is read next
    /* 0x7D0 */ u16 _7D0;          // Unk8035F028Flag. fn_8035F24C sets it, then fn_80360A7C reads it from the socket
    /* 0x7D4 */ const char *_7D4;  // own address to bind the socket to
    /* 0x7D8 */ Unk8035D660 *_7D8; // removed servers, which are freed later
};

// Element of Unk8035F028::_008.
// size: 0x8
struct Unk8035F028Key {
    /* 0x0 */ const char *_0;
    /* 0x4 */ s32 _4; // 1: the value is a byte, 2: a u16, 0: a string or an index in Unk8035F028::_084
};

// Search for servers.
// size: 0x840
struct Unk8035E8B0 {
    /* 0x000 */ Unk8035CC1C _000;
    /* 0x04C */ Unk8035F028 _04C;
    /* 0x828 */ BOOL _828; // whether the connection is closed when the list is complete
    /* 0x82C */ BOOL _82C; // whether fn_8035E084 does not ask new servers for their keys
    /* 0x830 */ u32 _830;  // IP address, cleared when fn_8035E084 or fn_8035E2BC is called for its server
    /* 0x834 */ u16 _834;  // port that goes with _830
    /* 0x838 */ Unk8035E3B8Callback _838;
    /* 0x83C */ void *_83C; // last parameter of _838
};

// The library is C code.
extern "C" {

Unk80335EE8 *fn_80335DB8(s32 elementSize, s32 count, Unk80335DB8FreeCallback freeCallback);
void fn_80335E54(Unk80335EE8 *array);
s32 fn_80335EE8(const Unk80335EE8 *array);
void *fn_80335EF0(const Unk80335EE8 *array, s32 index);
void fn_80335F20(Unk80335EE8 *array, const void *element);
void fn_80336044(Unk80335EE8 *array, const void *element, int (*compare)(const void *, const void *));
void fn_80336270(Unk80335EE8 *array, s32 index);
void fn_80336360(Unk80335EE8 *array, const void *element, s32 index);
void fn_80336418(Unk80335EE8 *array, Unk80336430CompareCallback compareCallback);
s32 fn_80336430(
    Unk80335EE8 *array, const void *element, Unk80336430CompareCallback compareCallback, s32 arg3, s32 arg4);
void fn_803365C8(Unk80335EE8 *array, Unk803365C8Callback callback, void *param);
void *fn_80336664(Unk80335EE8 *array, Unk80336664Callback callback, void *param);
void fn_80336708(Unk80335EE8 *array);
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
void fn_80337A0C(const char *data, s32 length, char *text);
s32 fn_80337BC4(s32 family, s32 type, s32 protocol);
s32 fn_80337BFC(s32 socket);
s32 fn_80337C30(s32 socket, s32 how);
s32 fn_80337C64(s32 socket, const SOSockAddrIn *address, s32 length);
s32 fn_80337CDC(s32 socket, const SOSockAddrIn *address, s32 length);
s32 fn_80337DD0(s32 socket, void *data, s32 length, s32 flags);
s32 fn_80337E04(s32 socket, void *data, s32 length, s32 flags, SOSockAddrIn *address, s32 *addressLength);
s32 fn_80337E60(s32 socket, const void *data, s32 length, s32 flags);
s32 fn_80337E94(s32 socket, const void *data, s32 length, s32 flags, const SOSockAddrIn *address, s32 addressLength);
s32 fn_80337F14(s32 socket, SOSockAddrIn *address, s32 *length);
u32 fn_80337F70(const char *address);
s32 fn_80337FB0(s32 socket, BOOL *readable, BOOL *writable, BOOL *failed);
SOHostEnt *fn_803380D8(const char *name);
BOOL fn_80338654(s32 socket, BOOL blocking);
BOOL fn_803386CC(s32 socket, s32 size);
BOOL fn_8033884C(s32 socket);
SOHostEnt *fn_803388DC();
s64 fn_80338B08(s64 *time);
s32 fn_80338C14(const char *name, void **lookup);
void fn_80338D48(void *lookup);
u32 fn_80338E10(void *lookup);
char *fn_80338F04(const char *string);
void fn_80338FD0();
void fn_80338FD4();
u32 fn_80338FD8();
void fn_80339024(u32 time);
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
BOOL fn_803416CC(s32 day, s32 month, s32 year);
void fn_80341830(const Unk80343A90 *source, Unk80343854 *destination);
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
Unk8033FC68Result fn_80344544(Unk8033DB54 **connection, Unk80344F40 *peer);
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
Unk80345578 *fn_803457FC(Unk8033DB54 **connection, s32 profileId);
BOOL fn_803458D0(Unk8033DB54 **connection, s32 profileId, Unk80345578 **profile);
Unk8033FC68Result fn_80345924(Unk8033DB54 **connection, Unk80343EDC *request, const char *text);
void fn_80345A64(Unk8033DB54 **connection, s32 profileId);
void fn_80345AB0(Unk8033DB54 **connection, Unk80345578 *profile);
BOOL fn_80345ABC(Unk8033DB54 **, Unk80345578 *profile, void *param);
BOOL fn_80345BD0(void *element, void *param);
BOOL fn_80345BF0(Unk8033DB54 **connection, Unk80345BF0Callback callback, void *param);
BOOL fn_80345C38(Unk8033DB54 **, Unk80345578 *profile, void *param);
Unk80345CC4Bool fn_80345CC4(const Unk80345578 *profile);
Unk8033FC68Result fn_80345D14(Unk8033DB54 **connection, Unk80343EDC *request);
Unk8033FC68Result fn_80345EE4(Unk8033DB54 **connection, Unk80345EE4 **search, Unk80345EE4Type type);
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
u8 *fn_80348534(u8 *question);
u8 *fn_80348644(u8 *answer, const u8 *question);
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
BOOL fn_80348DCC(Unk80349DB8 *connection, Unk80348DCCReason reason);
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
BOOL fn_80349600(Unk80349DB8 *connection, u32 time);
BOOL fn_803496FC(Unk80349DB8 *connection, u32 time);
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
BOOL fn_80349F38(Unk80349DB8 *connection, const u8 *message, s32 length);
BOOL fn_8034A26C(Unk80349DB8 *connection, u8 *message, s32 length);
BOOL fn_8034A574(Unk80349DB8 *connection, s32 type, u8 *message, s32 length);
int fn_8034AD30(const void *element0, const void *element1);
BOOL fn_8034AD44(Unk80349DB8 *connection, s32 type, u16 number, const u8 *message, s32 length, BOOL *overflow);
BOOL fn_8034AEF0(Unk80349DB8 *connection, s32 type, u8 *message, s32 length);
BOOL fn_8034B340(Unk80349DB8 *connection, const u8 *numbers, s32 length);
BOOL fn_8034B528(Unk80349DB8 *connection, s32 type, u8 *message, s32 length);
BOOL fn_8034B7F0(Unk80349DE8 *socket, u8 *message, s32 length, u32 address, u16 port);
BOOL fn_8034BC4C(Unk80349DE8 *socket, u32 address, u16 port);
BOOL fn_8034BE64(Unk80349DE8 *socket, u32 address, u16 port, BOOL sent);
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
Unk8034DE38Result fn_8034DE38(Unk8034E5C0 **result,
                              s32 socket,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param);
Unk8034DE38Result fn_8034E0A8(s32 *socket, const char *ownAddress, s32 *port);
Unk8034DE38Result fn_8034E1CC(Unk8034E5C0 **result,
                              const char *ownAddress,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param);
void fn_8034E2A4(Unk8034E5C0 *server, Unk8034E2A4Callback callback);
void fn_8034E2B8(Unk8034E5C0 *server, Unk8034E2B8Callback callback);
void fn_8034E2CC(Unk8034E5C0 *server, Unk8034E2CCCallback callback);
void fn_8034E2E0(Unk8034E5C0 *server);
void fn_8034E3F8(Unk8034E5C0 *server);
void fn_8034E4AC(Unk8034E5C0 *server);
void fn_8034E5C0(Unk8034E5C0 *server);
void fn_8034E634(Unk8034E5C0 *server);
BOOL fn_8034E6D4(Unk8034E6D4 *keys, s32 key);
BOOL fn_8034E714(Unk8034E714 *message, s32 value);
BOOL fn_8034E7B4(Unk8034E714 *message, const char *text);
BOOL fn_8034E84C(const char *host, s32 port, SOSockAddrIn *address, SOHostEnt **hostEntry);
void fn_8034E930(const u8 *data, s32 length, char *text);
void fn_8034EAC8(const u8 *key, s32 keyLength, u8 *data, s32 length);
void fn_8034EEB4(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034EEB4Type type, s32 count, const u8 *keys);
BOOL fn_8034F1C8(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034F1C8 *state);
void fn_8034F518(Unk8034E5C0 *server, Unk8034E714 *message, const u8 *data, s32 length, const SOSockAddrIn *address);
void fn_8034F6D8(Unk8034E5C0 *server, char *data, s32 length);
void fn_8034F81C(Unk8034E5C0 *server, char *message, s32 length, const SOSockAddrIn *address);
void fn_80350018(Unk8034E5C0 *server);
void fn_8035008C(Unk8034E5C0 *server, Unk8035008CType type);
void fn_803507CC(s32 key, const char *name);
BOOL fn_803507F4(Unk80350ABC *buffer, s32 growth);
BOOL fn_80350874(Unk80351284 *request, Unk80350ABC *buffer, s32 size, s32 growth);
BOOL fn_80350970(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size);
BOOL fn_803509E8(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size);
void fn_80350A5C(Unk80350ABC *buffer);
BOOL fn_80350ABC(Unk80350ABC *buffer, const char *data, s32 length);
BOOL fn_80350C2C(Unk80350ABC *buffer, const char *data, s32 length);
BOOL fn_80350E04(Unk80350ABC *buffer, const char *name, const char *value);
BOOL fn_80350EAC(Unk80350ABC *buffer, char character);
BOOL fn_80350FE4(Unk80350ABC *buffer, s32 value);
void fn_80351030(Unk80350ABC *buffer);
BOOL fn_80351054(Unk80351284 *request);
BOOL fn_80351148(Unk80350ABC *buffer, void *data, s32 length);
void fn_803511C4(Unk80351284 *request);
void fn_8035124C(Unk80351284 *request, const char *data, s32 length);
void fn_80351284(Unk80351284 *request);
BOOL fn_803512F4(Unk80351284 *request);
Unk80351444Result fn_80351444(Unk80351284 *request, char *data, s32 *length);
s32 fn_8035157C(Unk80351284 *request, const char *data, s32 length);
Unk80351638Result fn_80351638(Unk80351284 *request, const char *data, s32 length);
s32 fn_80351754();
Unk80351284 *fn_80351860();
BOOL fn_80351A24(Unk80351284 *request);
Unk80351284 *fn_80351B98(s32 index);
void fn_80351C08(Unk80351C08Callback callback);
void fn_80351C94(Unk80351284 *request);
void fn_80351DD8();
BOOL fn_80351EA0(s32 index, BOOL encrypted);
BOOL fn_80351FA0(Unk80350ABC *buffer, s32 *length);
void fn_803520FC(Unk80352550 *state);
Unk80350C2CResult fn_80352550(Unk80351284 *request, Unk80350C2C *encryption);
Unk80350C2CResult fn_80352724(Unk80351284 *, Unk80350C2C *encryption);
Unk80350C2CResult fn_8035277C(
    Unk80351284 *, Unk80350C2C *encryption, const char *source, s32 sourceLength, char *destination, s32 *length);
Unk80350C2CResult fn_80352998(Unk80351284 *request,
                              Unk80350C2C *encryption,
                              const char *source,
                              s32 *sourceLength,
                              char *destination,
                              s32 *length);
Unk80350C2CResult fn_80352BB0(Unk80351284 *request, Unk80350C2C *encryption, Unk80350ABC *buffer);
void fn_80353C6C(Unk80351284 *request);
BOOL fn_80353D2C(Unk80351284 *request);
void fn_80353EC8();
void fn_80353F18();
s32 fn_80353F74(const char *address, BOOL wait, Unk803511C4Callback callback, void *param);
s32 fn_80353FB8(const char *address,
                const char *headers,
                char *data,
                s32 size,
                Unk80354240 *elements,
                BOOL limitSpeed,
                BOOL wait,
                Unk8035124CCallback dataCallback,
                Unk803511C4Callback callback,
                void *param);
void fn_803541D0();
void fn_803541DC(s32 index);
void fn_80354208(s32 index, u32 time);
BOOL fn_80354240(const Unk80354240 *elements);
void fn_80354248(Unk80354240 *elements);
s32 fn_803542DC(Unk80351284 *request);
s32 fn_803543A0(Unk80351284 *request);
BOOL fn_80354720(Unk80354720 *element);
BOOL fn_803547DC(Unk80351284 *request);
void fn_8035498C(Unk80351284 *request);
Unk80351638Result fn_80354A68(Unk80354720 *element, Unk80351284 *request);
Unk80351638Result fn_80354C14(Unk80354720 *element, Unk80351284 *request);
Unk80351638Result fn_80354DA8(Unk80354720 *element, Unk80351284 *request);
Unk80351638Result fn_80354EE8(Unk80354720 *element, Unk80351284 *request);
Unk80351638Result fn_803550E0(Unk80354720 *element, Unk80351284 *request, BOOL first, BOOL last);
Unk80351638Result fn_803556F0(Unk80351284 *request);
BOOL fn_8035593C(Unk80351284 *request);
void fn_80355AE8(Unk80351284 *request);
void fn_80355BA4(Unk80351284 *request);
void fn_80355CA8(Unk80351284 *request);
void fn_80355D48(Unk80351284 *request);
void fn_80355F58(Unk80351284 *request);
void fn_80356090(Unk80351284 *request);
void fn_80356364(Unk80351284 *request);
void fn_8035645C(Unk80351284 *request);
BOOL fn_80356514(Unk80351284 *request);
void fn_8035662C(Unk80351284 *request);
BOOL fn_803567B0(Unk80351284 *request, const char *data, s32 length);
BOOL fn_80356894(Unk80351284 *request, const char *data, s32 length);
void fn_80356B00(Unk80351284 *request);
void fn_80357074(Unk80351284 *request);
void *fn_803571CC(Unk80336828 **table, const char *name, Unk803571CCType type, const void *value);
void *fn_8035731C(Unk80336828 **table, const char *name, const void *value);
void *fn_803577DC(Unk80336828 **table, const char *name, const void *value);
void *fn_80357A48(Unk80336828 **table, const char *name, const void *value);
void *fn_80357CAC(Unk80336828 **table, const char *name, const void *value);
void *fn_80357F18(Unk80336828 **table, const char *name, const char *text);
void *fn_803580A0(Unk80336828 **table, const char *name, void *value);
void fn_80358364();
void fn_80358A58(const char *text, s32);
void fn_80359C10(s32 index, s32 success, s64 time, const char *data, s32 length);
s32 fn_80359D64(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, s32 value);
f64 fn_80359DF0(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, f64 value);
const char *fn_80359E7C(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, const char *value);
const char *fn_8035A44C(u32 address, u16 port, char *string);
u32 fn_8035A530();
BOOL fn_8035A5CC(s32 socket, Unk8035A8F4 *result);
BOOL fn_8035A8F0(s32 socket, Unk8035A8F4 *result);
BOOL fn_8035A8F4(Unk8035A8F4 *result);
void fn_8035ABB4();
u32 fn_8035ABE8();
BOOL fn_8035B128(s32 socket);
void fn_8035B548(s32 id);
void fn_8035B5F4(Unk8035B548 *negotiation);
void fn_8035BADC();
u8 fn_8035C4F4(const u8 *table, u32 limit, const u8 *key, u32 keyLength, u8 *sum, u32 *position);
void fn_8035C59C(Unk8035C848 *cipher, const u8 *key, u32 keyLength);
void fn_8035C848(Unk8035C848 *cipher, u8 *data, s32 length);
BOOL fn_8035C928(Unk8035C928 *servers, Unk8035D660 *server);
void fn_8035C99C(Unk8035CC1C *query, Unk8035D660 *server);
void fn_8035CC1C(
    Unk8035CC1C *query, s32 limit, Unk8035CC1CKind kind, BOOL noCheck, Unk8035CC1CCallback callback, void *param);
void fn_8035CCBC(Unk8035CC1C *query, u32 ownAddress);
void fn_8035CCC4(Unk8035CC1C *query);
void fn_8035CCE4(Unk8035CC1C *query);
void fn_8035CD38(Unk8035CC1C *query, Unk8035D660 *server, BOOL first, Unk8035CD38Type type, BOOL numberFirst);
void fn_8035CE34(Unk8035CC1C *query, Unk8035D660 *server, const char *data, s32 length);
void fn_8035D00C(Unk8035CC1C *query, BOOL discard);
void fn_8035D1E8(Unk8035CC1C *query);
void fn_8035D364(Unk8035CC1C *query, u8 key);
void fn_8035D384(Unk8035CC1C *query, Unk8035D660 *server);
s32 fn_8035D3D4(const void *element, s32 bucketCount);
int fn_8035D448(const void *element0, const void *element1);
void fn_8035D454(void *element);
Unk80336828 *fn_8035D45C(Unk8035F028 *);
void fn_8035D4B4(Unk8035F028 *);
void fn_8035D4F8(Unk8035D660 **element);
void fn_8035D538(Unk8035D660 *server, const char *name, const char *value);
void fn_8035D594(Unk8035D660 *server, const char *name, s32 value);
const char *fn_8035D604(Unk8035D660 *server, const char *name, const char *defaultValue);
s32 fn_8035D660(Unk8035D660 *server, const char *name, s32 defaultValue);
f64 fn_8035D784(Unk8035D660 *server, const char *name, f64 defaultValue);
char *fn_8035D7F8(const Unk8035D660 *server);
u32 fn_8035D824(const Unk8035D660 *server);
u16 fn_8035D82C(const Unk8035D660 *server);
u16 fn_8035D834(const Unk8035D660 *server);
BOOL fn_8035D83C(const Unk8035D660 *server);
char *fn_8035D848(const Unk8035D660 *server);
u32 fn_8035D874(const Unk8035D660 *server);
u16 fn_8035D87C(const Unk8035D660 *server);
void fn_8035D884(Unk8035D660 *server, Unk8035D660 *next);
Unk8035D660 *fn_8035D88C(const Unk8035D660 *server);
void fn_8035D894(Unk8035D660 *server, char *data);
void fn_8035DA50(Unk8035D660 *server, const char *data, s32 length);
void fn_8035DC34(Unk8035D660 *server, const char *data, s32 length);
void fn_8035DEA0(void *element);
s32 fn_8035DEE0(const void *element, s32 bucketCount);
int fn_8035DF54(const void *element0, const void *element1);
Unk8035D660 *fn_8035DF7C(Unk8035F028 *, u32 address, u16 port);
void fn_8035E044(Unk8035D660 *server, u8 flags);
void fn_8035E04C(Unk8035D660 *server, u32 address, u16 port);
void fn_8035E058(Unk8035D660 *server, u32 address);
void fn_8035E060(Unk8035D660 *server, u8 state);
u8 fn_8035E068(const Unk8035D660 *server);
BOOL fn_8035E070(const Unk8035D660 *server);
void fn_8035E084(Unk8035F028 *list, Unk8035F028Event event, Unk8035D660 *server, void *param);
void fn_8035E2BC(Unk8035CC1C *, Unk8035CC1CEvent event, Unk8035D660 *server, void *param);
Unk8035E8B0 *fn_8035E3B8(const char *arg0,
                         const char *arg1,
                         const char *arg2,
                         s32 arg3,
                         s32 limit,
                         Unk8035CC1CKind kind,
                         BOOL noCheck,
                         Unk8035E3B8Callback callback,
                         void *param);
void fn_8035E49C(Unk8035E8B0 *browser);
Unk8035F028Result fn_8035E4DC(Unk8035E8B0 *browser,
                              BOOL async,
                              BOOL disconnect,
                              const u8 *keys,
                              s32 keyCount,
                              const char *filter,
                              s32 options,
                              s32 limit);
Unk8035F028Result fn_8035E620(
    Unk8035E8B0 *browser, BOOL async, BOOL disconnect, const u8 *keys, s32 keyCount, const char *filter, s32 limit);
Unk8035F028Result fn_8035E62C(Unk8035E8B0 *browser, BOOL async, u16 firstPort, u16 lastPort);
Unk8035F028Result fn_8035E6DC(Unk8035E8B0 *browser, const char *address, u16 port, const void *data, s32 size);
Unk8035F028Result fn_8035E744(Unk8035E8B0 *browser, const char *address, u16 port, u32 cookie);
void fn_8035E7B4(Unk8035E8B0 *browser, Unk8035D660 *server);
Unk8035F028Result fn_8035E7F8(Unk8035E8B0 *browser);
void fn_8035E82C(Unk8035E8B0 *browser);
Unk8035E86CState fn_8035E86C(Unk8035E8B0 *browser);
Unk8035D660 *fn_8035E8B0(Unk8035E8B0 *browser, s32 index);
s32 fn_8035E8B8(Unk8035E8B0 *browser);
void fn_8035E8C0(Unk8035E8B0 *browser, BOOL ascending, const char *name, Unk8035ED94Type type);
u32 fn_8035E940(Unk8035E8B0 *browser);
s32 fn_8035E948(Unk8035D660 *server0, Unk8035D660 *server1);
int fn_8035EAD8(const void *element0, const void *element1);
int fn_8035EB74(const void *element0, const void *element1);
int fn_8035EC4C(const void *element0, const void *element1);
int fn_8035ECF0(const void *element0, const void *element1);
void fn_8035ED94(Unk8035F028 *list, BOOL ascending, Unk8035ED94 key);
s32 fn_8035EF00(Unk8035F028 *list, const Unk8035D660 *server);
void fn_8035EF88(Unk8035F028 *list, s32 index);
s32 fn_8035F020(Unk8035F028 *list);
Unk8035D660 *fn_8035F028(Unk8035F028 *list, s32 index);
void fn_8035F050(Unk8035F028 *list);
const char *fn_8035F12C(Unk8035F028 *list, const char *string);
void fn_8035F1B4(Unk8035F028 *list, const char *string);
s32 fn_8035F214(const char *data, s32 length);
void fn_8035F24C(Unk8035F028 *list,
                 const char *arg1,
                 const char *arg2,
                 const char *arg3,
                 s32 arg4,
                 BOOL noCheck,
                 Unk8035F028Callback callback,
                 void *param);
Unk8035F028Result fn_8035F364(Unk8035F028 *list);
Unk8035F028Result fn_8035F4F0(Unk8035F028 *list, const char *data, s32 length);
Unk8035F028Result fn_8035F880(Unk8035F028 *list, const char *keys, const char *filter, s32 options, s32 limit);
Unk8035F028Result fn_8035FD80(Unk8035F028 *list, u16 firstPort, u16 lastPort, Unk8035CC1CKind kind);
void fn_80360044(Unk8035F028 *list);
void fn_803601B0(Unk8035F028 *list);
BOOL fn_803603E0(const char *data, s32 length);
BOOL fn_803604B8(Unk8035F028 *list, const char *data, s32 length);
s32 fn_803605F0(Unk8035F028 *list, Unk8035D660 *server, const char *data, s32 length, BOOL indexed);
s32 fn_803608C0(Unk8035F028 *list, const char *data, s32 length);
Unk8035F028Result fn_8036190C(Unk8035F028 *list, const char *data, s32 length);
Unk8035F028Result fn_80361F0C(Unk8035F028 *list);
Unk8035F028Result fn_803621E4(Unk8035F028 *list, u32 address, u16 port, const void *data, s32 size);
Unk8035F028Result fn_803622E8(Unk8035F028 *list, u32 address, u16 port, u32 cookie);
Unk8035F028Result fn_80362390(Unk8035F028 *list);
Unk8035F028Result fn_80362518(Unk8035F028 *list);
}
