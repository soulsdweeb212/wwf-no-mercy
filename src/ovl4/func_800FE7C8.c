#include "common.h"

typedef struct Move {
    s32 id;
    u16 val;
    s8 idx;
    s8 pad7;
} Move;
typedef struct Rank {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[2];
} Rank;
typedef struct Slot {
    u8 pad0[0x20];
    s32 flags;
} Slot;
typedef struct St {
    u8 pad0[0x88];
    SLOT_OF(Slot) unk88;
    SLOT_OF(Rank) unk8C;
} St;
typedef struct W {
    u8 pad0[0x9E];
    s16 unk9E;
} W;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern s32 D_8016B580[];
extern s8 D_8016B718[];
extern Move D_80145C74[], D_80145C94[], D_80145CAC[], D_80145CBC[], D_80145CDC[], D_80145CEC[], D_80145CFC[], D_80145D0C[];
s32 func_8012DFF4(void);
s32 func_8012E040(s32);

u16 func_800FE7C8(u16 flags, s32 type, s32 *out) {
    s32 i;
    s32 sel;
    s32 count;
    Move *list;
    s16 a;

    switch (type) {
    case 0:
        list = D_80145C74;
        count = 4;
        break;
    case 1:
        list = D_80145C94;
        count = 3;
        break;
    case 2:
        list = D_80145CAC;
        count = 2;
        break;
    case 3:
        list = D_80145CBC;
        count = 4;
        break;
    case 4:
        list = D_80145CDC;
        count = 2;
        break;
    case 5:
        list = D_80145CEC;
        count = 2;
        break;
    case 6:
        list = D_80145CFC;
        count = 2;
        break;
    case 7:
        list = D_80145D0C;
        count = 1;
        break;
    default:
        list = D_80145C74;
        count = 4;
        break;
    }
    sel = 0;
    if (D_8016B718[D_8016B8E8->unk9E] || (flags & 1)) {
        sel = -1;
        if (D_8016B718[D_8016B8E8->unk9E]) {
            for (i = 0; i < count; i++) {
                if (D_8016B580[D_8016B8E8->unk9E] == list[i].id) {
                    sel = i;
                    break;
                }
            }
        } else if (func_8012E040(300)) {
            for (i = 0; i < count; i++) {
                if (SLOT_PTR(Slot, D_8015A6F0->unk88)[list[i].id].flags & 0x8000) {
                    sel = i;
                    break;
                }
            }
        }
        if (sel == -1) {
            sel = func_8012DFF4() % count;
        }
    }
    if (flags & 2) {
        sel = 0;
        for (i = 1; i < count; i++) {
            if (list[i].idx != -1) {
                a = SLOT_PTR(Rank, D_8015A6F0->unk8C)[list[i].idx].unk4;
                if (a < SLOT_PTR(Rank, D_8015A6F0->unk8C)[list[sel].idx].unk4) {
                    sel = i;
                }
                if (a == SLOT_PTR(Rank, D_8015A6F0->unk8C)[list[sel].idx].unk4 && func_8012E040(0x1F4)) {
                    sel = i;
                }
            }
        }
    }
    if (out) {
        *out = list[sel].idx;
    }
    return list[sel].val;
}
