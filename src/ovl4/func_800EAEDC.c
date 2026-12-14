#include "common.h"

typedef struct { u8 pad0[0x10]; s32 f10; u8 padx[4]; s32 f18; u8 pad1[0x80 - 0x1C]; u16 f80; u8 pad2[0xA2 - 0x82]; s16 fA2; u8 pad3[0x2EC - 0xA4]; u8 f2EC; u8 pad4[3]; } X;
typedef struct { u8 pad0[0xF0]; u8 fF0; } Y;
typedef struct { u8 pad[0x20]; u16 f20; u8 pad2[0x2C - 0x22]; SLOT_OF(Y) p; } Z;
typedef struct { u16 f0; u8 pad[0x358 - 2]; } Ent;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A10 ((Ent *)(D_80159990 + 0x80))
#define D_80159A14 ((Ent *)(D_80159990 + 0x84))
#define D_80159A44 ((Ent *)(D_80159990 + 0xB4))
#else
extern Ent D_80159A10[], D_80159A14[], D_80159A44[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(void *, s32);
#endif
s32 func_8012BF50(void *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
void func_8012C00C(void *, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(void *, f32, s32, s32);
#endif
void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_8012FFF0 */
void func_8012F848(void *, s32, s32);
void func_8012FFF0(void *);
#endif
s32 func_80130364(void *, s32, s32);

typedef struct { u8 pad[0x2C]; SLOT_OF(X) p; } Z2;
void func_800EAEDC(Z2 *arg0) {
    s32 v;
    SLOT_PTR(X, arg0->p)->f80 |= 0x20;
    switch (SLOT_PTR(X, arg0->p)->f18) {
    case 0:
        func_8012F848(SLOT_PTR(X, arg0->p), 0x2ECC, 3);
        if (!(D_80159A14[SLOT_PTR(X, arg0->p)->f10].f0 & 2)) {
            D_80159A44[SLOT_PTR(X, arg0->p)->f10].f0 += SLOT_PTR(X, arg0->p)->f2EC;
        }
        SLOT_PTR(X, arg0->p)->f18++;
        break;
    case 1:
        v = func_8012BF50(SLOT_PTR(X, arg0->p), 0, -1);
        if (v != -1 && (v >= 4 || !(D_80159A10[v].f0 & 8))) {
            func_8012C00C(SLOT_PTR(X, arg0->p), 4.0f);
        }
        if (SLOT_PTR(X, arg0->p)->fA2 <= 0) {
            func_8012FFF0(SLOT_PTR(X, arg0->p));
            if (((Z *)arg0)->f20 & 4) {
                func_8012F848(SLOT_PTR(X, arg0->p), func_80130364(arg0, 5, 0), 3);
                func_800EB6D4(SLOT_PTR(X, arg0->p), 3);
                SLOT_PTR(X, arg0->p)->f18 = 2;
                ((Y *)SLOT_PTR(X, arg0->p))->fF0 &= 0xFD;
            } else {
                func_8012F848(SLOT_PTR(X, arg0->p), func_80130364(arg0, 6, 0), 1);
                SLOT_PTR(X, arg0->p)->f18++;
            }
        }
        break;
    case 2:
        func_8012C00C(SLOT_PTR(X, arg0->p), 12.0f);
        func_8012F660(arg0, 0);
        break;
    }
    func_8012C928(SLOT_PTR(X, arg0->p), 1.0f, 0, 2);
}
