#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x11A];
    s16 unk11A;
} Game;

#ifdef TARGET_PC
/* PC: the screens are port_decls.h's MenuScreen, and port_decls.h declares D_80158360. */
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0x66];
    s32 unk74[0x10];
    u8 padB4[0x84];
} Menu;
#endif

extern Game D_800A9478;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
void func_80035D50(void *, f32, f32, f32, f32, f32, f32, f32);

#ifdef TARGET_PC
/* PC: the screen's local matrix (+0x74, the N64's unk74) is +0x1C of its scene node, SceneNode's local */
void func_80109324_ovl3(s32 arg0) {
    Menu *m = &D_80158360[0x1A];

    if (arg0 != 0) {
        f32 angle = 180.0f;
        f64 scroll = D_800A9478.unk11A;

        func_80035D50(m[0].unk58.local, 0.0f, 0.0f, angle, 1.0f, (f64)D_80158360[0x1A].unkC - scroll, 214.0f, -900.0f);
        scroll = D_800A9478.unk11A;
        func_80035D50(m[1].unk58.local, 0.0f, 0.0f, angle, 1.0f, (f64)D_80158360[0x1B].unkC - scroll, 214.0f, -900.0f);
    } else {
        func_80035D50(m[0].unk58.local, 0.0f, 0.0f, 180.0f, 1.0f, 0.0f, 214.0f, -900.0f);
        func_80035D50(m[1].unk58.local, 0.0f, 0.0f, 180.0f, 1.0f, 0.0f, 214.0f, -900.0f);
    }
}
#else
void func_80109324_ovl3(s32 arg0) {
    Menu *m = &D_80158360[0x1A];

    if (arg0 != 0) {
        f32 angle = 180.0f;
        f64 scroll = D_800A9478.unk11A;

        func_80035D50(m[0].unk74, 0.0f, 0.0f, angle, 1.0f, (f64)D_80158360[0x1A].unkC - scroll, 214.0f, -900.0f);
        scroll = D_800A9478.unk11A;
        func_80035D50(m[1].unk74, 0.0f, 0.0f, angle, 1.0f, (f64)D_80158360[0x1B].unkC - scroll, 214.0f, -900.0f);
    } else {
        func_80035D50(m[0].unk74, 0.0f, 0.0f, 180.0f, 1.0f, 0.0f, 214.0f, -900.0f);
        func_80035D50(m[1].unk74, 0.0f, 0.0f, 180.0f, 1.0f, 0.0f, 214.0f, -900.0f);
    }
}
#endif
