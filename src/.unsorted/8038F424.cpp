#include ".unsorted/8038F424.hpp"

#include "decomp.h"

// TODO Each class was probably a source file of its own: the getters that return 0.0f belong to four classes, and each
// class has its own copy of the constant.
// TODO fn_8038F424, the first function of this unit, is not written: it is the implicit destructor of Unk8063CE34,
// which the compiler emits after the static initializer of 8038F1CC.

// Turns a pointer that holds an offset from base into an address.
template <typename T>
static inline void AddBase(T *&pointer, u32 base) {
    pointer = (T *)((u32)pointer + base);
}

Unk8038F600::Unk8038F600(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8038F6A0(data);
    }
}

Unk8038F600::~Unk8038F600() {
    if (mData != NULL) {
        fn_8038F804();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8038F600::fn_8038F6A0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8038F838)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk8038F600::fn_8038F804() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk8038F838 *Unk8038F600::fn_8038F838(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8038F838 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8017F2A8, fn_8017F2F0 and 2 other functions.
u32 Unk8038F600::fn_8038F86C(s32 rowIndex) {
    Unk8038F838 *row = fn_8038F838(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

Unk8038F8A0::Unk8038F8A0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8038F940(data);
    }
}

Unk8038F8A0::~Unk8038F8A0() {
    if (mData != NULL) {
        fn_8038FAA4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8038F8A0::fn_8038F940(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8038F940)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk8038F8A0::fn_8038FAA4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

Unk8038FAD8::Unk8038FAD8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8038FB78(data);
    }
}

Unk8038FAD8::~Unk8038FAD8() {
    if (mData != NULL) {
        fn_8038FCDC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8038FAD8::fn_8038FB78(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8038FD10)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk8038FAD8::fn_8038FCDC() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk8038FD10 *Unk8038FAD8::fn_8038FD10(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8038FD10 *>(mData->rows) + rowIndex;
}

// TODO Called by ItemTable_Load.
u16 Unk8038FAD8::fn_8038FD44(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->price;
    }
    return 0;
}

// TODO Called by fn_801B8074, fn_801C5F40 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FD78(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->holdEffect;
    }
    return 0;
}

// TODO Called by fn_801C5F84 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FDAC(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->effectParam;
    }
    return 0;
}

// TODO Called by fn_801BDB48 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FDE0(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->pluckEffect;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FE14(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->flingEffect;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FE48(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->flingPower;
    }
    return 0;
}

// TODO Called by fn_8017F5C8, fn_801A5328 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FE7C(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->naturalGiftPower;
    }
    return 0;
}

// TODO Called by fn_8017F464 and ItemTable_Load.
u32 Unk8038FAD8::fn_8038FEB0(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->naturalGiftType;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FEE8(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->preventToss;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FF20(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->canRegister;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FF58(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->fieldPocket;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FF90(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->battlePocket;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FFC8(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->fieldUseFunc;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FFFC(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->battleUseCategory;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_80390030(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->partyUse;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_80390064(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->_13;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_80390098(s32 rowIndex, u32 index) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->partyUseParamBytes)) {
        return 0;
    }
    return row->partyUseParamBytes[index];
}

// TODO Called by fn_80063B20, fn_800654FC and 6 other functions.
u16 Unk8038FAD8::fn_803900EC(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

Unk80390120::Unk80390120(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803901C0(data);
    }
}

Unk80390120::~Unk80390120() {
    if (mData != NULL) {
        fn_80390324();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80390120::fn_803901C0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80390358)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80390120::fn_80390324() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80390358 *Unk80390120::fn_80390358(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80390358 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80063B20, fn_800654FC and 2 other functions.
u16 Unk80390120::fn_8039038C(s32 rowIndex) {
    Unk80390358 *row = fn_80390358(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800FECF8 and fn_80177458.
u16 Unk80390120::fn_803903C0(s32 rowIndex) {
    Unk80390358 *row = fn_80390358(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

Unk803903F4::Unk803903F4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390494(data);
    }
}

Unk803903F4::~Unk803903F4() {
    if (mData != NULL) {
        fn_803905F8();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803903F4::fn_80390494(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8039062C)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803903F4::fn_803905F8() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk8039062C *Unk803903F4::fn_8039062C(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8039062C *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80100218 and fn_801C6A48.
u8 Unk803903F4::fn_80390660(s32 rowIndex, u32 index) {
    Unk8039062C *row = fn_8039062C(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

Unk803906B0::Unk803906B0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390750(data);
    }
}

Unk803906B0::~Unk803906B0() {
    if (mData != NULL) {
        fn_803908B4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803906B0::fn_80390750(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803908E8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803906B0::fn_803908B4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803908E8 *Unk803906B0::fn_803908E8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803908E8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8005B6D4, fn_8005B95C and fn_8005BCA0.
u16 Unk803906B0::fn_8039091C(s32 rowIndex) {
    Unk803908E8 *row = fn_803908E8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8005CA00 and fn_8005CB24.
u16 Unk803906B0::fn_80390950(s32 rowIndex) {
    Unk803908E8 *row = fn_803908E8(rowIndex);
    if (row != NULL) {
        return row->_04_16;
    }
    return 0;
}

// TODO Called by fn_8008D5D8 and fn_800D7704.
u32 Unk803906B0::fn_80390988(s32 rowIndex) {
    Unk803908E8 *row = fn_803908E8(rowIndex);
    if (row != NULL) {
        return row->_04_31;
    }
    return 0;
}

Unk803909C0::Unk803909C0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390A60(data);
    }
}

Unk803909C0::~Unk803909C0() {
    if (mData != NULL) {
        fn_80390BC4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803909C0::fn_80390A60(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80390BF8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803909C0::fn_80390BC4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80390BF8 *Unk803909C0::fn_80390BF8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80390BF8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800AAE4C and fn_800B9BC8.
u32 Unk803909C0::fn_80390C2C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_800B6ED4, fn_800B7A24 and fn_800E5674.
u16 Unk803909C0::fn_80390C48(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390C7C(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6a;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390CB0(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6b;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390CE4(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6c;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390D18(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6d;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390D4C(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6e;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390D80(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6f;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390DB4(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_70;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390DE8(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_71;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390E1C(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_72;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390E50(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_73;
    }
    return 0;
}

// TODO Called by fn_800B6ED4, fn_800B7A24 and fn_800E5674.
u16 Unk803909C0::fn_80390E84(s32 rowIndex, u32 index) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

// TODO Called by fn_800AAE4C and fn_800ABAFC.
u8 Unk803909C0::fn_80390EDC(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_74;
    }
    return 0;
}

Unk80390F10::Unk80390F10(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390FB0(data);
    }
}

Unk80390F10::~Unk80390F10() {
    if (mData != NULL) {
        fn_80391114();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80390F10::fn_80390FB0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80391148)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80390F10::fn_80391114() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80391148 *Unk80390F10::fn_80391148(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80391148 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8003E434 and fn_8003E544.
u32 Unk80390F10::fn_8039117C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003E544.
u16 Unk80390F10::fn_80391198(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_8003E544.
u8 Unk80390F10::fn_803911CC(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_800137EC and fn_8003E610.
u32 Unk80390F10::fn_80391200(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_00_0;
    }
    return 0;
}

// TODO Called by fn_8003E544.
u8 Unk80390F10::fn_80391238(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_00_5;
    }
    return 0;
}

// TODO Called by fn_8003E750.
u8 Unk80390F10::fn_80391270(s32 rowIndex, u32 index) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_19)) {
        return 0;
    }
    return row->_19[index];
}

// TODO Called by fn_8003E434 and fn_8003E7C4.
u8 Unk80390F10::fn_803912C4(s32 rowIndex, u32 index) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_32)) {
        return 0;
    }
    return row->_32[index];
}

// TODO Called by fn_8003E698.
u32 Unk80390F10::fn_80391318(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8003E6E0.
u32 Unk80390F10::fn_8039134C(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8003E6E0.
u32 Unk80390F10::fn_80391380(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_8003D2A0.
f32 Unk80390F10::fn_803913B4(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0.0f;
}

Unk803913E8::Unk803913E8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80391488(data);
    }
}

Unk803913E8::~Unk803913E8() {
    if (mData != NULL) {
        fn_803915EC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803913E8::fn_80391488(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80391488)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803913E8::fn_803915EC() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

Unk80391620::Unk80391620(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803916C0(data);
    }
}

Unk80391620::~Unk80391620() {
    if (mData != NULL) {
        fn_80391824();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80391620::fn_803916C0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80391858)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80391620::fn_80391824() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80391858 *Unk80391620::fn_80391858(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80391858 *>(mData->rows) + rowIndex;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_8039188C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseHP;
    }
    return 0;
}

// TODO Called by fn_801802D0, fn_801C24B4 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_803918C0(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseAttack;
    }
    return 0;
}

// TODO Called by fn_801C24B4 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_803918F4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseDefense;
    }
    return 0;
}

// TODO Called by fn_80180380 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391928(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseSpeed;
    }
    return 0;
}

// TODO Called by fn_80180328 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_8039195C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseSpAttack;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391990(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseSpDefense;
    }
    return 0;
}

// TODO Called by fn_800137EC, fn_80056F68 and 3 other functions.
u8 Unk80391620::fn_803919C4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->types[0];
    }
    return 0;
}

// TODO Called by fn_800137EC, fn_80056F68 and 3 other functions.
u8 Unk80391620::fn_803919F8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->types[1];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391A2C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->catchRate;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391A60(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseExpReward;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391A94(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->hpYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391ACC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->attackYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391B04(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->defenseYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391B3C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->speedYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391B74(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->spAttackYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391BAC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->spDefenseYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u16 Unk80391620::fn_80391BE4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->wildHeldItems[0];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u16 Unk80391620::fn_80391C18(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->wildHeldItems[1];
    }
    return 0;
}

// TODO Called by fn_80177F88, fn_801C5D88 and 2 other functions.
u8 Unk80391620::fn_80391C4C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->genderRatio;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391C80(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->hatchCycles;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391CB4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseFriendship;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391CE8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->expRate;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391D1C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->eggGroups[0];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391D50(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->eggGroups[1];
    }
    return 0;
}

// TODO Called by fn_8017F9F0, fn_80180618 and 4 other functions.
u8 Unk80391620::fn_80391D84(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->abilities[0];
    }
    return 0;
}

// TODO Called by fn_8017F9F0, fn_80180618 and 4 other functions.
u8 Unk80391620::fn_80391DB8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->abilities[1];
    }
    return 0;
}

// TODO Called by fn_8003E660, fn_8019EC90 and 3 other functions.
u16 Unk80391620::fn_80391DEC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->weight;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391E20(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->greatMarshFleeRate;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391E54(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->bodyColor;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391E8C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->flipSprite;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391EC4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[0];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391EF8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[1];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391F2C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[2];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391F60(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[3];
    }
    return 0;
}

// TODO Called by fn_80056CC4, fn_80056D78 and 10 other functions.
u16 Unk80391620::fn_80391F94(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_8017C8FC.
u16 Unk80391620::fn_80391FC8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->_1a;
    }
    return 0;
}

// TODO Called by fn_800137EC.
u16 Unk80391620::fn_80391FFC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}

Unk80392030::Unk80392030(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803920D0(data);
    }
}

Unk80392030::~Unk80392030() {
    if (mData != NULL) {
        fn_80392234();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80392030::fn_803920D0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80392268)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80392030::fn_80392234() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80392268 *Unk80392030::fn_80392268(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80392268 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800F72F0.
u16 Unk80392030::fn_8039229C(s32 rowIndex, u32 index) {
    Unk80392268 *row = fn_80392268(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._04;
}

Unk803922F4::Unk803922F4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80392394(data);
    }
}

Unk803922F4::~Unk803922F4() {
    if (mData != NULL) {
        fn_803924F8();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803922F4::fn_80392394(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8039252C)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803922F4::fn_803924F8() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk8039252C *Unk803922F4::fn_8039252C(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8039252C *>(mData->rows) + rowIndex;
}

// TODO Called by Pokemon_LoadExperienceTableOf.
u32 Unk803922F4::fn_80392560(s32 rowIndex, u32 index) {
    Unk8039252C *row = fn_8039252C(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->exp)) {
        return 0;
    }
    return row->exp[index];
}

Unk803925B4::Unk803925B4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80392654(data);
    }
}

Unk803925B4::~Unk803925B4() {
    if (mData != NULL) {
        fn_803927B8();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803925B4::fn_80392654(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803927EC)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803925B4::fn_803927B8() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803927EC *Unk803925B4::fn_803927EC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803927EC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_803DCD20.
u8 Unk803925B4::fn_80392820(s32 rowIndex, u32 index) {
    Unk803927EC *row = fn_803927EC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->moves)) {
        return 0;
    }
    return row->moves[index].level;
}

// TODO Called by fn_80178E10 and fn_803DCD20.
u16 Unk803925B4::fn_80392878(s32 rowIndex, u32 index) {
    Unk803927EC *row = fn_803927EC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->moves)) {
        return 0;
    }
    return row->moves[index].move;
}

Unk803928CC::Unk803928CC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039296C(data);
    }
}

Unk803928CC::~Unk803928CC() {
    if (mData != NULL) {
        fn_80392AD0();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803928CC::fn_8039296C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80392B04)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803928CC::fn_80392AD0() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80392B04 *Unk803928CC::fn_80392B04(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80392B04 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_801C6728, fn_801C67D8 and 3 other functions.
u16 Unk803928CC::fn_80392B38(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->effect;
    }
    return 0;
}

// TODO Called by fn_80100218, fn_8019A214 and 3 other functions.
u8 Unk803928CC::fn_80392B6C(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->moveClass;
    }
    return 0;
}

// TODO Called by fn_80017E00, fn_80068338 and 6 other functions.
u8 Unk803928CC::fn_80392BA0(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->power;
    }
    return 0;
}

// TODO Called by fn_800138FC, fn_8001A56C and 9 other functions.
u8 Unk803928CC::fn_80392BD4(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->type;
    }
    return 0;
}

// TODO Called by fn_80068338, fn_8010086C and 4 other functions.
u8 Unk803928CC::fn_80392C08(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->accuracy;
    }
    return 0;
}

// TODO Called by fn_800195A8, fn_8001A56C and 2 other functions.
u8 Unk803928CC::fn_80392C3C(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->pp;
    }
    return 0;
}

// TODO Called by fn_801C673C and MoveTable_LoadEntry.
u8 Unk803928CC::fn_80392C70(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->effectChance;
    }
    return 0;
}

// TODO Called by fn_80017E00, fn_801A6284 and 2 other functions.
u16 Unk803928CC::fn_80392CA4(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->range;
    }
    return 0;
}

// TODO Called by fn_801B79F0, fn_801C6678 and MoveTable_LoadEntry.
u8 Unk803928CC::fn_80392CD8(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->priority;
    }
    return 0;
}

// TODO Called by MoveTable_LoadEntry.
u8 Unk803928CC::fn_80392D0C(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->flags;
    }
    return 0;
}

// TODO Called by fn_8005F9BC, fn_80063B20 and 7 other functions.
u16 Unk803928CC::fn_80392D40(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8010086C and fn_80177458.
u16 Unk803928CC::fn_80392D74(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_0a;
    }
    return 0;
}

// TODO Called by fn_80068338.
u16 Unk803928CC::fn_80392DA8(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_80100218.
u8 Unk803928CC::fn_80392DDC(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_16;
    }
    return 0;
}

Unk80392E10::Unk80392E10(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80392E50(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80392E10::fn_80392E50(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80392FB4)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80392FB4 *Unk80392E10::fn_80392FB4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80392FB4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8000B170, fn_8000B210 and 7 other functions.
s16 Unk80392E10::fn_80392FE8(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8000BCA4.
s16 Unk80392E10::fn_8039301C(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_8000B030 and fn_8000B210.
u8 Unk80392E10::fn_80393050(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8000AFE0 and fn_8000B210.
u8 Unk80392E10::fn_80393084(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}

Unk803930B8::Unk803930B8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803930F8(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk803930B8::fn_803930F8(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803930F8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

Unk8039325C::Unk8039325C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039329C(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk8039325C::fn_8039329C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80393400)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80393400 *Unk8039325C::fn_80393400(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80393400 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8000B030 and fn_8000BBB4.
u8 Unk8039325C::fn_80393434(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_34;
    }
    return 0;
}

// TODO Called by fn_8000B030.
f32 Unk8039325C::fn_80393468(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0.0f;
}

// TODO Called by fn_8000B030 and fn_8000BC20.
f32 Unk8039325C::fn_8039349C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0.0f;
}

// TODO Called by fn_8000B030 and fn_8000B914.
u8 Unk8039325C::fn_803934D0(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_35;
    }
    return 0;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393504(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393538(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_8039356C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803935A0(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803935D4(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393608(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_8039363C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_20;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393670(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_24;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803936A4(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_28;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803936D8(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_2c;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_8039370C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_30;
    }
    return 0.0f;
}

Unk80393740::Unk80393740(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80393780(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80393740::fn_80393780(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803938E4)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk803938E4 *Unk80393740::fn_803938E4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803938E4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8000CD70, fn_8000D8AC and 4 other functions.
u8 Unk80393740::fn_80393918(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2a;
    }
    return 0;
}

// TODO Called by fn_8000CD70, fn_8000D8AC and 4 other functions.
s16 Unk80393740::fn_8039394C(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80023E28.
u8 Unk80393740::fn_80393980(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2b;
    }
    return 0;
}

// TODO Called by fn_800210FC.
u8 Unk80393740::fn_803939B4(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2c;
    }
    return 0;
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_803939E8(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393A40(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2d;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393A74(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_2e)) {
        return 0;
    }
    return row->_2e[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393AC8(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393B20(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_32;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393B54(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_33)) {
        return 0;
    }
    return row->_33[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393BA8(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_12)) {
        return 0;
    }
    return row->_12[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393C00(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_37;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393C34(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_38)) {
        return 0;
    }
    return row->_38[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393C88(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_1a)) {
        return 0;
    }
    return row->_1a[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393CE0(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_3c;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393D14(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_3d)) {
        return 0;
    }
    return row->_3d[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393D68(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_22)) {
        return 0;
    }
    return row->_22[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393DC0(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_41;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393DF4(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_42)) {
        return 0;
    }
    return row->_42[index];
}

Unk80393E48::Unk80393E48(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80393E88(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80393E48::fn_80393E88(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80393FEC)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80393FEC *Unk80393E48::fn_80393FEC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80393FEC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk80393E48::fn_80394020(s32 rowIndex, u32 index) {
    Unk80393FEC *row = fn_80393FEC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk80393E48::fn_80394074(s32 rowIndex, u32 index) {
    Unk80393FEC *row = fn_80393FEC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

Unk803940CC::Unk803940CC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039410C(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk803940CC::fn_8039410C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80394270)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80394270 *Unk803940CC::fn_80394270(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80394270 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk803940CC::fn_803942A4(s32 rowIndex, u32 index) {
    Unk80394270 *row = fn_80394270(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk803940CC::fn_803942F8(s32 rowIndex, u32 index) {
    Unk80394270 *row = fn_80394270(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

Unk80394350::Unk80394350(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394390(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80394350::fn_80394390(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803944F4)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk803944F4 *Unk80394350::fn_803944F4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803944F4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk80394350::fn_80394528(s32 rowIndex, u32 index) {
    Unk803944F4 *row = fn_803944F4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk80394350::fn_8039457C(s32 rowIndex, u32 index) {
    Unk803944F4 *row = fn_803944F4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

Unk803945D4::Unk803945D4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394614(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk803945D4::fn_80394614(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80394778)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80394778 *Unk803945D4::fn_80394778(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80394778 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk803945D4::fn_803947AC(s32 rowIndex, u32 index) {
    Unk80394778 *row = fn_80394778(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk803945D4::fn_80394800(s32 rowIndex, u32 index) {
    Unk80394778 *row = fn_80394778(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

Unk80394858::Unk80394858(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394898(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80394858::fn_80394898(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803949FC)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk803949FC *Unk80394858::fn_803949FC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803949FC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk80394858::fn_80394A30(s32 rowIndex, u32 index) {
    Unk803949FC *row = fn_803949FC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk80394858::fn_80394A84(s32 rowIndex, u32 index) {
    Unk803949FC *row = fn_803949FC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

Unk80394ADC::Unk80394ADC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394B1C(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80394ADC::fn_80394B1C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80394C80)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80394C80 *Unk80394ADC::fn_80394C80(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80394C80 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80016EE0, fn_8001A56C and fn_800213D0.
s16 Unk80394ADC::fn_80394CB4(s32 rowIndex, u32 index) {
    Unk80394C80 *row = fn_80394C80(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_800213D0.
s16 Unk80394ADC::fn_80394D08(s32 rowIndex, u32 index) {
    Unk80394C80 *row = fn_80394C80(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

Unk80394D60::Unk80394D60(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394DA0(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80394D60::fn_80394DA0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80394F04)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Only called by the getters below.
Unk80394F04 *Unk80394D60::fn_80394F04(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80394F04 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024960.
s16 Unk80394D60::fn_80394F38(s32 rowIndex, u32 index) {
    Unk80394F04 *row = fn_80394F04(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

Unk80394F8C::Unk80394F8C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039502C(data);
    }
}

Unk80394F8C::~Unk80394F8C() {
    if (mData != NULL) {
        fn_80395190();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80394F8C::fn_8039502C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803951C4)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80394F8C::fn_80395190() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803951C4 *Unk80394F8C::fn_803951C4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803951C4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800BE000.
u8 Unk80394F8C::fn_803951F8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2e_0;
    }
    return 0;
}

// TODO Called by fn_800BD708, fn_800BE000 and 2 other functions.
u8 Unk80394F8C::fn_80395230(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2f_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395268(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2f_3;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_803952A0(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_30_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_803952D8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_30_3;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395310(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_31_0;
    }
    return 0;
}

// TODO Called by fn_800E5E48.
u8 Unk80394F8C::fn_80395348(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_31_3;
    }
    return 0;
}

// TODO Called by fn_800E8AA0, fn_800E8B74 and 6 other functions.
u8 Unk80394F8C::fn_80395380(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_31_4;
    }
    return 0;
}

// TODO Called by fn_800E9330.
u8 Unk80394F8C::fn_803953B8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_32_0;
    }
    return 0;
}

// TODO Called by fn_800E8AA0, fn_800E8B74 and 6 other functions.
u8 Unk80394F8C::fn_803953F0(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_32_5;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_80395428(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_8039545C(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395490(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_33_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803954C8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803954FC(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395530(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_34_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_80395568(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_8039559C(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_803955D0(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_35_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_80395608(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_8039563C(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395670(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_36_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803956A8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_20;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803956DC(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_24;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395710(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_37_0;
    }
    return 0;
}

// TODO Called by fn_800E2950 and fn_800E43D0.
u8 Unk80394F8C::fn_80395748(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_38_0;
    }
    return 0;
}

// TODO Called by fn_800BE000, fn_800C2A18 and 2 other functions.
u16 Unk80394F8C::fn_80395780(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_28;
    }
    return 0;
}

// TODO Called by fn_800BE000 and fn_800E8DAC.
u16 Unk80394F8C::fn_803957B4(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2a;
    }
    return 0;
}

// TODO Called by fn_800E8B74.
u16 Unk80394F8C::fn_803957E8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2c;
    }
    return 0;
}

Unk8039581C::Unk8039581C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803958BC(data);
    }
}

Unk8039581C::~Unk8039581C() {
    if (mData != NULL) {
        fn_80395A20();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8039581C::fn_803958BC(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80395A54)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk8039581C::fn_80395A20() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80395A54 *Unk8039581C::fn_80395A54(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80395A54 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8038F1CC.
u32 Unk8039581C::fn_80395A88() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003F29C, fn_8003F528 and 17 other functions.
u16 Unk8039581C::fn_80395AA4(s32 rowIndex) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800BE000, fn_800E43D0 and 10 other functions.
u16 Unk8039581C::fn_80395AD8(s32 rowIndex) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_8003F29C, fn_8003F528 and 8 other functions.
u16 Unk8039581C::fn_80395B0C(s32 rowIndex) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8038F1CC.
void Unk8039581C::fn_80395B40(s32 rowIndex, u16 value) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        row->_04 = value;
    }
}

Unk80395B78::Unk80395B78(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80395C18(data);
    }
}

Unk80395B78::~Unk80395B78() {
    if (mData != NULL) {
        fn_80395D7C();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80395B78::fn_80395C18(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80395DB0)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80395B78::fn_80395D7C() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80395DB0 *Unk80395B78::fn_80395DB0(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80395DB0 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395DE4() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003D0C0, fn_8003D32C and 6 other functions.
u32 Unk80395B78::fn_80395E00(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_00_0;
    }
    return 0;
}

// TODO Called by fn_8003D0C0, fn_8003F29C and 15 other functions.
u32 Unk80395B78::fn_80395E38(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_00_1;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395E70(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395EA4(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395ED8(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395F0C(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_80395F40(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_14)) {
        return 0;
    }
    return row->_14[index];
}

// TODO Called by fn_8003EDEC and fn_8003F6F4.
u8 Unk80395B78::fn_80395F94(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_28)) {
        return 0;
    }
    return row->_28[index];
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_80395FE8(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_2c)) {
        return 0;
    }
    return row->_2c[index];
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_8039603C(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_34)) {
        return 0;
    }
    return row->_34[index];
}

// TODO Called by fn_8003EDEC and fn_8003F6F4.
u8 Unk80395B78::fn_80396090(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_48)) {
        return 0;
    }
    return row->_48[index];
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_803960E4(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_4c)) {
        return 0;
    }
    return row->_4c[index];
}

Unk80396138::Unk80396138(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803961D8(data);
    }
}

Unk80396138::~Unk80396138() {
    if (mData != NULL) {
        fn_8039633C();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396138::fn_803961D8(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80396370)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80396138::fn_8039633C() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80396370 *Unk80396138::fn_80396370(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80396370 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800D94AC, fn_800E1020 and 3 other functions.
u16 Unk80396138::fn_803963A4(s32 rowIndex) {
    Unk80396370 *row = fn_80396370(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800E5674.
u16 Unk80396138::fn_803963D8(s32 rowIndex, u32 index) {
    Unk80396370 *row = fn_80396370(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

Unk80396430::Unk80396430(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803964D0(data);
    }
}

Unk80396430::~Unk80396430() {
    if (mData != NULL) {
        fn_80396634();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396430::fn_803964D0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80396668)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80396430::fn_80396634() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80396668 *Unk80396430::fn_80396668(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80396668 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80162790, fn_8016281C and fn_8016289C.
u32 Unk80396430::fn_8039669C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_80162790, fn_80162940 and fn_80162A90.
u8 Unk80396430::fn_803966B8(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8016281C and fn_8016289C.
u32 Unk80396430::fn_803966EC(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80162940 and fn_80162A90.
u32 Unk80396430::fn_80396720(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_80162790.
void Unk80396430::fn_80396754(s32 rowIndex, u32 value) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        row->_04 = value;
    }
}

// TODO Called by fn_8016289C.
u8 Unk80396430::fn_8039678C(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_09;
    }
    return 0;
}

Unk803967C0::Unk803967C0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80396860(data);
    }
}

Unk803967C0::~Unk803967C0() {
    if (mData != NULL) {
        fn_803969C4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803967C0::fn_80396860(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803969F8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803967C0::fn_803969C4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803969F8 *Unk803967C0::fn_803969F8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803969F8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8005C06C, fn_8005C2F4 and fn_8005C5DC.
u16 Unk803967C0::fn_80396A2C(s32 rowIndex) {
    Unk803969F8 *row = fn_803969F8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8005CCD4.
u16 Unk803967C0::fn_80396A60(s32 rowIndex) {
    Unk803969F8 *row = fn_803969F8(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}

Unk80396A94::Unk80396A94(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80396B34(data);
    }
}

Unk80396A94::~Unk80396A94() {
    if (mData != NULL) {
        fn_80396C98();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396A94::fn_80396B34(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80396CCC)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80396A94::fn_80396C98() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80396CCC *Unk80396A94::fn_80396CCC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80396CCC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800257F0 and fn_801698C0.
u32 Unk80396A94::fn_80396D00(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396D34(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396D68(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_800257F0 and fn_801698C0.
u32 Unk80396A94::fn_80396D9C(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396DD0(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396E04(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396E38(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396E6C(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}

Unk80396EA0::Unk80396EA0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80396F40(data);
    }
}

Unk80396EA0::~Unk80396EA0() {
    if (mData != NULL) {
        fn_803970A4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396EA0::fn_80396F40(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803970D8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80396EA0::fn_803970A4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803970D8 *Unk80396EA0::fn_803970D8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803970D8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_8039710C(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397140(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397174(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_803971A8(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_803971DC(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397210(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397244(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u8 Unk80396EA0::fn_80397278(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_28;
    }
    return 0;
}

// TODO Called by fn_800257F0.
f32 Unk80396EA0::fn_803972AC(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0.0f;
}

// TODO Called by fn_800257F0.
f32 Unk80396EA0::fn_803972E0(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_20;
    }
    return 0.0f;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397314(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_24;
    }
    return 0;
}

Unk80397348::Unk80397348(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803973E8(data);
    }
}

Unk80397348::~Unk80397348() {
    if (mData != NULL) {
        fn_8039754C();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80397348::fn_803973E8(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80397580)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80397348::fn_8039754C() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80397580 *Unk80397348::fn_80397580(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80397580 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_801A919C, fn_801A94C8 and 4 other functions.
u16 Unk80397348::fn_803975B4(s32 rowIndex) {
    Unk80397580 *row = fn_80397580(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_801C6780.
u8 Unk80397348::fn_803975E8(s32 rowIndex, u32 index) {
    Unk80397580 *row = fn_80397580(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

// TODO Called by fn_8017F6F0.
u8 Unk80397348::fn_8039763C(s32 rowIndex) {
    Unk80397580 *row = fn_80397580(rowIndex);
    if (row != NULL) {
        return row->_05;
    }
    return 0;
}

Unk80397670::Unk80397670(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80397710(data);
    }
}

Unk80397670::~Unk80397670() {
    if (mData != NULL) {
        fn_80397874();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80397670::fn_80397710(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803978A8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80397670::fn_80397874() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803978A8 *Unk80397670::fn_803978A8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803978A8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800A04EC, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_803978DC(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_800A04EC and 2 other functions.
u16 Unk80397670::fn_80397910(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_800A04EC and 2 other functions.
u16 Unk80397670::fn_80397944(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_80397978(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_803979AC(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_803979E0(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0a;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397A14(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_0;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397A4C(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_1;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397A84(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_2;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397ABC(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_3;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397AF4(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_4;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397B2C(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_5;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397B64(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_6;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397B9C(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_7;
    }
    return 0;
}

// TODO Called by fn_80089F50.
u32 Unk80397670::fn_80397BD4(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_9;
    }
    return 0;
}

Unk80397C0C::Unk80397C0C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80397CAC(data);
    }
}

Unk80397C0C::~Unk80397C0C() {
    if (mData != NULL) {
        fn_80397E10();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80397C0C::fn_80397CAC(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80397E44)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80397C0C::fn_80397E10() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80397E44 *Unk80397C0C::fn_80397E44(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80397E44 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80178494.
u16 Unk80397C0C::fn_80397E78(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_30;
    }
    return 0;
}

// TODO Called by fn_80178494.
u8 Unk80397C0C::fn_80397EAC(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_4a;
    }
    return 0;
}

// TODO Called by fn_80089F50.
u8 Unk80397C0C::fn_80397EE0(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_4b)) {
        return 0;
    }
    return row->_4b[index];
}

// TODO Called by fn_8008AF50 and fn_8017AC3C.
u16 Unk80397C0C::fn_80397F34(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_36)) {
        return 0;
    }
    return row->_36[index];
}

// TODO Called by fn_8017AC3C.
u8 Unk80397C0C::fn_80397F8C(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_4d)) {
        return 0;
    }
    return row->_4d[index];
}

// TODO Called by fn_8008AEC0, fn_8017AB4C and fn_8017AC3C.
u8 Unk80397C0C::fn_80397FE0(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_4f;
    }
    return 0;
}

// TODO Called by fn_8017A330.
u8 Unk80397C0C::fn_80398014(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_51)) {
        return 0;
    }
    return row->_51[index];
}

// TODO Called by fn_8008B344 and fn_8008B3A8.
u16 Unk80397C0C::fn_80398068(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_3a;
    }
    return 0;
}

// TODO Called by fn_80177C24 and fn_8017A330.
u8 Unk80397C0C::fn_8039809C(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_54;
    }
    return 0;
}

// TODO Called by fn_8017AC3C.
u8 Unk80397C0C::fn_803980D0(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._0c;
}

// TODO Called by fn_80178494.
u32 Unk80397C0C::fn_80398128(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._00;
}

// TODO Called by fn_80178494.
u32 Unk80397C0C::fn_8039817C(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._04;
}

// TODO Called by fn_8016A25C.
u32 Unk80397C0C::fn_803981D4(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._08;
}

// TODO Called by fn_8008A2D4, fn_8008A390 and 3 other functions.
u32 Unk80397C0C::fn_8039822C(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_20)) {
        return 0;
    }
    return row->_20[index];
}

// TODO Called by fn_8016A25C and fn_8017AC3C.
u8 Unk80397C0C::fn_80398284(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_55;
    }
    return 0;
}

// TODO Called by fn_801787A8.
u8 Unk80397C0C::fn_803982B8(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_56;
    }
    return 0;
}

// TODO Called by fn_801787A8.
u8 Unk80397C0C::fn_803982EC(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_57)) {
        return 0;
    }
    return row->_57[index];
}

// TODO Called by fn_800834E0.
u16 Unk80397C0C::fn_80398340(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_48;
    }
    return 0;
}

Unk80398374::Unk80398374(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398414(data);
    }
}

Unk80398374::~Unk80398374() {
    if (mData != NULL) {
        fn_80398578();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80398374::fn_80398414(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803985AC)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80398374::fn_80398578() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803985AC *Unk80398374::fn_803985AC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803985AC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8005B6D4, fn_8005B95C and fn_8005BCA0.
u32 Unk80398374::fn_803985E0(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8005C06C, fn_8005C2F4 and fn_8005C5DC.
u32 Unk80398374::fn_80398614(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8005B6D4, fn_8005B95C and fn_8005BCA0.
u32 Unk80398374::fn_80398648(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8005C06C, fn_8005C2F4 and fn_8005C5DC.
u32 Unk80398374::fn_8039867C(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

Unk803986B0::Unk803986B0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398750(data);
    }
}

Unk803986B0::~Unk803986B0() {
    if (mData != NULL) {
        fn_803988B4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803986B0::fn_80398750(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803988E8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803986B0::fn_803988B4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803988E8 *Unk803986B0::fn_803988E8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803988E8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80178A00.
u32 Unk803986B0::fn_8039891C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_80178A00.
u16 Unk803986B0::fn_80398938(s32 rowIndex) {
    Unk803988E8 *row = fn_803988E8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80178A00.
u8 Unk803986B0::fn_8039896C(s32 rowIndex) {
    Unk803988E8 *row = fn_803988E8(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

Unk803989A0::Unk803989A0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398A40(data);
    }
}

Unk803989A0::~Unk803989A0() {
    if (mData != NULL) {
        fn_80398BA4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803989A0::fn_80398A40(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80398BD8)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803989A0::fn_80398BA4() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80398BD8 *Unk803989A0::fn_80398BD8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80398BD8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8013CDD4.
u32 Unk803989A0::fn_80398C0C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8013CDD4.
u16 Unk803989A0::fn_80398C28(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8013CDD4.
u16 Unk803989A0::fn_80398C5C(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8013BF84.
u16 Unk803989A0::fn_80398C90(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}

// TODO Called by fn_8013CDD4.
u16 Unk803989A0::fn_80398CC4(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

Unk80398CF8::Unk80398CF8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398D98(data);
    }
}

Unk80398CF8::~Unk80398CF8() {
    if (mData != NULL) {
        fn_80398EFC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80398CF8::fn_80398D98(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80398F30)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80398CF8::fn_80398EFC() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80398F30 *Unk80398CF8::fn_80398F30(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80398F30 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8013314C.
u32 Unk80398CF8::fn_80398F64() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8009E324, fn_8009E734 and 3 other functions.
u16 Unk80398CF8::fn_80398F80(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8013314C.
u8 Unk80398CF8::fn_80398FB4(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_b8;
    }
    return 0;
}

// TODO Called by fn_8009E324, fn_8009EBAC and 3 other functions.
u8 Unk80398CF8::fn_80398FE8(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_b9;
    }
    return 0;
}

// TODO Called by fn_8009E734 and fn_8009F0E0.
u16 Unk80398CF8::fn_8039901C(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399050(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_08)) {
        return 0;
    }
    return row->_08[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_803990A8(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_28)) {
        return 0;
    }
    return row->_28[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399100(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_48)) {
        return 0;
    }
    return row->_48[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399158(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_68)) {
        return 0;
    }
    return row->_68[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_803991B0(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_88)) {
        return 0;
    }
    return row->_88[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399208(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_a8)) {
        return 0;
    }
    return row->_a8[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399260(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_b0)) {
        return 0;
    }
    return row->_b0[index];
}

Unk803992B8::Unk803992B8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80399358(data);
    }
}

Unk803992B8::~Unk803992B8() {
    if (mData != NULL) {
        fn_803994BC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803992B8::fn_80399358(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803994F0)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803992B8::fn_803994BC() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803994F0 *Unk803992B8::fn_803994F0(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803994F0 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8017EF38.
u16 Unk803992B8::fn_80399524(s32 rowIndex, u32 index) {
    Unk803994F0 *row = fn_803994F0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_8017F9F0, fn_80180618 and fn_80182848.
u8 Unk803992B8::fn_80399578(s32 rowIndex) {
    Unk803994F0 *row = fn_803994F0(rowIndex);
    if (row != NULL) {
        return row->_2a;
    }
    return 0;
}

Unk803995AC::Unk803995AC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039964C(data);
    }
}

Unk803995AC::~Unk803995AC() {
    if (mData != NULL) {
        fn_803997B0();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803995AC::fn_8039964C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803997E4)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803995AC::fn_803997B0() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk803997E4 *Unk803995AC::fn_803997E4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803997E4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_80399818(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_8039984C(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_80399880(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_803998B4(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_803998E8(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_8039991C(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_80047504.
u8 Unk803995AC::fn_80399950(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}

// TODO Called by fn_80047504.
u8 Unk803995AC::fn_80399984(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_1d;
    }
    return 0;
}

// TODO Called by fn_80047504.
f32 Unk803995AC::fn_803999B8(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0.0f;
}

Unk803999EC::Unk803999EC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80399A8C(data);
    }
}

Unk803999EC::~Unk803999EC() {
    if (mData != NULL) {
        fn_80399BF0();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803999EC::fn_80399A8C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80399C24)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk803999EC::fn_80399BF0() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80399C24 *Unk803999EC::fn_80399C24(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80399C24 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_801C1688.
u8 Unk803999EC::fn_80399C58(s32 rowIndex, u32 index) {
    Unk80399C24 *row = fn_80399C24(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

Unk80399CA8::Unk80399CA8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80399D48(data);
    }
}

Unk80399CA8::~Unk80399CA8() {
    if (mData != NULL) {
        fn_80399EAC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80399CA8::fn_80399D48(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80399EE0)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80399CA8::fn_80399EAC() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80399EE0 *Unk80399CA8::fn_80399EE0(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80399EE0 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_80399F14() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003ECA4.
u8 Unk80399CA8::fn_80399F30(s32 rowIndex) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_80399F64(s32 rowIndex, u32 index) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._00;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_80399FB8(s32 rowIndex, u32 index) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._04;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_8039A010(s32 rowIndex, u32 index) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._08;
}
