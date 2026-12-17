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

void func_800015B4(Obj *, s32, f32, f32, f32);
void func_8000161C(Obj *);
void func_80001684(Obj *, s32);
extern u8 D_800F3BC0[];
extern u8 D_800F3DA0[];
extern Obj D_801055C0;
extern s32 D_801056CC;
extern s16 D_801056D4;
extern s16 D_801056D6;
extern s16 D_801056D8;
extern s16 D_801056DA;
extern s32 D_801056EC;
extern Obj D_80105B80[];
extern s32 D_8010612C;
extern s32 D_80106470;
extern s16 D_8010648C;

/* func_800DEAAC_ovl1 - name: sceneInit()
 *
 * Sets up overlay 1's scene: a root node and three scene nodes under it, each drawing the mesh at
 * 0x800F3BC0 / 0x800F3DA0, the middle one far behind (-32767), the others far in front (inferred).
 */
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
