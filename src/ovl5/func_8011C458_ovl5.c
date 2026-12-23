#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct { s8 pad0[0xC]; Vec pos; } Obj;
typedef struct { s8 pad0[0x14]; Obj *obj; s8 pad18[0x44]; f32 mtx[4][4]; s8 pad9C[0x40]; } Wrestler;
typedef struct { Vec pos; s8 padC[0x70]; } Item;

void bcopy(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_8000E670(f32 *, f32 *, f32 *);
void func_8000E698(f32 *, f32 *, f32 *);
f32 func_80034EF0(f32);
void func_80035040(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 func_80036460(f32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_80038B20 and D_80091CC0 (SceneNode[4][28]). D_800A1190 is +0x60 of D_800A1130, the
 * four wrestlers' 23 model parts (0x7C bytes each; the Part of src/main/func_80012130.c): Item's pos is a part's
 * worldA. The PC reaches it through the parts. */
typedef struct {
    u8 pad0[0x60];  /* N64 +0x00 */
    Vec worldA;     /* +0x60 */
    u8 pad6C[0x10]; /* +0x6C */
} PartPlace;
extern PartPlace D_800A1130[];
#else
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
extern Wrestler D_80091CC0[];
extern Item D_800A1190[];
#endif

void func_8011C458_ovl5(s32 arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    Vec v;
    Vec pos;
    Vec rot;
    f32 m1[4][4];
    f32 m2[4][4];
    f32 a;
    f32 w;
#ifdef TARGET_PC
    /* PC: the N64 code steps through D_80091CC0's 4 * 28 scene nodes as one row (0xDC bytes a node). */
    SceneNode *node = &D_80091CC0[0][0] + arg0;
#endif

    if (arg1 != 0) {
#ifdef TARGET_PC
        /* PC: part arg0's worldA, as above. */
        bcopy(&D_800A1130[arg0].worldA, &v, sizeof(Vec));
#else
        bcopy(&D_800A1190[arg0].pos, &v, sizeof(Vec));
#endif
    } else {
#ifdef TARGET_PC
        /* PC: Obj is the node's first work block (+0x14); its position is the block's floats at +0x0C. */
        bcopy(&node->work->unkC[0], &v, sizeof(Vec));
#else
        bcopy(&D_80091CC0[arg0].obj->pos, &v, sizeof(Vec));
#endif
    }
    func_8000E670(&pos.x, &pos.y, &pos.z);
    func_8000E698(&rot.x, &rot.y, &rot.z);
    func_80035040(m1, pos.x, pos.y, pos.z, rot.x, rot.y, rot.z, 0.0f, 1.0f, 0.0f);
#ifdef TARGET_PC
    /* PC: Wrestler's mtx (+0x5C) is the node's world matrix. */
    func_80001E08(node->world, m1, m2);
#else
    func_80001E08(D_80091CC0[arg0].mtx, m1, m2);
#endif
    func_80038B20(m2, v.x, v.y, v.z, &v.x, &v.y, &v.z);
    a = (3.1415926 / 180) * 16.5;
    w = -v.z * func_80036460(a) / func_80034EF0(a);
    *arg2 = v.x * 160.0f / w;
    *arg3 = v.y * 120.0f / w;
    *arg2 = *arg2 + 160.0f;
    *arg3 = 120.0f - *arg3;
}
