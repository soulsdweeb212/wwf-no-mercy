#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0xD];
    s8 unkD[3];
    char pad10[0x10];
    s32 unk20;
} Move;                         /* 0x24 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x30];
    s32 unk48;
    char pad4C[0x2C];
    s32 unk78;
    char pad7C[0x6];
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x4];
    s16 unkA4;
    char padA6[0x56];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x4];
    Vec3 unk114[34];
    char pad2AC[0x44];
    u8 unk2F0;
    u8 unk2F1;
    char pad2F2[0x1E];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
extern Man D_80159990[];
extern f32 D_8016B728[][28];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80120D98 */
void func_80120D98(f32, s32, s32, s32 *);       /* the first parameter is a Man *, see func_80120D98 */
#endif
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3 *, Vec3 *);
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif

/* grapple reach: number of the man who is caught, -1 = none */
s32 func_80126384(Man *man) {
    s32 list[11];
    Vec3 handA;
    Vec3 handB;
    Vec3 off;
    Vec3 pos;
    s32 i;
    s32 k;
    s32 n;
    s32 part;
    f32 reach;
    f32 dist;
#ifndef TARGET_PC
    f32 unset;
#endif

    if (man->unkA4 < man->unk2F0 || man->unk2F1 < man->unkA4) {
        return -1;
    }
#ifdef TARGET_PC
    /* PC: func_80120D98 reads the man in a0; the PC passes him. */
    func_80120D98(man, 0, 0, list);
#else
    func_80120D98(unset, 0, 0, list);    /* the ROM does not set a0 (it still holds man) */
#endif
    if (man->unk78 & 8) {
        for (i = 0; list[i] != -1; i++) {
            if (list[i] < 100) {
                n = list[i];
                if (func_8012EA74(&man->unk114[1], &D_80159990[n].unk114[1]) <= 90.0) {
                    if (func_8012E0DC(func_8012E294(man->unk10C, func_8012EA9C(&man->unk114[1], &D_80159990[n].unk114[1]))) < 0xE3) {
                        return n;
                    }
                }
            }
        }
        return -1;
    }
    if (man->unk78 & 0x40) {
        for (i = 0; list[i] != -1; i++) {
            if (list[i] < 100) {
                n = list[i];
                for (k = 0; k < 3; k++) {
                    part = SLOT_PTR(Move, man->unk310)->unkD[k];
                    dist = D_8016B728[man->unk9E][part] + D_8016B728[n][1];
                    if (func_8012EA74(&man->unk114[part], &D_80159990[n].unk114[1]) <= dist) {
                        return n;
                    }
                }
            }
        }
        return -1;
    }
    handA = man->unk114[9];
    handB = man->unk114[17];
    i = 0;
    while (list[i] != -1) {
        if (list[i] >= 100) {
            i++;
            continue;
        }
        n = list[i];
        if ((man->unk82 & 4) && (D_80159990[n].unk82 & 0x3C1)) {
            if (D_80159990[n].unk82 & 8) {
                i++;
                continue;
            }
            handA = man->unk114[17];
            handB = man->unk114[19];
            reach = 45.0f;
        } else {
            if ((D_80159990[n].unk82 & 8) && D_80159990[n].unk48 >= 4) {
                i++;
                continue;
            }
            if (man->unk78 & 0x20) {
                handA = man->unk114[17];
                handB = man->unk114[18];
                reach = 35.0f;
            } else {
                reach = func_8012EA74(&man->unk114[17], &man->unk114[9]) * 0.5;
                off.z = func_8012EA74(&man->unk114[9], &man->unk114[1]) - reach;
                off.x = 0.0f;
                off.y = 0.0f;
                func_8012E374(&man->unk114[1], &off, man->unk10C, &pos);
                pos.y = man->unk114[9].y;
                if (func_8012EA74(&pos, &D_80159990[n].unk114[3]) <= D_8016B728[n][3] + reach) {
                    if (!(man->unk82 & 1) || !(D_80159990[n].unk82 & 0x400) || D_80159990[n].unkFC.y < 320.0) {
                        return n;
                    }
                }
                if (func_8012EA74(&pos, &D_80159990[n].unk114[1]) <= D_8016B728[n][1] * 0.8 + reach) {
                    if (!(man->unk82 & 1) || !(D_80159990[n].unk82 & 0x400) || D_80159990[n].unkFC.y < 320.0) {
                        return n;
                    }
                }
                i++;
                continue;
            }
        }
        if (func_8012EA74(&handA, &D_80159990[n].unk114[1]) <= reach) {
            return n;
        }
        if (func_8012EA74(&handB, &D_80159990[n].unk114[1]) <= reach) {
            return n;
        }
        i++;
    }
    return -1;
}
