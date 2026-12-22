#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[8];
    u8 unk8[8];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
} Unk800A9478;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
#ifdef TARGET_PC
    /* PC: on the N64 func_80130718_ovl3 leaves the address of D_800A84F0's rows here, which no code reads; the PC
     * keeps no address in D_800A10E4. */
    s32 unk34;
#else
    void *unk34;
#endif
} Unk800A10E4;

#ifndef TARGET_PC /* on PC, the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8 (see below) */
extern Unk800A84F0 D_800A84F0;
#endif
extern Unk800A9478 D_800A9478;
extern Unk800A10E4 D_800A10E4;
#ifdef TARGET_PC
/* PC: D_801581F0 and D_8015B818 are each one object of four s32; D_801581F4 and D_8015B81C are their second numbers. */
extern s32 D_801581F0[4];
#define D_801581F4 D_801581F0[1]
extern s32 D_801582A0;
extern s32 D_8015B818[4];
#define D_8015B81C D_8015B818[1]
#else
extern s32 D_801581F0;
extern s32 D_801581F4;
extern s32 D_801582A0;
extern s32 D_8015B818;
extern s32 D_8015B81C;
#endif
#ifdef TARGET_PC
/* PC: D_80158F94 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F94 (D_80158360[10].unk4)
#else
extern s16 D_80158F94;
#endif
void func_80130150_ovl3(s32);
void func_80130028_ovl3(void);
void func_8012EC60_ovl3(s32);

s32 func_80130718_ovl3(void) {
    s16 n = D_800A9478.unk112;

    D_800A10E4.unk14 = 0;
    if (n < 9) {
        D_800A10E4.unk18 = n;
        D_800A10E4.unk1C = 0;
    } else {
        D_800A10E4.unk1C = n / 2;
        D_800A10E4.unk18 = D_800A10E4.unk1C + (n & 1);
    }
    func_80130150_ovl3(0);
    func_80130028_ovl3();
    D_800A10E4.unk30 = -1;
#ifdef TARGET_PC
    /* PC: no code reads +0x34 of D_800A10E4 (see the view above), so the PC leaves out this address. */
#else
    D_800A10E4.unk34 = D_800A84F0.unk8;
#endif
    D_800A9478.unk116 = D_800A9478.unk118 = -1;
    D_800A10E4.unk28 = 0;
    D_800A10E4.unk24 = 0;
    D_801581F4 = D_8015B81C = -1;
#ifdef TARGET_PC
    /* PC: their first numbers (see above). */
    D_801581F0[0] = D_8015B818[0] = -1;
#else
    D_801581F0 = D_8015B818 = -1;
#endif
    D_801582A0 = 0;
    D_80158F94 = 0x14;
    func_8012EC60_ovl3(0x83);
    return 0xA;
}
