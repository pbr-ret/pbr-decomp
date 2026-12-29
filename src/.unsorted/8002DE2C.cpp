#include ".unsorted/8002DE2C.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005CEAC.hpp"
#include ".unsorted/8006E554.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"

#include "common.hpp"

// The pages of the text that command 0x16 of fn_8002DE7C shows, each with its end mark.
/* 0x80474F38 */ u16 lbl_80474F38[2][0x80];
/* 0x80475138 */ u16 lbl_80475138[0x100];

// Whether the second page of the text is still to be shown
/* 0x8063E9F6 */ bool lbl_8063E9F6;
// Time for the first page, longer for a longer text; fn_80030070 counts it down but nothing tests it
/* 0x8063E9F8 */ f32 lbl_8063E9F8;
// Position of the text
/* 0x8063E9FC */ s32 lbl_8063E9FC;
/* 0x8063EA00 */ s32 lbl_8063EA00;
// Largest width and largest height of the two pages
/* 0x8063EA04 */ s16 lbl_8063EA04;
/* 0x8063EA06 */ s16 lbl_8063EA06;

// TODO Name; returns the message for the value 6, 7 or 0xD to 0x10 of fn_8003611C, or 0
u16 fn_8002DE2C(s32 arg0) {
    switch (arg0) {
        case 1:  return 0x27E6;
        case 2:  return 0x27E0;
        case 3:  return 0x27E5;
        case 4:  return 0x27E1;
        default: return 0;
    }
}

// TODO Name; runs a command of the battle windows
BOOL fn_8002DE7C(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return TRUE;
    }
    Unk8011C974 *info = fn_8011C974();
    GSvec position;
    GSvec rotation;
    GSvec scale;

    switch (command) {
        case 0x11:
            if (args[2].toInt() == 0) {
                fn_8006F13C();
            } else {
                fn_8006EFC8();
            }
            break;
        case 0x12: {
            const u16 *name = fn_80036068(battle);
            fn_8006F308();
            if (name != NULL) {
                fn_8006F168(name, 0.f, 0.f);
            }
            fn_80021EC4(fn_8000C7E8(), 1, 0);
            break;
        }
        case 0x17: fn_8006F34C(args[1].toInt(), args[3].toFloat(), args[2].toFloat(), FALSE, FALSE, FALSE); break;
        case 0x18: {
            u8 slot = args[2].toInt();
            result->setInt(0);
            u32 types[2];
            types[0] = (u16)fn_8003611C(battle, args[1].toInt(), 6);
            types[1] = (u16)fn_8003611C(battle, args[1].toInt(), 7);
            if (types[0] == 0 && types[1] != 0) {
                types[0] = types[1];
                types[1] = 0;
            }
            if (slot <= 1) {
                u16 message = fn_8002DE2C(types[slot]);
                if (message != 0) {
                    fn_8006F34C(message, args[4].toFloat(), args[3].toFloat(), FALSE, FALSE, TRUE);
                    result->setInt(1);
                }
            }
            break;
        }
        case 0x2B:
            result->setInt(0);
            fn_8006F34C(0x27E0, args[2].toFloat(), args[1].toFloat(), FALSE, FALSE, TRUE);
            result->setInt(1);
            break;
        case 0x26: {
            u32 type;
            int member = args[1].toInt();
            s32 slot = args[2].toInt();
            // TODO setInt(0) here swaps the loads of the two constants
            result->_0 = 1;
            result->_4.asInt = type = 0;
            if (slot < fn_8003611C(battle, member, 5)) {
                if (slot == 0) {
                    type = (u16)fn_8003611C(battle, member, 0xD);
                } else if (slot == 1) {
                    type = (u16)fn_8003611C(battle, member, 0xE);
                } else if (slot == 2) {
                    type = (u16)fn_8003611C(battle, member, 0xF);
                } else if (slot == 3) {
                    type = (u16)fn_8003611C(battle, member, 0x10);
                }
                u16 message = fn_8002DE2C(type);
                if (message != 0) {
                    fn_8006F34C(message, args[4].toFloat(), args[3].toFloat(), FALSE, FALSE, TRUE);
                    result->setInt(0);
                }
            }
            break;
        }
        case 0x24: {
            result->setInt(0);
            s32 slot = args[2].toInt();
            s32 member = args[1].toInt();
            u32 type;
            if (slot == 0) {
                type = (u16)fn_8003611C(battle, member, 6);
            } else {
                type = (u16)fn_8003611C(battle, member, 7);
            }
            u16 message = fn_8002DE2C(type);
            if (message != 0) {
                fn_8006F34C(message, 0.f, 0.f, args[3].toInt() != 0, FALSE, FALSE);
                result->setInt(1);
            }
            break;
        }
        case 0x13: {
            int member = args[1].toInt();
            s32 a = fn_8003611C(battle, member, 0);
            s32 b = fn_8003611C(battle, member, 1);
            if (args[2]._0 == 4) {
                position = *toVec(&args[2]);
            } else {
                position.set(0.f, 0.f, 0.f);
            }
            if (args[3]._0 == 4) {
                rotation = *toVec(&args[3]);
                rotation.x = DEG_TO_RAD * rotation.x;
                rotation.y = DEG_TO_RAD * rotation.y;
                rotation.z = DEG_TO_RAD * rotation.z;
            } else {
                rotation.set(0.f, 0.f, 0.f);
            }
            if (args[4]._0 == 4) {
                scale = *toVec(&args[4]);
            } else {
                scale.set(1.f, 1.f, 1.f);
            }
            s32 count = fn_8003611C(battle, member, 2);
            s32 index = fn_8003611C(battle, member, 3);
            if ((b >= 0 && b <= 0x12) || b == 0x20) {
                if (count != 0) {
                    fn_8006F648(position.x,
                                position.y,
                                rotation,
                                fn_8003611C(battle, member, 3),
                                count,
                                fn_8003611C(battle, member, 4),
                                a,
                                b,
                                scale);
                }
                fn_80036308(battle, member, 2, (u16)index);
            }
            break;
        }
        case 0x27: {
            int index = args[1].toInt();
            s32 a = fn_80036418(battle, index, 0);
            s32 b = fn_80036418(battle, index, 9);
            result->setInt(0);
            if (args[2]._0 == 4) {
                position = *toVec(&args[2]);
            } else {
                position.set(0.f, 0.f, 0.f);
            }
            if (args[3]._0 == 4) {
                rotation = *toVec(&args[3]);
                rotation.x = DEG_TO_RAD * rotation.x;
                rotation.y = DEG_TO_RAD * rotation.y;
                rotation.z = DEG_TO_RAD * rotation.z;
            } else {
                rotation.set(0.f, 0.f, 0.f);
            }
            if (args[4]._0 == 4) {
                scale = *toVec(&args[4]);
            } else {
                scale.set(1.f, 1.f, 1.f);
            }
            s32 current = fn_80036418(battle, index, 7);
            s32 count = fn_80036418(battle, index, 6);
            s32 kind = fn_80036418(battle, index, 2);
            if (kind == 1 || kind == 3) {
                if (count != 0) {
                    result->setInt(1);
                    fn_8006F648(position.x,
                                position.y,
                                rotation,
                                current,
                                count,
                                fn_80036418(battle, index, 8),
                                a,
                                b,
                                GSvec(1.f, 1.f, 1.f));
                }
                for (s32 i = 0; i < 4; i++) {
                    if (a == fn_8003611C(battle, i, 0)) {
                        fn_80036308(battle, i, 2, current);
                        break;
                    }
                }
            }
            break;
        }
        case 0x25: {
            int member = args[1].toInt();
            s32 a = fn_8003611C(battle, member, 0);
            s32 b = fn_8003611C(battle, member, 1);
            if (args[3]._0 == 4) {
                position = *toVec(&args[3]);
            } else {
                position.set(0.f, 0.f, 0.f);
            }
            if (args[4]._0 == 4) {
                rotation = *toVec(&args[4]);
                rotation.x = DEG_TO_RAD * rotation.x;
                rotation.y = DEG_TO_RAD * rotation.y;
                rotation.z = DEG_TO_RAD * rotation.z;
            } else {
                rotation.set(0.f, 0.f, 0.f);
            }
            if (args[5]._0 == 4) {
                scale = *toVec(&args[5]);
            } else {
                scale.set(1.f, 1.f, 1.f);
            }
            if ((b >= 0 && b <= 0x12) || b == 0x20) {
                s32 slot = args[2].toInt();
                s32 current;
                s32 count = fn_8003611C(battle, member, 2);
                switch (slot) {
                    case 0: current = fn_8003611C(battle, member, 3); break;
                    case 1: current = fn_8003611C(battle, member, 9); break;
                    case 2: current = fn_8003611C(battle, member, 0xA); break;
                    case 3: current = fn_8003611C(battle, member, 0xB); break;
                    case 4: current = fn_8003611C(battle, member, 0xC); break;
                }
                if (count != 0) {
                    fn_8006F648(position.x,
                                position.y,
                                rotation,
                                current,
                                count,
                                fn_8003611C(battle, member, 4),
                                a,
                                b,
                                GSvec(1.f, 1.f, 1.f));
                }
                fn_80036308(battle, member, 2, current);
            }
            break;
        }
        case 0x28: {
            int b = args[5].toInt();
            if (args[2]._0 == 4) {
                position = *toVec(&args[2]);
            } else {
                position.set(0.f, 0.f, 0.f);
            }
            if (args[3]._0 == 4) {
                rotation = *toVec(&args[3]);
                rotation.x = DEG_TO_RAD * rotation.x;
                rotation.y = DEG_TO_RAD * rotation.y;
                rotation.z = DEG_TO_RAD * rotation.z;
            } else {
                rotation.set(0.f, 0.f, 0.f);
            }
            if (args[4]._0 == 4) {
                scale = *toVec(&args[4]);
            } else {
                scale.set(1.f, 1.f, 1.f);
            }
            if ((b >= 0 && b <= 0x12) || b == 0x20) {
                fn_8006F648(position.x,
                            position.y,
                            rotation,
                            args[6].toInt(),
                            args[7].toInt(),
                            args[8].toInt(),
                            args[1].toInt(),
                            b,
                            GSvec(1.f, 1.f, 1.f));
            }
            break;
        }
        case 0x14: {
            const u16 *name = fn_80036068(battle);
            if (name != NULL) {
                fn_8015C308(0xF, name);
                fn_8025009C(0x2ED4, args[1].toInt(), args[2].toInt(), 0, 0, 0xFFFFFFFF, 0, 1);
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        }
        case 0x15: {
            s32 index = args[1].toInt();
            const u16 *name = fn_80035FB4(battle, index);
            if (name != NULL) {
                fn_8015C308(0xF, name);
                fn_8025009C(0x2ED4, args[2].toInt(), args[3].toInt(), 0, 0, 0xFFFFFFFF, 0, 1);
            }
            name = fn_80035FB4(battle, index + 1);
            result->setInt(name != NULL);
            break;
        }
        case 0x16: {
            s32 id = args[1].toInt();
            if (id != 0) {
                const u16 *text = fn_8016F628(id);
                if (text != NULL) {
                    fn_80177080(lbl_80475138, text, 0x80);
                    s32 length = 0;
                    lbl_8063E9FC = args[2].toInt() + 8;
                    lbl_8063EA00 = args[3].toInt() - 0x20;
                    s32 pages = fn_8002FC80(text, 0x100, &length);
                    fn_8015C308(0x10, lbl_80474F38[0]);
                    u32 size0 = fn_80250398(0x508A, 1, 0);
                    fn_8015C308(0x10, lbl_80474F38[1]);
                    u32 size1 = fn_80250398(0x508A, 1, 0);
                    fn_8015C308(0x10, lbl_80474F38[0]);
                    u32 message;
                    if (pages > 1) {
                        if (length <= 10) {
                            lbl_8063E9F8 = 1.4f;
                        } else {
                            if (length > 0x28) {
                                length = 0x28;
                            }
                            lbl_8063E9F8 = 1.4f + (length - 10) / 30.f;
                        }
                        lbl_8063E9F6 = true;
                        lbl_8063EA04 = (size0 & 0xFFFF) > (size1 & 0xFFFF) ? size0 & 0xFFFF : size1 & 0xFFFF;
                        lbl_8063EA06 = size0 >> 16 > size1 >> 16 ? size0 >> 16 : size1 >> 16;
                        message = 0x508B;
                    } else {
                        lbl_8063EA04 = size0;
                        lbl_8063EA06 = size0 >> 16;
                        message = 0x508A;
                    }
                    fn_802502D4(0x508A);
                    fn_802502D4(0x508B);
                    fn_802502D4(0x508C);
                    fn_8025009C(message,
                                args[2].toInt() + 8,
                                args[3].toInt() - 0x20,
                                lbl_8063EA04,
                                lbl_8063EA06,
                                0xFFFFFFFF,
                                0,
                                1);
                    fn_80021EC4(fn_8000C7E8(), 3, args[1].toInt());
                }
            }
            break;
        }
        case 0x19: {
            u32 a;
            if (args[1].toInt() == -1) {
                a = lbl_8063F640->fn_8022683C();
            } else {
                a = args[1].toInt();
            }
            u32 b;
            if (args[2].toInt() == -1) {
                b = info->_0016;
            } else {
                b = args[2].toInt();
            }
            fn_800726AC(a, b);
            break;
        }
        case 0x1A: result->setInt(fn_800728C4() != FALSE); break;
        case 0x1B: fn_800728DC(args[1].toInt() == -1 ? info->_0016 : args[1].toInt()); break;
        case 0x1C: result->setInt(fn_80072908()); break;
        case 0x1D: fn_8007295C(args[1].toInt()); break;
        case 0x1F: fn_80072CF0(args[1].toInt()); break;
        case 0x29: result->setInt(fn_80073618()); break;
        case 0x20: fn_8007374C(args[1].toInt()); break;
        case 0x21: {
            u32 kind = args[2].toInt();
            s32 index = args[3].toInt();
            const u16 *name = NULL;
            const Unk80036D14 *entry = NULL;
            if (kind == 2) {
                entry = fn_80036D78(battle, index);
                if (entry != NULL) {
                    name = entry->_12;
                }
            } else if (kind == 3) {
                entry = fn_80036D14(battle, index);
                if (entry != NULL) {
                    name = entry->_12;
                }
            }
            fn_80073DFC(args[1].toInt() & 0x7F, kind, name);
            if ((kind == 2 || kind == 3) && entry != NULL) {
                fn_80021EC4(fn_8000C7E8(),
                            2,
                            entry->_00 | (kind & 0xF) << 16 | (index & 0xF) << 24 | args[1].toInt() << 28);
            }
            break;
        }
        case 0x31: {
            s32 index = args[2].toInt();
            const u16 *name = NULL;
            const Unk80036D14 *entry = fn_80036D14(battle, index);
            if (entry != NULL) {
                name = entry->_12;
            }
            fn_80073DFC(args[1].toInt() & 0x7F, 2, name);
            if (entry != NULL) {
                fn_80021EC4(fn_8000C7E8(), 2, (entry->_00 | 2 << 16) | ((index & 0xF) << 24 | args[1].toInt() << 28));
            }
            break;
        }
        case 0x22: fn_80073EA0(args[1].toInt() & 0x7F); break;
        case 0x23:
            if (fn_802502E4(0x2ED4) || fn_802502E4(0x2ED5) || fn_802502E4(0x508A) || fn_802502E4(0x508B) ||
                fn_802502E4(0x508C) || lbl_8063E9F6) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        case 0x2A:
            result->setInt(0);
            if (fn_8007C6D0() == 1) {
                result->setInt(1);
            }
            break;
        case 0x2C:
            result->setInt(0);
            if (!fn_8007367C()) {
                result->setInt(1);
            }
            break;
        case 0x2D: fn_80056274(); break;
        case 0x2E:
            result->setInt(0);
            if (fn_800562F8() == 1) {
                result->setInt(1);
            }
            break;
        case 0x2F:
            if (args[1].toInt() != 0) {
                fn_800562BC();
                lbl_8063F640->fn_802267A8(0xC1C);
            } else {
                lbl_8063F640->fn_802267A8(0x834);
            }
            break;
        case 0x30: result->setInt(fn_800736C4()); break;
        case 0x32: fn_8006A824((u8)args[1].toInt()); break;
        case 0x1E: break;
    }
    return TRUE;
}

// TODO Name; splits the text into the pages of lbl_80474F38 and returns how many it filled; length receives the number
// of characters of the last page that another one follows, with its end mark; arg1 is not used
s32 fn_8002FC80(const u16 *text, s32 arg1, s32 *length) {
    lbl_80474F38[0][0] = 0;
    lbl_80474F38[1][0] = 0;

    s32 count, lines, column, breaks, pages;
    lines = 1;
    column = 0;
    breaks = 0;
    count = 0;
    pages = 0;
    BOOL hasPageBreak = FALSE;
    u16 buffer[0x80];

    const u16 *p = text;
    while (*p != 0xFFFF) {
        if (*p++ == 0xE000) {
            lines++;
        }
        if (*p == 0x1FF || *p == 0x200) {
            hasPageBreak = TRUE;
        }
    }

    if (hasPageBreak) {
        s32 count = 0;
        for (p = text; *p != 0xFFFF; p++) {
            u16 character = *p;
            if (character == 0x1FF || character == 0x200) {
                buffer[count++] = 0xFFFF;
                fn_80177080(lbl_80474F38[pages++], buffer, count);
                *length = count;
                count = 0;
                if (p[1] == 0xE000) {
                    p++;
                }
            } else {
                buffer[count++] = character;
            }
        }
        if (count != 0) {
            for (s32 i = count; i < 0x14; i++) {
                buffer[count++] = 1;
            }
            buffer[count] = 0xFFFF;
            fn_80177080(lbl_80474F38[pages++], buffer, count + 1);
        }
        return pages;
    }

    for (p = text; *p != 0xFFFF; p++) {
        u16 character = *p;
        if (count >= 0x7E) {
            break;
        }
        if (character == 0x1FF || character == 0x200) {
            continue;
        }
        if (character == 0xE000) {
            breaks++;
            if (breaks == 2) {
                if (lines == 3) {
                    const u16 *next = p;
                    s32 nextCount = 0;
                    while (TRUE) {
                        next++;
                        if (*next == 0x1FF || *next == 0x200) {
                            next++;
                            continue;
                        }
                        if (*next == 0xE000 || *next == 0xFFFF) {
                            break;
                        }
                        nextCount++;
                    }
                    if (nextCount + column < 0x16) {
                        buffer[count++] = 1;
                        continue;
                    }
                }
                if (character == 0xE000) {
                    buffer[count++] = 0xFFFF;
                    fn_80177080(lbl_80474F38[pages++], buffer, count);
                    *length = count;
                    count = 0;
                    column = 0;
                    continue;
                }
            }
            column = 0;
        }
        buffer[count++] = character;
        if (*p != 0xE000) {
            column++;
        }
    }
    buffer[count] = 0xFFFF;
    fn_80177080(lbl_80474F38[pages++], buffer, count + 1);
    return pages;
}

// TODO Name; shows the second page of the text once the first one is gone
void fn_80030070(f32 arg0) {
    if (lbl_8063E9F6) {
        lbl_8063E9F8 -= arg0;
        if (!fn_802502E4(0x508A) && !fn_802502E4(0x508B)) {
            lbl_8063E9F6 = false;
            fn_802502D4(0x508B);
            fn_802502D4(0x508A);
            fn_8015C308(0x10, lbl_80474F38[1]);
            fn_8025009C(0x508A, lbl_8063E9FC, lbl_8063EA00, lbl_8063EA04, lbl_8063EA06, 0xFFFFFFFF, 0, 1);
        }
    }
}
