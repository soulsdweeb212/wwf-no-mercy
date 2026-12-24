#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150710 for a variable of its own; overlay 5's is D_80150710_ovl5. */
#define D_80150710 D_80150710_ovl5
#endif

typedef struct {
    u8 pad0[0x2FE];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[0x16];
} Man; /* 0x318 bytes */

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x65A];  /* N64 +0x000 */
    /* N64 +0x423: the N64 view's byte there is the low byte of the s16 at +0x422, which func_801244B0_ovl5 writes
     * (sh) and this file reads at +0x423 (lbu) to pass it on as a u8. The PC view takes the whole s16 at +0x422: the
     * u8 parameters it goes to take its low byte from the number, as the N64 reads it. */
    s16 unk423;
    u8 pad424[0x9C]; /* N64 +0x424 */
    Man *unk4BC;     /* N64 +0x4BC */
} Scene;
_Static_assert(offsetof(Scene, unk423) == OVL5_SCENE_PC_OFFSET(0x422) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x423];
    u8 unk423;
    u8 pad424[0x98];
    Man *unk4BC;
} Scene;
#endif

#ifdef TARGET_PC
/* PC: the move record is port_decls.h's MoveRecord (0x4C bytes), the type of D_80150710_ovl5 there. */
typedef MoveRecord MoveRec;
#else
typedef struct {
    u8 flags;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x44];
} MoveRec; /* 0x50 bytes */
#endif

extern MoveRec D_801506C0;
extern MoveRec D_80150710;
extern s16 D_8015075C[];

u8 func_8012CC20_ovl5(Scene *, s32);
s16 func_8012E550_ovl5(u8);

void func_8012C794_ovl5(Scene *arg0, u32 arg1) {
    switch (D_8015075C[arg1]) {
    case 0:
        break;
    case 1:
        arg0->unk4BC[arg1].unk2FE = D_801506C0.unk6 + (arg1 + 0x3322);
        D_8015075C[arg1] = 2;
        break;
    case 2:
        if (D_801506C0.unk8 == -1) {
            if (func_8012CC20_ovl5(arg0, arg1)) {
                D_8015075C[arg1] = 0x13;
            } else {
                D_8015075C[arg1] = 0x12;
            }
        } else {
            arg0->unk4BC[arg1].unk2FE = D_801506C0.unk8 + (arg1 + 0x3322);
            D_8015075C[arg1] = 4;
        }
        break;
    case 4:
        D_8015075C[arg1] = 5;
        break;
    case 5:
        D_8015075C[arg1] = 6;
        break;
    case 6:
        arg0->unk4BC[arg1].unk2FE = D_801506C0.unk8 + (arg1 + 0x3324);
        D_8015075C[arg1] = 7;
        arg0->unk4BC[arg1].unk300 = 0;
        return;
    case 7:
        if (func_8012CC20_ovl5(arg0, arg1)) {
            D_8015075C[arg1] = 0x13;
        } else {
            D_8015075C[arg1] = 0x12;
        }
        break;
    case 0xE:
        D_8015075C[arg1] = 0xF;
        break;
    case 0xF:
        D_8015075C[arg1] = 0x10;
        break;
    case 0x10:
        arg0->unk4BC[arg1].unk2FE = D_80150710.unk8 + (arg1 + 0x3324);
        D_8015075C[arg1] = 0x11;
        arg0->unk4BC[arg1].unk300 = 0;
        return;
    case 0x11:
        if (func_8012CC20_ovl5(arg0, arg1)) {
            D_8015075C[arg1] = 0x15;
        } else {
            D_8015075C[arg1] = 0x14;
        }
        break;
    case 0x12:
        arg0->unk4BC[arg1].unk2FE = func_8012E550_ovl5(arg0->unk423);
        arg0->unk4BC[arg1].unk300 |= 2;
        D_8015075C[arg1] = 0x13;
        break;
    case 0xD:
        if (D_80150710.unk8 == -1) {
            if (func_8012CC20_ovl5(arg0, arg1)) {
                D_8015075C[arg1] = 0x15;
            } else {
                D_8015075C[arg1] = 0x14;
            }
        } else {
            arg0->unk4BC[arg1].unk2FE = D_80150710.unk8 + (arg1 + 0x3322);
            D_8015075C[arg1] = 0xE;
        }
        break;
    case 0x14:
        arg0->unk4BC[arg1].unk2FE = func_8012E550_ovl5(arg0->unk423);
        arg0->unk4BC[arg1].unk300 |= 2;
        D_8015075C[arg1] = 0x15;
        break;
    case 0x13:
    case 0x15:
        arg0->unk4BC[arg1].unk300 = 0;
        return;
    case 0x16:
        arg0->unk4BC[arg1].unk2FE = 0x3113;
        D_8015075C[arg1] = 0x17;
        break;
    case 0x17:
        arg0->unk4BC[arg1].unk2FE = func_8012E550_ovl5(arg0->unk423);
        D_8015075C[arg1] = 0x13;
        break;
    case 0x18:
        if (func_8012CC20_ovl5(arg0, arg1)) {
            D_8015075C[arg1] = 0x13;
        } else {
            D_8015075C[arg1] = 0x12;
        }
        break;
    case 0x19:
        arg0->unk4BC[arg1].unk2FE = D_801506C0.unk6 + (arg1 + 0x3324);
        D_8015075C[arg1] = 0x1A;
        break;
    case 0x1B:
        if (func_8012CC20_ovl5(arg0, arg1)) {
            D_8015075C[arg1] = 0x15;
        } else {
            D_8015075C[arg1] = 0x14;
        }
        break;
    }
    arg0->unk4BC[arg1].unk300 |= 1;
}
