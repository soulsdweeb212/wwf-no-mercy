#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(void *, s32, f32, f32, f32);
#endif
void func_8000161C(void *);
void func_80001684(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 and func_80035040 */
void func_80001E08(void *, void *, void *);
void func_80035040(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
void func_80035750(void *, f32, f32, f32, f32, f32, f32, f32);

void func_800DC3F8(void *arg0) {
    char sp28[64];
    char sp68[64];
    f32 z = 0.0f;
    f32 a = 240.0f;
    f32 b = -1.0f;

    func_800015B4(arg0, 5, z, z, z);
    func_80001684(arg0, 0);
    func_8000161C(arg0);
    func_80035750(sp28, z, 480.0f, z, a, b, 10.0f, 1.0f);
    func_80035040(sp68, z, a, b, z, a, z, z, b, z);
#ifdef TARGET_PC
    func_80001E08(sp68, sp28, ((SceneNode *)arg0)->unk9C);
    ((SceneNode *)arg0)->unk19 = 1;
    ((SceneNode *)arg0)->work->key |= 0x80;
    ((SceneNode *)arg0)->work->unk24 = -5000.0f;
    ((SceneNode *)arg0)->work->unkC[5] = 100.0f;
#else
    func_80001E08(sp68, sp28, (char *)arg0 + 0x9C);
    *((s8 *)arg0 + 0x19) = 1;
    **(u32 **)((char *)arg0 + 0x14) |= 0x80;
    *(f32 *)(*(char **)((char *)arg0 + 0x14) + 0x24) = -5000.0f;
    *(f32 *)(*(char **)((char *)arg0 + 0x14) + 0x20) = 100.0f;
#endif
}
