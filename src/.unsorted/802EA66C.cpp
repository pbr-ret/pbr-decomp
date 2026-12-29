// Imported from SMGCommunity/Petari (CC0), src/RVL_SDK/nand/NANDCheck.c; only USER_DIR_LIST and nandCheck
// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/nand/NANDCheck.c; only the computation of the free space
// The rest of the two functions is written from the assembly.
#include ".unsorted/802EA66C.hpp"

#include <private/nand.h>
#include <revolution/os.h>

enum {
    // What nandUserAreaCallback gives once it has added up the directories.
    STATE_CHECK          = 20,
    STATE_AVAILABLE_AREA = 21,
};

enum {
    MAX_HOME_BLOCKS = 0x400,
    MAX_HOME_INODES = 0x21,
};

extern "C" {

static void nandUserAreaCallback(ISFSError result, void *arg);

/* 0x80445800 */ static const char *USER_DIR_LIST[] = {
    "/meta",
    "/ticket",
    "/title/00010000",
    "/title/00010001",
    "/title/00010003",
    "/title/00010004",
    "/title/00010005",
    "/title/00010006",
    "/title/00010007",
    "/shared2/title",
    NULL,
};

static inline u32
nandCheck(u32 reqBlocks, u32 reqInodes, u32 homeBlocks, u32 homeInodes, u32 userBlocks, u32 userInodes) {
    u32 answer = NAND_CHECK_SUCCESS;

    if (homeBlocks + reqBlocks > MAX_HOME_BLOCKS) {
        answer |= NAND_CHECK_HOME_INSSPACE;
    }
    if (homeInodes + reqInodes > MAX_HOME_INODES) {
        answer |= NAND_CHECK_HOME_INSINODE;
    }
    if (userBlocks + reqBlocks > NAND_MAX_USER_BLOCKS) {
        answer |= NAND_CHECK_SYS_INSSPACE;
    }
    if (userInodes + reqInodes > NAND_MAX_USER_INODES) {
        answer |= NAND_CHECK_SYS_INSINODE;
    }

    return answer;
}

// TODO Asynchronous version of NANDCheck: checks that the home directory and the user area have room for the request.
s32 fn_802EA66C(u32 reqBlocks, u32 reqInodes, u32 *answer, NANDCallback callback, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return NAND_RESULT_FATAL_ERROR;
    }

    block->callback = callback;
    block->reqBlocks = reqBlocks;
    block->reqInodes = reqInodes;
    block->answer = answer;
    block->userBlocks = 0;
    block->userInodes = 0;
    block->workBlocks = 0;
    block->workInodes = 0;
    block->dir = USER_DIR_LIST;
    block->state = STATE_CHECK;

    return nandConvertErrorCode(
        ISFS_GetUsageAsync(nandGetHomeDir(), &block->homeBlocks, &block->homeInodes, nandUserAreaCallback, block));
}

static void nandUserAreaCallback(ISFSError result, void *arg) {
    NANDCommandBlock *block = (NANDCommandBlock *)arg;

    if (result == ISFS_ERROR_OK || result == ISFS_ERROR_NOEXISTS) {
        const char *dir = *block->dir;

        if (result == ISFS_ERROR_OK) {
            block->userBlocks += block->workBlocks;
            block->userInodes += block->workInodes;
        }

        if (dir != NULL) {
            block->dir++;
            result = ISFS_GetUsageAsync(dir, &block->workBlocks, &block->workInodes, nandUserAreaCallback, arg);
            if (result != ISFS_ERROR_OK) {
                block->callback(nandConvertErrorCode(result), block);
            }
        } else if (block->state == STATE_CHECK) {
            *block->answer = nandCheck(block->reqBlocks,
                                       block->reqInodes,
                                       block->homeBlocks,
                                       block->homeInodes,
                                       block->userBlocks,
                                       block->userInodes);
            block->callback(nandConvertErrorCode(ISFS_ERROR_OK), block);
        } else if (block->state == STATE_AVAILABLE_AREA) {
            u32 userBlocks = NAND_MAX_USER_BLOCKS < block->userBlocks ? 0 : NAND_MAX_USER_BLOCKS - block->userBlocks;
            u32 userInodes = NAND_MAX_USER_INODES < block->userInodes ? 0 : NAND_MAX_USER_INODES - block->userInodes;
            u32 homeBlocks = MAX_HOME_BLOCKS < block->homeBlocks ? 0 : MAX_HOME_BLOCKS - block->homeBlocks;
            u32 homeInodes = MAX_HOME_INODES < block->homeInodes ? 0 : MAX_HOME_INODES - block->homeInodes;

            *(u32 *)block->bytes = userBlocks < homeBlocks ? userBlocks : homeBlocks;
            *(u32 *)block->inodes = userInodes < homeInodes ? userInodes : homeInodes;
            block->callback(nandConvertErrorCode(ISFS_ERROR_OK), block);
        } else {
            OSReport("Illegal status is detected at %s()", __FUNCTION__);
            block->callback(nandConvertErrorCode(ISFS_ERROR_UNKNOWN), block);
        }
    } else {
        block->callback(nandConvertErrorCode(result), block);
    }
}

} // extern "C"
