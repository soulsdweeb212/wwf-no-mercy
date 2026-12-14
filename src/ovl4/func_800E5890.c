#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Man { /* 0x358 bytes */
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[4];
    s32 unk14;
    u8 pad18[0xC];
    s32 unk24;
    u8 pad28[0x1C];
    s32 unk44;
    u8 pad48[0x18];
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[0x14];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    u16 unk8C;
    u16 unk8E;
    u8 pad90[6];
    u16 unk96;
    u16 unk98;
    u8 pad9A[0xE];
    u16 unkA8;
    u8 padAA[0x42];
    u8 unkEC;
    u8 unkED;
    u8 unkEE;
    u8 padEF[2];
    u8 unkF1;
    u8 unkF2;
    u8 padF3;
    u8 unkF4;
    u8 padF5[2];
    u8 unkF7;
    u8 padF8[4];
    Vec3 unkFC;
    u8 pad108[0x18];
    Vec3 unk120;
    u8 pad12C[0x18C];
    f32 unk2B8;
    u8 pad2BC[0x9C];
} Man;

/* what one man's buttons are this frame */
typedef struct Pad { /* 0x38 bytes */
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s8 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 pad10[0x28];
} Pad;

typedef struct Task {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    SLOT_OF(Man) unk34;
    SLOT_OF(Man) unk38;
    SLOT_OF(Man) unk3C;
} Task;

extern Task D_80159080;
extern Man D_80159990[];
#ifdef TARGET_PC
/* PC: D_80159540 is inside the object at D_80159518. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80159518[];
#define D_80159540 ((Pad *)(D_80159518 + 0x28))
#else
extern Pad D_80159540[];
#endif
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
extern void (*D_80144CF0[])(Task *);

s32 func_800ED9C4(void);
void func_800EE3B0(Man *);
void func_8011CCF0(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
void func_8011D100(Man *, s32);
#endif
void func_8011D7EC(Man *);
void func_80122AB0(Man *, s32);
void func_8012C164(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74(Vec3 *, Vec3 *);
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
s32 func_8012EC28(Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FFC */
void func_80132FFC(Man *, u16, u16, s32);
#endif
void func_80137F24(Man *);
void func_80137F84(Man *);

void func_800E5890(s32 arg0) {
    D_80159080.unk0 = arg0;
    D_80159080.unk4 = D_80159990[arg0].unk8;
    D_80159080.unk8 = D_80159990[arg0].unkC;
    D_80159080.unkC = D_80159990[arg0].unk0;
    D_80159080.unk10 = D_80159990[arg0].unk4;
    D_80159080.unk2C = PTR_SLOT(&D_80159990[arg0]);
    D_80159080.unk30 = PTR_SLOT(&D_80159990[D_80159080.unk4]);
    D_80159080.unk34 = PTR_SLOT(&D_80159990[D_80159080.unk8]);
    D_80159080.unk38 = PTR_SLOT(&D_80159990[D_80159080.unkC]);
    D_80159080.unk3C = PTR_SLOT(&D_80159990[D_80159080.unk10]);
    D_80159080.unk20 = D_80159540[arg0].unk0;
    D_80159080.unk22 = D_80159540[arg0].unk2;
    D_80159080.unk24 = D_80159540[arg0].unkA;
    D_80159080.unk26 = D_80159540[arg0].unkC;
    D_80159080.unk28 = D_80159540[arg0].unkE;
    D_80159080.unk18 = D_80159540[arg0].unk4;
    D_80159080.unk1C = D_80159540[arg0].unk6;
    D_80159080.unk14 = D_80159540[arg0].unk8;
    SLOT_PTR(Man, D_80159080.unk2C)->unk96 = D_80159990[SLOT_PTR(Man, D_80159080.unk2C)->unkC].unk80;
    SLOT_PTR(Man, D_80159080.unk2C)->unkA8++;
    SLOT_PTR(Man, D_80159080.unk2C)->unkF2 &= ~0x18;
    SLOT_PTR(Man, D_80159080.unk2C)->unk80 &= 0xF810;
    SLOT_PTR(Man, D_80159080.unk2C)->unk82 &= ~0x1800;
    SLOT_PTR(Man, D_80159080.unk2C)->unk88 &= ~1;
    SLOT_PTR(Man, D_80159080.unk2C)->unkEE &= ~0x10;
    SLOT_PTR(Man, D_80159080.unk2C)->unk86 &= ~0x2000;
    SLOT_PTR(Man, D_80159080.unk2C)->unkF7 &= ~0xC;
    SLOT_PTR(Man, D_80159080.unk2C)->unk8A &= 0x94FF;
    SLOT_PTR(Man, D_80159080.unk2C)->unk8C &= 0xFF97;
    SLOT_PTR(Man, D_80159080.unk2C)->unk8E &= 0xFFC1;
    SLOT_PTR(Man, D_80159080.unk2C)->unkEC = 0;
    SLOT_PTR(Man, D_80159080.unk2C)->unk98 = 0;
    SLOT_PTR(Man, D_80159080.unk2C)->unkF4 = 0;
    SLOT_PTR(Man, D_80159080.unk2C)->unk44 = 0;
    SLOT_PTR(Man, D_80159080.unk2C)->unk68 = -1;
    D_80162A7C |= D_8014DB60[D_80159080.unk0];
    if (D_80159080.unk20 & 0x2000) {
        SLOT_PTR(Man, D_80159080.unk2C)->unk8C |= 8;
    }
    if (func_800ED9C4()) {
        SLOT_PTR(Man, D_80159080.unk2C)->unk80 |= 1;
        D_80159080.unk20 = 0;
        D_80159080.unk22 = 0;
        D_80159080.unk14 = 0;
    }
    if (SLOT_PTR(Man, D_80159080.unk2C)->unkF1 & 1) {
        SLOT_PTR(Man, D_80159080.unk2C)->unk80 |= 1;
    }
    func_800EE3B0(SLOT_PTR(Man, D_80159080.unk2C));
    SLOT_PTR(Man, D_80159080.unk2C)->unk8A &= ~0x40;
    SLOT_PTR(Man, D_80159080.unk2C)->unk60 = func_8012EC28(&SLOT_PTR(Man, D_80159080.unk2C)->unkFC);
    SLOT_PTR(Man, D_80159080.unk2C)->unk64 = func_8012EC28(&SLOT_PTR(Man, D_80159080.unk2C)->unk120);
    func_80122AB0(SLOT_PTR(Man, D_80159080.unk2C), 1);
    func_8011D100(SLOT_PTR(Man, D_80159080.unk2C), 2);
    func_80137F24(SLOT_PTR(Man, D_80159080.unk2C));
    func_80137F84(SLOT_PTR(Man, D_80159080.unk2C));
    func_8011CCF0(SLOT_PTR(Man, D_80159080.unk2C), 1);
    func_8011D7EC(SLOT_PTR(Man, D_80159080.unk2C));
    func_80132FFC(SLOT_PTR(Man, D_80159080.unk2C), D_80159080.unk20, D_80159080.unk22, 0);
    func_8012C164(&D_80159080);
#ifdef TARGET_PC
    /* PC: the same text on more lines, because the macros of port.h make it long. */
    SLOT_PTR(Man, D_80159080.unk2C)->unk2B8 =
        func_8012EA74(&SLOT_PTR(Man, D_80159080.unk2C)->unk120, &SLOT_PTR(Man, D_80159080.unk30)->unk120);
    SLOT_PTR(Man, D_80159080.unk2C)->unk24 =
        func_8012EA9C(&SLOT_PTR(Man, D_80159080.unk2C)->unk120, &SLOT_PTR(Man, D_80159080.unk30)->unk120);
#else
    D_80159080.unk2C->unk2B8 = func_8012EA74(&D_80159080.unk2C->unk120, &D_80159080.unk30->unk120);
    D_80159080.unk2C->unk24 = func_8012EA9C(&D_80159080.unk2C->unk120, &D_80159080.unk30->unk120);
#endif
    D_80144CF0[SLOT_PTR(Man, D_80159080.unk2C)->unk14](&D_80159080);
}
