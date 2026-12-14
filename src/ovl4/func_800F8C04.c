#include "common.h"

typedef struct {
    char pad0[0xC];
    s16 unkC;
    char padE[0x30];
    s16 unk3E;
    char pad40[0x28];
    f32 unk68;
    char pad6C[0x10];
    f32 unk7C;
    char pad80[4];
    u16 unk84;
} Pl;
typedef struct {
    char pad0[0x9E];
    s16 unk9E;
    char padA0[0x10];
    s16 unkB0;
    char padB2[0x3C];
    u8 unkEE;
    u8 unkEF;
} En;
typedef struct { char pad[0x2AC]; s16 unk2AC; char pad2AE[0x19A]; } E448;
#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((E448 *)((uptr)D_8008FA70 - 0xD4))
#else
extern E448 D_8008F99C[];
#endif
extern Pl *D_8015A6F0;
extern s16 D_8015A700[];
extern s32 D_8016B580[];
extern En *D_8016B8E8;
s32 func_800F6524();
s32 func_800F9288(void);
s32 func_800F9C6C(void);
s32 func_800F9C9C(void);
s32 func_800F9D70(s32);
void func_800FCEB4(s32);
void func_800FD0F0(s32, s32);

s32 func_800F8C04(void) {
    s32 *tbl;

    if (D_8016B8E8->unkEF & 1) {
        D_8015A6F0->unkC = 0x10;
    }
    if (D_8016B8E8->unkEE & 2) {
        func_800FCEB4(0x32);
        return 1;
    }
    if (!(D_8016B8E8->unkEE & 4) || D_8016B8E8->unkB0 < 0x96) {
        if (func_800F9288()) {
            return 1;
        }
    }
    if (D_8016B580[D_8016B8E8->unk9E] == 0) {
        return 0;
    }
    if (D_8015A6F0->unk84 != 0) {
        if (func_800F9C6C()) {
            return 1;
        }
    }
    switch (D_8016B580[D_8016B8E8->unk9E]) {
    case 0x105:
        if (func_800F6524()) {
            return 1;
        }
        break;
    case 0x106:
        if (!(D_8016B8E8->unkEE & 4)) {
            return 0;
        }
        if (func_800F6524(D_8016B8E8)) {
            return 1;
        }
        break;
    case 0x112:
        if (func_800F9D70(2)) {
            return 1;
        }
        break;
    default:
        if (D_8015A6F0->unk68 > D_8015A6F0->unk7C) {
            func_800FCEB4(0x30);
            return 1;
        }
        tbl = D_8016B580;
        switch (D_8016B580[D_8016B8E8->unk9E]) {
        case 209:
            func_800FCEB4(0x49);
            return 1;
        case 210:
            func_800FCEB4(0x4A);
            return 1;
        case 211:
            func_800FCEB4(0x4E);
            return 1;
        case 212:
            func_800FCEB4(0x4F);
            return 1;
        case 213:
            func_800FCEB4(0x4B);
            return 1;
        case 214:
            func_800FCEB4(0x4C);
            return 1;
        case 215:
            func_800FCEB4(0x50);
            return 1;
        case 216:
            func_800FCEB4(0x51);
            return 1;
        }
        if (func_800F9C9C()) {
            return 0;
        }
        switch (tbl[D_8016B8E8->unk9E]) {
        case 236:
            if (D_8015A700[D_8008F99C[D_8016B8E8->unk9E].unk2AC] + 0x3322 == 0x3E3D && D_8015A6F0->unk3E < 0x46) {
                return 0;
            }
            func_800FD0F0(0x6E, 0x52);
            return 1;
        case 238:
            func_800FD0F0(0x6E, 0x53);
            return 1;
        case 240:
            func_800FD0F0(0x6E, 0x54);
            return 1;
        case 242:
            func_800FD0F0(0x6E, 0x55);
            return 1;
        case 244:
            func_800FD0F0(0x6E, 0x60);
            return 1;
        case 246:
            func_800FD0F0(0x6E, 0x61);
            return 1;
        case 248:
            func_800FD0F0(0x6E, 0x62);
            return 1;
        case 250:
            func_800FD0F0(0x6E, 0x63);
            return 1;
        }
        break;
    }
    return 0;
}
