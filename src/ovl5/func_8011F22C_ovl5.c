#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150508 for a variable of its own; overlay 5's is D_80150508_ovl5. Ent is port_decls.h's
 * CreateTeam, the rows of D_80150508_ovl5. */
#define D_80150508 D_80150508_ovl5
typedef CreateTeam Ent;
#else
typedef struct { s8 id; s8 pad[0x15]; } Ent;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80121E68_ovl5 (u8 parameters) */
void func_80121E68_ovl5(s32);
#endif
void func_801221C4_ovl5(s32, Ent *, u8, s32);
void func_80122660_ovl5(s32, s32, s32, Ent *, u8, s32);
void func_80123318_ovl5(s32, u8);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_80123E40_ovl5 (u8 parameters). func_801409D4_ovl5 with its definition's types
 * (group D's section of port_decls.h declares the same): its two values are pointer-wide integers. */
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
#else
void func_80123E40_ovl5(s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_80150500;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_80150508 (D_80150508_ovl5). The N64 C reads two bytes here as D_80150610[0] and [1];
 * they are two variables, D_80150610 and D_80150611, which the other files of these screens name one by one. */
extern u8 D_80150610;
extern u8 D_80150611;
#else
extern Ent D_80150508[];
extern u8 D_80150610[2];
#endif
extern s32 D_80150638;
extern s32 D_8015063C;
extern s32 D_80150640;

void func_8011F22C_ovl5(void) {
    s32 i;

#ifdef TARGET_PC
    /* PC: D_80150610[0] is D_80150610 (above). */
    func_801221C4_ovl5(D_80150500, D_80150508, D_80150610, 4);
    for (i = 0; i < 9; i++) {
        func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610, 4);
    }
#else
    func_801221C4_ovl5(D_80150500, D_80150508, D_80150610[0], 4);
    for (i = 0; i < 9; i++) {
        func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610[0], 4);
    }
#endif
    func_801409D4_ovl5(0, 0, 0xF, 5, 0, 0);
    func_80121E68_ovl5(0);
    func_80123E40_ovl5(0);
    func_801409D4_ovl5(1, 0x37, 0x12, 5, 0, 1);
#ifdef TARGET_PC
    /* PC: D_80150610[1] is D_80150611 (above). */
    func_80123318_ovl5(0, D_80150611);
#else
    func_80123318_ovl5(0, D_80150610[1]);
#endif
    func_801409D4_ovl5(1, 0x28, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x29, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x2B, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x2C, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x34, 0x12, 5, 0, 1);
    D_80150638 = -1;
    D_8015063C = -1;
    D_80150640 = 4;
}
