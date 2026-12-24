#include "common.h"

typedef struct {
    u8 pad0[0x14];
    void *unk14;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C[4][4];
    u8 pad5C[0x80];
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares the three scene nodes and D_80156D40 */
extern Obj D_80156C60;
extern Obj D_80156F70;
extern Obj D_80158028;
extern s32 *D_80156D40[10];
#endif
extern u8 D_801509AC[];
extern u32 D_80158144;
extern u16 D_8015813C;
extern u16 D_8015813E;
extern u16 D_80158140;
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000D3F0 and func_80010FC4; func_80002268 has the type of its definition. */
void func_80010E50(f32 (*)[4], f32, f32, f32);
void func_80002268(SceneNode *first);
#else
void func_8000D3F0(Obj *, s32 *);
void func_80010E50(f32 (*)[4], f32, f32, f32);
void func_80010FC4(f32 (*)[4], f32, f32, f32);
void func_80002268(Obj *);
#endif

/* func_801463F0_ovl3 - name: animateMenuModels()
 *
 * Each frame: every other frame gives D_80156C60 the next of D_80156D68's versions (order D_801509AC, 49 steps);
 * while D_8015813C's bits 4-7 are set turns D_80158028 a step (D_8015813E counts down); updates the matrices.
 */
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode (this file's Obj: +0x1C the matrix against the parent). */
void func_801463F0_ovl3(void) {
    SceneNode *o;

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
            func_80010E50(o->local, 0.0f, 90 - D_8015813E * D_80158140, 0.0f);
        } else {
            func_80010E50(o->local, 0.0f, D_8015813E * D_80158140, 0.0f);
        }
        func_80010FC4(o->local, 570.0f, 0.0f, -700.0f);
    }
    func_80002268(&D_80156F70);
    func_80002268(&D_80156C60);
    func_80002268(&D_80158028);
}
#else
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
#endif
