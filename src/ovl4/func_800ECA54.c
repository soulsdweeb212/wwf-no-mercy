#include "common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct Bone { /* 0x7C bytes */
    u8 pad0[0x54];
    Vec3 unk54;
    u8 pad60[0x1C];
} Bone;

typedef struct Reach { /* what func_800ECA54 measures of a move: distance and length in frames */
    f32 unk0;
    s16 unk4;
} Reach;

typedef struct Move { /* 0x24 bytes */
    s16 unk0;
    s16 unk2;
    u8 pad4[9];
    s8 unkD;
    u8 padE[0x12];
    u32 unk20;
} Move;

typedef struct Looks {
    u8 pad0[0x14];
    s8 unk14;
} Looks;

typedef struct Man { /* 0x358 bytes */
    u8 pad0[0x82];
    s16 unk82;
    u8 pad84[0x78];
    Vec3 unkFC;
    u8 pad108[4];
    s32 unk10C;
    u8 pad110[0x1D4];
    SLOT_OF(Looks) unk2E4;
    u8 pad2E8[6];
    u8 unk2EE;
    u8 pad2EF;
    u8 unk2F0;
    u8 pad2F1[0x19];
    s16 unk30A;
    u8 pad30C[4];
    SLOT_OF(Move) unk310;
    u8 pad314[0x44];
} Man;

extern s16 D_8009EDD4;
extern Bone D_800A1130[][23];
#ifdef TARGET_PC
/* PC: D_800AA090 is inside the object at D_800AA050. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800AA050[];
#define D_800AA090 ((Move (*)[548])(D_800AA050 + 0x40))
#else
extern Move D_800AA090[][548];
#endif
extern s16 D_80145118[];
extern s32 D_8014513C;
extern f32 D_8014DCC0[];
extern Man D_80159990[];
extern Reach D_8016B350[][17];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 and func_8012EA74 */
void func_800EC698(Man *, s32, s32);
f32 func_8012EA74(Vec3 *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F9CC */
void func_8012F9CC(Man *, s32, s32);
#endif
s32 func_80130878(Man *, s32);

/* measures one of the 17 moves of a man each time it is called; TRUE when the last one is done */
s32 func_800ECA54(s32 arg0) {
    Man *man = &D_80159990[arg0];
    s32 move;
    s32 count;
    s32 i;

    man->unk82 = 1;
    man->unkFC.x = 0.0f;
    man->unkFC.z = 0.0f;
    man->unk10C = 0;
    D_8016B350[arg0][D_8014513C].unk4 = 0;
    D_8016B350[arg0][D_8014513C].unk0 = 0.0f;
    D_8009EDD4 = 0;
    move = D_80145118[D_8014513C];
    if (D_8014513C == 0xB) {
        count = 0;
        for (i = 0x100; i < 0x109; i++) {
            func_800EC698(man, arg0, i);
            if (man->unk30A != 0) {
                func_8012F848(man, func_80130878(man, 0), 0);
                D_8016B350[arg0][11].unk4 += man->unk2F0;
                D_8016B350[arg0][11].unk0 += SLOT_PTR(Move, man->unk310)->unk2 * 2.0 * D_8014DCC0[SLOT_PTR(Looks, man->unk2E4)->unk14];
                count++;
            }
        }
        if (count != 0) {
            D_8016B350[arg0][11].unk0 /= count;
            D_8016B350[arg0][11].unk4 /= count;
        }
    } else if (D_8014513C >= 0xC && D_8014513C <= 0xD) {
        func_800EC698(man, arg0, move);
        func_8012F848(man, func_80130878(man, 0), 0);
        D_8016B350[arg0][D_8014513C].unk4 = man->unk2F0;
        D_8016B350[arg0][D_8014513C].unk0 = SLOT_PTR(Move, man->unk310)->unk2 * 2.0 * D_8014DCC0[SLOT_PTR(Looks, man->unk2E4)->unk14];
    } else if (D_8014513C >= 0xF) {
        func_800EC698(man, arg0, move);
        func_8012F848(man, func_80130878(man, 1), 0);
        if (man->unk2EE != 2) {
            D_800AA090[arg0][move].unk20 |= 0x2000000;
        }
    } else {
        if (D_8014513C >= 0xE) {
            func_8012F848(man, move, 0);
        } else {
            func_800EC698(man, arg0, move);
            func_8012F848(man, func_80130878(man, 0), 0);
        }
        for (i = 0; i < man->unk2F0; i++) {
            func_8012F9CC(man, 0, 0);
        }
        D_8016B350[arg0][D_8014513C].unk0 = func_8012EA74(&man->unkFC, &D_800A1130[arg0][SLOT_PTR(Move, man->unk310)->unkD].unk54);
        D_8016B350[arg0][D_8014513C].unk4 = man->unk2F0;
    }
    man->unk82 = 0;
    func_8012F848(man, 0x2DE0, 0);
    D_8009EDD4 = 1;
    if (++D_8014513C >= 0x11) {
        D_8014513C = 0;
        return 1;
    }
    return 0;
}
