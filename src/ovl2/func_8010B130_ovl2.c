#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
void func_80108970_ovl2(s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801089B4_ovl2 */
s32 func_801089B4_ovl2(s32);
#endif
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern s32 D_80104CD8[];
extern s32 D_801056E0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801064B0[4]; the other three are its entries 1 to 3 */
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
#else
#define D_801064B4 D_801064B0[1]
#define D_801064B8 D_801064B0[2]
#define D_801064BC D_801064B0[3]
#endif
extern s32 D_80106688[];

/* func_8010B130_ovl2 - name: showVersusNames(slot, highlight)
 *
 * Shows overlay 1's text 0xF5E2 at the top, copies the wrestlers into the screen's slots (func_80108970_ovl2) and
 * draws their names (func_801089B4_ovl2): two, at y 0xAA and 0xC2, when D_800A957C bit 1 is set, else one at 0xB6.
 */
void func_8010B130_ovl2(s32 arg0, s32 arg1) {
    s32 c = 0x8030;

    if (arg1 != 0) {
        c |= 0x8430;
    }
#ifdef TARGET_PC
    /* PC: D_801064B0 is the array's first entry (port_decls.h). */
    D_801056E0 = D_801064B0[0] = D_801064B4 = D_801064B8 = D_801064BC = -8;
#else
    D_801056E0 = D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -8;
#endif
    func_800DD5A4_ovl1(0xF5E2, 0xF0, 0x14, 0x8030, 0x802);
    func_80108970_ovl2(0, 0, arg0);
    D_80104CD8[0] = 0x31CA;
    if (D_800A957C & 2) {
        func_80108970_ovl2(1, 1, arg0);
        D_80106688[0] = 0x1A;
        D_80106688[1] = 0x1B;
        D_80104CD8[1] = 0x31CB;
#ifdef TARGET_PC
        /* PC: each record's address goes to func_800DD5A4_ovl1 as the key of a text (MenuKey, port_decls.h); the N64
         * passes the address itself. */
        MenuKey firstName = menu_key_text(func_801089B4_ovl2(0));
        func_800DD5A4_ovl1(firstName, 0xF0, 0xAA, c, 0x802);
        MenuKey secondName = menu_key_text(func_801089B4_ovl2(1));
        func_800DD5A4_ovl1(secondName, 0xF0, 0xC2, c, 0x802);
#else
        func_800DD5A4_ovl1(func_801089B4_ovl2(0), 0xF0, 0xAA, c, 0x802);
        func_800DD5A4_ovl1(func_801089B4_ovl2(1), 0xF0, 0xC2, c, 0x802);
#endif
    } else {
#ifdef TARGET_PC
        /* PC: the record's address as a text's key, as above. */
        MenuKey name = menu_key_text(func_801089B4_ovl2(0));
        func_800DD5A4_ovl1(name, 0xF0, 0xB6, c, 0x802);
#else
        func_800DD5A4_ovl1(func_801089B4_ovl2(0), 0xF0, 0xB6, c, 0x802);
#endif
        D_80106688[0] = 0x19;
    }
}
