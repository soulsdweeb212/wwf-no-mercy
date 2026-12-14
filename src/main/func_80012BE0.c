#include "common.h"

#ifdef TARGET_PC
/* PC: the matrices hold floats, as port_decls.h declares the functions that take them. */
typedef struct Mtx40 {
    f32 m[4][4];
} Mtx40;
#else
typedef struct Mtx40 {
    s32 m[16];
} Mtx40;
#endif
typedef struct Bone {
    f32 pos[3];
    f32 rot[3];
    f32 prevPos[3];
    f32 prevRot[3];
    char pad30[0x4C];
} Bone;
#ifndef TARGET_PC /* on PC, the record is port.h's SceneNode */
typedef struct Joint {
    char pad0[0x1C];
    Mtx40 mtx;
    char pad5C[0x80];
} Joint;
#endif
extern s8 D_80047ED0[];
extern s8 D_80047EF8[];
extern s8 D_80047F0C[];
extern s8 D_80047F40[];
extern f32 D_80047F54[];
extern f32 D_80047F68[];
extern f32 D_80047F7C[];
extern f32 D_80047FB8[];
extern f32 D_80047FCC[];
extern f32 *D_80047FE0[];
extern s8 D_8006A268[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern Joint D_80091CC0[];
#endif
extern Bone D_800A1130[][23];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(Mtx40 *, Mtx40 *, Mtx40 *);
#endif
void func_80010E50(Mtx40 *, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(Mtx40 *, f32, f32, f32);
#endif
void func_80038A00(Mtx40 *, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038AC0 and func_80038B20 */
void func_80038AC0(Mtx40 *, f32, f32, f32);
void func_80038B20(Mtx40 *, f32, f32, f32, f32 *, f32 *, f32 *);
#endif

void func_80012BE0(s16 p) {
    Mtx40 mats[20];
    Mtx40 m;
    u32 i;
    s32 j;
    s32 parent;
#ifdef TARGET_PC
    SceneNode *joint;
#else
    s32 k;
    Joint *joint;
    Joint *t;
#endif
    Bone *b;
    f32 *rot;

    for (i = 1; i < 20; i++) {
        j = D_80047EF8[i];
#ifdef TARGET_PC
        joint = &D_80091CC0[p][j];
#else
        k = p * 0x1810;
        t = &D_80091CC0[j];
        joint = (Joint *)(k + (s32)t);
#endif
        b = &D_800A1130[p][j];
        rot = b->rot;
        parent = D_80047F0C[j];
        if (parent != 0) {
#ifdef TARGET_PC
            func_80038B20(mats[parent].m, D_80047ED0[j * 2] - D_80047ED0[parent * 2],
#else
            func_80038B20(&mats[parent], D_80047ED0[j * 2] - D_80047ED0[parent * 2],
#endif
                          D_80047ED0[j * 2 + 1] - D_80047ED0[parent * 2 + 1], 0.0f, rot, &b->rot[1], &b->rot[2]);
        }
        func_80010E50(&mats[j], b->pos[0], b->pos[1], b->pos[2]);
        func_80010FC4(&mats[j], b->rot[0], b->rot[1], b->rot[2]);
        if (D_80047F40[j] == -1) {
#ifdef TARGET_PC
            func_80038AC0(m.m, -D_80047ED0[j * 2], -D_80047ED0[j * 2 + 1], 0.0f);
#else
            func_80038AC0(&m, -D_80047ED0[j * 2], -D_80047ED0[j * 2 + 1], 0.0f);
#endif
        } else {
            func_80038A00(&m, D_80047F54[D_8006A268[p]], D_80047F68[D_8006A268[p]], D_80047F7C[D_8006A268[p]]);
            func_80010FC4(&m, D_80047FE0[D_80047F40[j]][D_8006A268[p]] - D_80047ED0[j * 2],
                          D_80047FB8[D_8006A268[p]] - D_80047ED0[j * 2 + 1], D_80047FCC[D_8006A268[p]]);
        }
#ifdef TARGET_PC
        func_80001E08(m.m, mats[j].m, joint->local);
#else
        func_80001E08(&m, &mats[j], &joint->mtx);
#endif
        {
            Bone *e = &D_800A1130[p][j];
            e->prevRot[0] = e->rot[0];
            e->prevRot[1] = e->rot[1];
            e->prevRot[2] = e->rot[2];
            e->prevPos[0] = e->pos[0];
            e->prevPos[1] = e->pos[1];
            e->prevPos[2] = e->pos[2];
        }
    }
}
