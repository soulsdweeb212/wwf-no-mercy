#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Sub;

typedef struct Obj {
    void *unk0;
    s32 unk4;
    struct Obj *unk8;
    void *unkC;
    void *unk10;
    Sub *unk14;
    u8 pad18[0xC4];
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Obj *, s32, f32, f32, f32);
#endif
#ifdef TARGET_PC
/* PC: the types of the definitions of func_8000161C and func_80001684 (a node, and an s8 mode). */
void func_8000161C(void *);
void func_80001684(void *, s8);
#else
void func_8000161C(Obj *);
void func_80001684(Obj *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F3BC0, D_800F3DA0 and D_801055C0 */
extern u8 D_800F3BC0[];
extern u8 D_800F3DA0[];
extern Obj D_801055C0;
#endif
extern s32 D_801056CC;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_801056D4[4]; the N64's names of its entries 1 to 3 reach them through it (pc_rules 3.8),
 * and entry 0 is written [0]. */
#define D_801056D6 D_801056D4[1]
#define D_801056D8 D_801056D4[2]
#define D_801056DA D_801056D4[3]
#else
extern s16 D_801056D4;
extern s16 D_801056D6;
extern s16 D_801056D8;
extern s16 D_801056DA;
#endif
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056EC is its fourth (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056EC (D_801056E0[3])
#else
extern s32 D_801056EC;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80105B80 */
extern Obj D_80105B80[];
#endif
extern s32 D_8010612C;
extern s32 D_80106470;
extern s16 D_8010648C;

/* func_800DEAAC_ovl1 - name: sceneInit()
 *
 * Sets up overlay 1's scene: a root node and three scene nodes under it, each drawing the mesh at
 * 0x800F3BC0 / 0x800F3DA0, the middle one far behind (-32767), the others far in front (inferred).
 */
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode (Obj on the N64: +0x00 parent, +0x08 next, +0x0C vertices, +0x10 display
 * list, +0x14 work block, whose f32 at +0x24 is WorkBlock's unk24). */
void func_800DEAAC_ovl1(void) {
    SceneNode *p;
    s32 i;

    func_800015B4(&D_801055C0, 6, 0.0f, 0.0f, 0.0f);
    for (i = 0, p = D_80105B80; i < 3; i++, p++) {
        if (i < 2) {
            func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
        } else {
            func_800015B4(p, 6, 0.0f, 0.0f, 0.0f);
        }
        p->vtx = D_800F3BC0;
        p->dl = D_800F3DA0;
        func_80001684(p, 1);
        func_8000161C(p);
        if (i == 1) {
            p->work->unk24 = -32767.0f;
        } else {
            p->work->unk24 = 32767.0f;
        }
        p->parent = &D_801055C0;
        if (i < 2) {
            p->next = p + 1;
        }
    }
    D_801056CC = -1;
    D_8010612C = 0xFF;
    D_801056D4[0] = D_801056D6 = D_801056D8 = D_801056DA = 0x80;
    D_80106470 = 0;
    D_801056EC = 0;
    D_8010648C = 0;
}
#else
void func_800DEAAC_ovl1(void) {
    s32 pad[16];
    Obj *p;
    s32 i;

    func_800015B4(&D_801055C0, 6, 0.0f, 0.0f, 0.0f);
    for (i = 0, p = D_80105B80; i < 3; i++, p++) {
        if (i < 2) {
            func_800015B4(p, 0, 0.0f, 0.0f, 0.0f);
        } else {
            func_800015B4(p, 6, 0.0f, 0.0f, 0.0f);
        }
        p->unkC = D_800F3BC0;
        p->unk10 = D_800F3DA0;
        func_80001684(p, 1);
        func_8000161C(p);
        if (i == 1) {
            p->unk14->unk24 = -32767.0f;
        } else {
            p->unk14->unk24 = 32767.0f;
        }
        p->unk0 = &D_801055C0;
        if (i < 2) {
            p->unk8 = p + 1;
        }
    }
    D_801056CC = -1;
    D_8010612C = 0xFF;
    D_801056D4 = D_801056D6 = D_801056D8 = D_801056DA = 0x80;
    D_80106470 = 0;
    D_801056EC = 0;
    D_8010648C = 0;
}
#endif
