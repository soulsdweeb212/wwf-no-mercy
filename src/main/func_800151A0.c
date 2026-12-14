#include "common.h"

extern f32 func_8000567C(f32);
extern s16 func_800147DC(f32, f32);
extern s32 func_80023234(s32);
extern f64 D_80055C70;
extern f64 D_80055C78;
extern s16 D_800A8968;

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose addresses take 8 bytes each. */
void func_800151A0(void *node, f32 x, f32 y, f32 z)
{
    SceneNode *arg0 = node;
    s32 s;
    if (D_800A8968 >= 10 && D_800A8968 != 30) {
        arg0->unk18 = 4;
        return;
    }
    if (func_8000567C(x) < 224.0f && func_8000567C(z) < 224.0f) {
        arg0->unk18 = 4;
        return;
    }
    if (y >= D_80055C70 && func_8000567C(x) < 230.0f && func_8000567C(z) < 230.0f) {
        arg0->unk18 = 4;
        return;
    }
    s = 0;
    if (x + z < 0.0) s = 2;
    s |= (x - z < 0.0);
    if (y >= D_80055C78 && func_800147DC(x, z)) {
        if (!func_80023234(s)) arg0->unk18 = 1;
        else arg0->unk18 = 2;
        return;
    }
    arg0->unk18 = func_80023234(s);
}
#else
void func_800151A0(s8 *arg0, f32 x, f32 y, f32 z)
{
    s32 s;
    if (D_800A8968 >= 10 && D_800A8968 != 30) {
        arg0[0x18] = 4;
        return;
    }
    if (func_8000567C(x) < 224.0f && func_8000567C(z) < 224.0f) {
        arg0[0x18] = 4;
        return;
    }
    if (y >= D_80055C70 && func_8000567C(x) < 230.0f && func_8000567C(z) < 230.0f) {
        arg0[0x18] = 4;
        return;
    }
    s = 0;
    if (x + z < 0.0) s = 2;
    s |= (x - z < 0.0);
    if (y >= D_80055C78 && func_800147DC(x, z)) {
        if (!func_80023234(s)) arg0[0x18] = 1;
        else arg0[0x18] = 2;
        return;
    }
    arg0[0x18] = func_80023234(s);
}
#endif
