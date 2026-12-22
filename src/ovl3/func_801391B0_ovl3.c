#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[0x13];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;
#endif

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

s32 func_801390AC_ovl3(void);
s32 func_801390FC_ovl3(s32);
void func_8013913C_ovl3(s32);
#ifdef TARGET_PC
/* PC: D_801595A8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595A8 (D_80158360[15])
#else
extern Menu D_801595A8;
#endif
#ifdef TARGET_PC
/* PC: the only field of D_800A4480 that this file uses, the s8 at +0x1290, is D_800A5710, a variable of its own. */
extern s8 D_800A5710;
#else
extern S800A4480 D_800A4480;
#endif

s32 func_801391B0_ovl3(s32 arg0) {
    Part *p = &D_801595A8.unk14[6];

    p->unk62 = func_801390AC_ovl3();
    if (arg0 == -1) {
#ifdef TARGET_PC
        /* PC: the s8 at +0x1290 of D_800A4480 is D_800A5710, a variable of its own. */
        arg0 = D_800A5710;
#else
        arg0 = D_800A4480.unk1290;
#endif
    } else if (arg0 == -2) {
        arg0 = func_801390FC_ovl3(p->unk62);
    }
#ifdef TARGET_PC
    /* PC: as above. */
    D_800A5710 = arg0;
#else
    D_800A4480.unk1290 = arg0;
#endif
    func_8013913C_ovl3(arg0);
    return arg0;
}
