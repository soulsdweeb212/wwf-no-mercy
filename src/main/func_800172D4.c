#include "common.h"

extern void func_80013FFC(s16, f32, s16);
#ifndef TARGET_PC /* on PC, bcopy is declared below, with the types of its definition */
extern s32 bcopy();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80076CF8 and D_800A4050 */
extern struct { s32 a; s32 b; } D_80076CF8[];
extern s32 D_800A4480[][0x5B0 / 4];
#endif

#ifdef TARGET_PC
void *bcopy(const void *, void *, s32);

#endif
void func_800172D4(s16 arg0, s16 arg1) {
#ifdef TARGET_PC
    /* PC: v is the address of a heap block, an s32 on the N64, and D_800A4480 is the address of part 20's texture
     * field. */
    u8 *v;
#else
    s32 v;
#endif
    switch (arg1) {
    case 1:
        func_80013FFC(0, 0.25f, 1);
        break;
    case 2:
        func_80013FFC(0, -0.25f, 1);
        break;
    case 3:
#ifdef TARGET_PC
        v = D_80076CF8[arg0][1];
#else
        v = D_80076CF8[arg0].b;
#endif
        if (v != 0) {
#ifdef TARGET_PC
            bcopy(v, D_800A4050[arg0][20].tex, 0x808);
#else
            bcopy(v, D_800A4480[arg0][0], 0x808);
#endif
        }
        break;
    case 4:
#ifdef TARGET_PC
        v = D_80076CF8[arg0][0];
#else
        v = D_80076CF8[arg0].a;
#endif
        if (v != 0) {
#ifdef TARGET_PC
            bcopy(v, D_800A4050[arg0][20].tex, 0x808);
#else
            bcopy(v, D_800A4480[arg0][0], 0x808);
#endif
        }
        break;
    }
}
