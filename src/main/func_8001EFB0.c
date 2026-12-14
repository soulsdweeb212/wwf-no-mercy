#include "common.h"

extern void func_80010E50(void *, f32, f32, f32);
extern void func_80010FC4(void *, f32, f32, f32);
#ifdef TARGET_PC
/* PC: these names are inside the object at D_80051C7C. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80051C7C[];
#define D_80051C80 (D_80051C7C + 0x4)
#define D_80051C84 (D_80051C7C + 0x8)
#else
extern u8 D_80051C7C[], D_80051C80[], D_80051C84[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80082D40 */
extern u8 D_80082D40[];
#endif
extern s32 D_80083FD8;
extern s16 D_80083FDC;

void func_8001EFB0(void) {
#ifdef TARGET_PC
    /* PC: the records are port.h's SceneNode. */
    SceneNode *p = D_80082D40;
    u32 i = 0;
#else
    u8 *p = D_80082D40;
    u32 i = 0;
    u8 *f = p + 0x18;
#endif
    s32 j = 0;
    do {
#ifdef TARGET_PC
        void *q = p->local;
#else
        u8 *q = p + 0x1C;
#endif
        func_80010E50(q, 0.0f, 0.0f, 0.0f);
        i++;
        func_80010FC4(q, *(f32 *)(D_80051C7C + j), *(f32 *)(D_80051C80 + j), *(f32 *)(D_80051C84 + j));
#ifdef TARGET_PC
        j += 12;
        p->unk18 &= 0x7F;
        p++;
#else
        p += 0xDC;
        j += 12;
        *f &= 0x7F;
        f += 0xDC;
#endif
    } while (i < 9);
    D_80083FDC = 0;
    D_80083FD8 = 0;
}
