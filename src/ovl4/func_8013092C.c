#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x82];
    u16 unk8E;
    char pad90[0x10];
    s16 unkA0;
    char padA2[0x2];
    s16 unkA4;
    s16 unkA6;
    char padA8[0x41];
    u8 unkE9;
    char padEA[0x12];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x1F2];
    u8 unk302;
    char pad303[0x55];
} Man;                                   /* 0x358 */
typedef struct Item {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    char padC[0x14];
    u16 unk20;
    char pad22[0x22];
    Vec3 unk44;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    char pad60[0x54];
} Item;                                  /* 0xB4 */
typedef struct Rec {
    s16 x, y, z;
    s16 angle;
    s16 anim;
    u16 frame;
} Rec;                                   /* 0xC */
typedef struct ItemRec {
    s8 side;
    s8 kind;
    s16 x, y, z;
    s8 ang[4];
} ItemRec;                               /* 0xC */
typedef struct Replay {
    s32 man;
    s32 other;
    s32 index;                           /* the next record to write */
    s32 repeat;
    s32 offset;
    s32 start;
    s32 play;
    s32 end;
    s32 mask;
    s32 step;
    s32 count;
} Replay;                                /* 0x2C */
typedef struct S800A945C {
    char pad0[0xE];
    u8 unkE;
} S800A945C;

extern Man D_80159990[4];
extern Item D_8016AE10[7];
extern s32 D_80097EC0;
extern S800A945C D_800A945C;
extern s32 D_8014DB60[];
extern s16 D_8014DB70[];
extern s32 D_801593D8[4];
extern Rec (*D_801593E8)[600];
extern ItemRec (*D_801593EC)[600];
extern Replay D_801593F0;
extern s32 D_80159628;
extern s32 D_80162A7C;
extern u16 D_8016B650;
extern u8 D_8016B928;

/* records one frame of the men and the items for the replay, and starts a replay */
void func_8013092C(void) {
    s32 i;
    s32 n;
    u16 bits;
    Rec *rec;
    ItemRec *itemRec;
    Item *item;
    s32 blend;

    if (!(D_80162A7C & 4)) {
        for (i = 0; i < 4; i++) {
            rec = &D_801593E8[i][D_801593F0.index];
            rec->frame = 0;
            if (D_80159990[i].unkA0 == -1) {
                rec->anim = -1;
            } else {
                rec->anim = D_80159990[i].unkA6;
                rec->frame = ((D_80159990[i].unkA4 - 1 >= 0) ? D_80159990[i].unkA4 - 1 : 0) & 0x3FF;
                rec->x = D_80159990[i].unkFC.x * 10.0;
                rec->y = D_80159990[i].unkFC.y * 10.0;
                rec->z = D_80159990[i].unkFC.z * 10.0;
                rec->angle = (D_80159990[i].unk10C / 4) & 0x3FF;
                bits = 0;
                if (D_80159990[i].unk8E & 2) {
                    bits = 0x8000;
                }
                if (D_80159990[i].unk8E & 4) {
                    bits = 0x4000;
                }
                if (D_80159990[i].unk8E & 8) {
                    bits = 0x2000;
                }
                if (D_80159990[i].unk8E & 0x10) {
                    bits = 0x1000;
                }
                if (D_80159990[i].unk8E & 0x20) {
                    bits = 0x800;
                }
                rec->angle |= bits;
                blend = 0;
                switch (D_801593D8[i]) {
                case 0:
                case 1:
                    break;
                case 2:
                case 3:
                    blend = 0x8000;
                    break;
                case 4:
                case 5:
                    break;
                case 6:
                    blend = 0x4000;
                    break;
                }
                rec->frame |= blend;
            }
            if (i == 0) {
                if (D_80159628 < 10) {
                    if (D_8016B928 & 4) {
                        rec->frame |= 0x2000;
                    }
                    if (D_8016B928 & 1) {
                        rec->frame |= 0x1000;
                    }
                    if (D_8016B928 & 2) {
                        rec->frame |= 0x800;
                    }
                } else if (D_80159628 == 0x15) {
                    if (D_8016B928 & 8) {
                        rec->frame |= 0x2000;
                    }
                } else if (D_80159628 == 0x18) {
                    if (D_8016B928 & 0x10) {
                        rec->frame |= 0x2000;
                    }
                    if (D_8016B928 & 0x20) {
                        rec->frame |= 0x1000;
                    }
                    if (D_8016B928 & 0x40) {
                        rec->frame |= 0x800;
                    }
                }
            }
        }
        for (i = 0; i < 7; i++) {
            itemRec = &D_801593EC[i][D_801593F0.index];
            item = &D_8016AE10[i];
            itemRec->side = item->unk8 & 7;
            if (i == 6 && (item->unk20 & 0x8000)) {
                itemRec->side |= 0x80;
            }
            itemRec->kind = item->unk4;
            itemRec->x = item->unk44.x * 10.0;
            itemRec->y = item->unk44.y * 10.0;
            itemRec->z = item->unk44.z * 10.0;
#ifdef TARGET_PC
            /* PC: the values go up to 256. C does not define a float's conversion to 8 bits that cannot hold it, so the
             * PC converts to 32 bits first, as the N64's CPU does. */
            itemRec->ang[0] = (s32)(item->unk50 * 0.0625);
            itemRec->ang[1] = (s32)(item->unk54 * 0.0625);
            itemRec->ang[2] = (s32)(item->unk58 * 0.0625);
            itemRec->ang[3] = (s32)(item->unk5C * 0.0625);
#else
            itemRec->ang[0] = item->unk50 * 0.0625;
            itemRec->ang[1] = item->unk54 * 0.0625;
            itemRec->ang[2] = item->unk58 * 0.0625;
            itemRec->ang[3] = item->unk5C * 0.0625;
#endif
        }
        if (++D_801593F0.index >= 600) {
            D_801593F0.index = 0;
            D_80162A7C |= 0x80000;
        }
    }
    if (!(D_8016B650 & 0xF)) {
        if (!(D_80162A7C & 0x100) && D_800A945C.unkE == 0) {
            n = 0;
            for (i = 0; i < 4; i++) {
                if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unkE9 & 0x10)) {
                    n++;
                }
            }
            if ((D_80097EC0 & 0x1000) || ((D_80097EC0 & 0xC000) && n < 3)) {
                for (i = 0; i < 4; i++) {
                    if (D_80159990[i].unkA0 != -1 && (D_80159990[i].unkE9 & 0x10)
                        && (D_80159990[D_80159990[i].unk8].unkE9 & 0x10)
                        && D_80159990[i].unkA4 == D_80159990[i].unk302 + 15
                        && (D_80162A7C & D_8014DB60[i])) {
                        D_80162A7C = D_8014DB60[i] | 1 | (D_80162A7C & 0x80000);
                        D_801593F0.man = i;
                        D_801593F0.other = D_80159990[i].unk8;
                        D_801593F0.repeat = 2;
                        D_801593F0.offset = -15;
                        D_801593F0.step = 1;
                        D_801593F0.start = D_801593F0.index;
                        D_801593F0.end = D_801593F0.start;
                        break;
                    }
                }
            }
        }
    }
    if (!(D_8016B650 & 0xF) && (D_80162A7C & 1)) {
        D_80162A7C = (D_80162A7C & ~0x100001) | 0xFA;
        D_801593F0.start += D_801593F0.offset;
        if (D_801593F0.start >= 600) {
            D_801593F0.start -= 600;
        }
        if (D_801593F0.start < 0) {
            if (D_80162A7C & 0x80000) {
                D_801593F0.start += 600;
            } else {
                D_801593F0.start = 0;
            }
        }
        if (D_80162A7C & 0x100) {
            while ((D_801593E8[D_801593F0.man][D_801593F0.start].frame & 0x3FF) >= 2) {
                if (--D_801593F0.start < 0) {
                    if (D_80162A7C & 0x80000) {
                        D_801593F0.start += 600;
                    } else {
                        D_801593F0.start = 0;
                        break;
                    }
                }
            }
        }
        D_801593F0.play = D_801593F0.start;
        D_801593F0.count = 0;
        D_801593F0.mask = 0xDE;
        D_801593F0.mask |= D_8014DB70[D_801593F0.man];
    }
}
