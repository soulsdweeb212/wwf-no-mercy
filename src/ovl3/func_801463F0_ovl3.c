#include "common.h"

typedef struct {
    u8 pad0[0x14];
    void *unk14;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C[4][4];
    u8 pad5C[0x80];
} Obj;

extern Obj D_80156C60;
extern Obj D_80156F70;
extern Obj D_80158028;
extern s32 *D_80156D40[10];
extern u8 D_801509AC[];
extern u32 D_80158144;
extern u16 D_8015813C;
extern u16 D_8015813E;
extern u16 D_80158140;
void func_8000D3F0(Obj *, s32 *);
void func_80010E50(f32 (*)[4], f32, f32, f32);
void func_80010FC4(f32 (*)[4], f32, f32, f32);
void func_80002268(Obj *);

/* func_801463F0_ovl3 - name: animateMenuModels()
 *
 * Each frame: every other frame gives D_80156C60 the next of D_80156D68's versions (order D_801509AC, 49 steps);
 * while D_8015813C's bits 4-7 are set turns D_80158028 a step (D_8015813E counts down); updates the matrices.
 */
void func_801463F0_ovl3(void) {
    Obj *o;

    D_80158144++;
    if ((D_80158144 & 1) == 0) {
        func_8000D3F0(&D_80156C60, D_80156D40[D_801509AC[D_80158144 / 2 % 49]]);
    }
    o = &D_80158028;
    if (D_8015813C & 0xF0) {
        D_8015813E--;
        if (D_8015813E == 0) {
            D_8015813C &= 0xFF0F;
        }
        if (D_8015813C & 1) {
            func_80010E50(o->unk1C, 0.0f, 90 - D_8015813E * D_80158140, 0.0f);
        } else {
            func_80010E50(o->unk1C, 0.0f, D_8015813E * D_80158140, 0.0f);
        }
        func_80010FC4(o->unk1C, 570.0f, 0.0f, -700.0f);
    }
    func_80002268(&D_80156F70);
    func_80002268(&D_80156C60);
    func_80002268(&D_80158028);
}
