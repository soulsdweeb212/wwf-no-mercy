#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
extern void func_800015B4(void *, s32, f32, f32, f32);
#endif
extern void func_8000161C(void *);
extern void func_80001684(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
extern void func_80001E08(void *, void *, void *);
#endif
extern void func_8000A4DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80035040 */
extern void func_80035040(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
extern void func_80035750(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_800DB654();
extern void func_800DB954();
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801520B0, a SceneNode */
typedef struct { char pad0[0x14]; char *p14; char pad18; s8 f19; char pad1a[0x82]; char f9C[4]; } S20B0;
extern S20B0 D_801520B0;
#endif
#ifdef TARGET_PC /* on PC, two lists of 0x100 commands, 16 bytes each (the N64's 0x800 bytes hold 0x100 of 8) */
extern Gfx D_80152190[2][0x100];
#else
extern u32 D_80152190[];
#endif
extern s16 D_80153190;

void func_800DBB88(void) {
    char sp28[64];
    char sp68[64];
    f32 z = 0.0f;
    f32 a = 240.0f;
    f32 b = -1.0f;
    u32 i;
#ifndef TARGET_PC
    u32 *p;
#endif

    func_8000A4DC(1);
    func_800015B4(&D_801520B0, 5, z, z, z);
    func_80001684(&D_801520B0, 0);
    func_8000161C(&D_801520B0);
    func_80035750(sp28, z, 480.0f, z, a, b, 10.0f, 1.0f);
    func_80035040(sp68, z, a, b, z, a, z, z, b, z);
#ifdef TARGET_PC
    func_80001E08(sp68, sp28, D_801520B0.unk9C);
    D_801520B0.unk19 = 1;
    D_801520B0.work->key |= 0x80;
    D_801520B0.work->unk24 = -5000.0f;
    D_801520B0.work->unkC[5] = 100.0f;
    for (i = 0; i < 2; i++) {
        D_80152190[i][0].w0 = 0xDF000000;
        D_80152190[i][0].w1 = 0;
    }
#else
    func_80001E08(sp68, sp28, D_801520B0.f9C);
    D_801520B0.f19 = 1;
    *(u32 *)D_801520B0.p14 |= 0x80;
    *(f32 *)(D_801520B0.p14 + 0x24) = -5000.0f;
    *(f32 *)(D_801520B0.p14 + 0x20) = 100.0f;
    p = D_80152190;
    for (i = 0; i < 2; i++) {
        p[0] = 0xDF000000;
        p[1] = 0;
        p += 0x200;
    }
#endif
    D_80153190 = 0;
    func_800DB654();
    func_800DB954();
}
