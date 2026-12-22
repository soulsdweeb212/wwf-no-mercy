#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    u8 pad48[2];
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 pad57[0x31];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_801595BC is a place inside the screens D_80158360 (port_decls.h). */
#define D_801595BC (D_80158360[15].unk14)
#else
extern Part *D_801595BC;
#endif
void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_8010791C_ovl3(Part *, s32);

void func_80138FBC_ovl3(Part *arg0, s32 arg1) {
    s32 i;

    if (arg0 == NULL) {
        arg0 = D_801595BC;
        for (i = 6; i < 9; i++) {
            if (arg0[i].unk56 != 0) {
                func_80138FBC_ovl3(&arg0[i], 0);
                arg0[i].unk44 = arg1;
            }
        }
        return;
    }
    arg0->unk44 = -40.0f;
    if (arg1 != 0) {
        arg0->unk56 = 0xFF;
        arg0->unk4A &= 0xFFF0;
        func_8012D2A0_ovl3(arg0, 3, 0x50, 0xA0);
        func_8010791C_ovl3(arg0, 0);
    } else {
        func_8012D2A0_ovl3(arg0, 0, 0x30, 0xC0);
        func_8010791C_ovl3(arg0, 1);
    }
}
