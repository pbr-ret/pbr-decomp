#include "ds/field_battle_data_transfer.hpp"

#include ".unsorted/8016A25C.hpp"
#include "ds/DSbridge.hpp"
#include "ds/party.hpp"
#include "ds/trainer_info.hpp"

#include <cstring>

FieldBattleDTO *FieldBattleDTO_New(u32 heapId, u32 battleType, u32 arg2, u32 arg3, u32 arg4) {
    FieldBattleDTO *dto = (FieldBattleDTO *)fn_8016DF70(heapId, sizeof(FieldBattleDTO));
    s32 i;
    memset(dto, 0, sizeof(FieldBattleDTO));
    dto->battleType = battleType;
    dto->battleStatusMask = 0;
    dto->resultMask = 0;
    dto->background = 0;
    dto->terrain = arg4;
    dto->rulesetMask = arg3;
    dto->timeOfDay = 0;
    dto->fieldWeather = arg2;
    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->parties[i] = Party_New(heapId);
    }
    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->trainerInfo[i] = TrainerInfo_New(heapId);
    }
    dto->bag = Bag_New(heapId);
    dto->pokedex = 0;
    dto->bagCursor = 0;
    return dto;
}
