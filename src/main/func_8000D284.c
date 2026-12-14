#include "common.h"

#ifndef TARGET_PC /* on PC, the records are port.h's WorkBlock, SceneNode and ModelPart */
typedef struct Nd { int f0; int f4; struct Nd *f8; } Nd;
typedef struct A0_8000D284 { int p[5]; Nd *f14; } A0;
typedef struct A1_8000D284 {
    u8 p0[2]; u8 b2; u8 p3; u8 b4; u8 b5; u8 p6[0xe]; void *f14; u8 p18[0x10];
    Nd *f28; Nd *f2c;
} A1;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800016E4 and func_8000D24C */
extern void *func_800016E4();
extern void func_8000D24C(Nd *, void *, s16, s16);
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. a2 and a3 are addresses, int on the N64. The N64 code passes nothing to the first func_800016E4 call in C, but
 * a0 still holds this function's first argument there. */
void func_8000D284(void *node, void *part, void *a2, void *a3) {
    SceneNode *a0 = node;
    ModelPart *a1 = part;
    WorkBlock *s1 = a0->work;

    if (a1->unk2C == NULL) a1->unk2C = func_800016E4(a0);
    if (a1->unk28 == NULL) a1->unk28 = func_800016E4(a0);
    s1->next = NULL;
    func_8000D24C(s1, a1->vtx, a1->vtxCount - (a1->unk5 + a1->unk4), a1->unk5 + a1->unk4);
    if (a1->unk5 > 0) {
        s1 = s1->next = a1->unk2C;
        a1->unk2C->node = a2;
        func_8000D24C(a1->unk2C, a1->vtx, a1->unk5, a1->unk4);
    } else {
        func_8000D24C(a1->unk2C, a1->vtx, 0, 0);
    }
    s1->next = NULL;
    if (a1->unk4 > 0) {
        s1 = s1->next = a1->unk28;
        a1->unk28->node = a3;
        func_8000D24C(a1->unk28, a1->vtx, a1->unk4, 0);
    } else {
        func_8000D24C(a1->unk28, a1->vtx, 0, 0);
    }
    s1->next = NULL;
}
#else
void func_8000D284(A0 *a0, A1 *a1, int a2, int a3) {
    Nd *s1;
    Nd *s2 = a0->f14;
    if (a1->f2c == 0) a1->f2c = func_800016E4();
    if (a1->f28 == 0) a1->f28 = func_800016E4(a0);
    s1 = s2;
    s1->f8 = 0;
    func_8000D24C(s1, a1->f14, (s8)a1->b2 - ((s8)a1->b5 + (s8)a1->b4), (s8)a1->b5 + (s8)a1->b4);
    if ((s8)a1->b5 > 0) {
        s1 = s1->f8 = a1->f2c;
        a1->f2c->f4 = a2;
        func_8000D24C(a1->f2c, a1->f14, (s8)a1->b5, (s8)a1->b4);
    } else {
        func_8000D24C(a1->f2c, a1->f14, 0, 0);
    }
    s1->f8 = 0;
    if ((s8)a1->b4 > 0) {
        s1 = s1->f8 = a1->f28;
        a1->f28->f4 = a3;
        func_8000D24C(a1->f28, a1->f14, (s8)a1->b4, 0);
    } else {
        func_8000D24C(a1->f28, a1->f14, 0, 0);
    }
    s1->f8 = 0;
}
#endif
