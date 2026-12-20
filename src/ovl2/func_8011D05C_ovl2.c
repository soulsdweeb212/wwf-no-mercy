#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Light;

#ifdef TARGET_PC
/* PC: a model's shape is port_decls.h's SceneModelShape (rows of D_801318A0), whose first two fields are addresses. */
typedef SceneModelShape Model;
#else
typedef struct {
    u32 unk0;
    u8 *unk4;
    u16 unk8;
    u16 unkA;
    u32 unkC;
} Model;
#endif

#ifdef TARGET_PC
/* PC: a list's entry is port_decls.h's SceneModelInfo, the type SceneModel's unk0 points at. */
typedef SceneModelInfo Info;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Info;
#endif

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    s16 end;
} Pos;

typedef struct Node {
    s32 unk0;
    s32 unk4;
    struct Node *unk8;
    u8 *unkC;
#ifdef TARGET_PC
    /* PC: the node's display list, a list of port.h's commands (port.h's SceneNode calls it dl). */
    Gfx *unk10;
#else
    u8 *unk10;
#endif
    Light *unk14;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    s8 unk1B;
    f32 unk1C[4][4];
    u8 pad5C[0x80];
} Node;

typedef struct {
    Info *unk0;
    Model *unk4;
    Node unk8;
    s16 unkE4;
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s8 unkEE;
    s8 unkEF;
    u8 padF0[4];
} Spr;

typedef struct {
    Pos *unk0;
    Info **unk4;
} Unk80132CC0;

#ifdef TARGET_PC
/* PC: the type of the definition (src/main/func_80001684.c). */
void func_80001684(void *, s8);
#else
void func_80001684(Node *, s32);
#endif
s32 func_80036110(void);
void func_80035D50(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares the display list D_800F3DA0 */
extern u8 D_800F3DA0[];
#endif
extern Model D_801318A0[];
extern s16 D_801525B4;
extern s16 D_801525BA;

/* func_8011D05C_ovl2 - name: fillSceneModels(list, models, choice, z)
 *
 * Fills scene models (0xF4 bytes each, from models on) from list, a row of D_80132CC0 (+0 its places: x, y, z and an
 * end mark; +4 its sets of info records): model k gets info record k of set `choice`, its shape (row info +0x00 of
 * D_801318A0; row 0 hides the model), its place (y is 0 and z is moved by z when z is not 0), a random number 0 to 7
 * at +0xEF, and its node (+8) linked to the next model's. It stops at the place whose end mark is set, or when
 * D_801525B4 counts 0x20 models in all (the last node then links to nothing). Returns how many it filled.
 *
 * Worth knowing:
 *   - For info records whose +2 is 7, D_801525BA keeps the largest of their +1.
 */
#ifdef TARGET_PC
/* PC: the models are port_decls.h's SceneModel, as their caller func_8011D2F8_ovl2 hands them over, and each one's
 * node (+0x08) is port.h's SceneNode, which takes more room on the PC: this version reaches the node's fields by their
 * names, where the N64 view (Spr, Node) reaches them by their N64 offsets. A list's entries are SceneModelInfo, the
 * shapes SceneModelShape. */
s32 func_8011D05C_ovl2(Unk80132CC0 *arg0, SceneModel *arg1, s32 arg2, s32 arg3) {
    s32 n = 0;
    Pos *q = arg0->unk0;
    Info *t = arg0->unk4[arg2];
    SceneNode *node;

    while (q->end == 0) {
        arg1->unk0 = t;
        arg1->unk4 = &D_801318A0[t->unk0];
        if (t->unk2 & 0x20) {
            arg1->unkEC = -1;
        } else {
            arg1->unkEC = 0;
        }
        arg1->unkEF = func_80036110() % 8;
        arg1->node.unk1A = 0;
        node = &arg1->node;
        if (t->unk0 != 0) {
            node->vtx = arg1->unk4->vtx;
            node->unk1B = arg1->unk4->vtxCount;
            node->dl = D_800F3DA0;
            if (t->unk2 & 0x20) {
                node->work->unk24 = 0.0f;
            } else {
                node->work->unk24 = -32768.0f;
            }
            if (t->unk2 == 7 && D_801525BA < t->unk1) {
                D_801525BA = t->unk1;
            }
            arg1->unkE4 = q->x;
            if (arg3 != 0) {
                arg1->unkE6 = 0;
            } else {
                arg1->unkE6 = q->y;
            }
            arg1->unkE8 = q->z + arg3;
            func_80035D50(node->local, 0.0f, 0.0f, 0.0f, 1.0f, arg1->unkE4, arg1->unkE6, arg1->unkE8);
            node->unk18 &= 0x7F;
        } else {
            node->dl = D_800F3DA0;
            node->unk18 = 0x80;
        }
        func_80001684(node, node->unk1B);
        node->next = &arg1[1].node;
        t++;
        q++;
        n++;
        arg1++;
        D_801525B4++;
        if (D_801525B4 >= 0x20) {
            node->next = NULL;
            break;
        }
    }
    return n;
}
#else
s32 func_8011D05C_ovl2(Unk80132CC0 *arg0, Spr *arg1, s32 arg2, s32 arg3) {
    s32 n = 0;
    Pos *q = arg0->unk0;
    Info *t = arg0->unk4[arg2];
    Node *node;

    while (q->end == 0) {
        arg1->unk0 = t;
        arg1->unk4 = &D_801318A0[t->unk0];
        if (t->unk2 & 0x20) {
            arg1->unkEC = -1;
        } else {
            arg1->unkEC = 0;
        }
        arg1->unkEF = func_80036110() % 8;
        arg1->unk8.unk1A = 0;
        node = &arg1->unk8;
        if (t->unk0 != 0) {
#ifdef TARGET_PC
            /* PC: the node takes the shape's vertices and their count (SceneModelShape's vtx and vtxCount, at +0x04 and
             * +0x08 on the N64). */
            arg1->unk8.unkC = arg1->unk4->vtx;
            arg1->unk8.unk1B = arg1->unk4->vtxCount;
#else
            arg1->unk8.unkC = arg1->unk4->unk4;
            arg1->unk8.unk1B = arg1->unk4->unk8;
#endif
            arg1->unk8.unk10 = D_800F3DA0;
            if (t->unk2 & 0x20) {
                arg1->unk8.unk14->unk24 = 0.0f;
            } else {
                arg1->unk8.unk14->unk24 = -32768.0f;
            }
            if (t->unk2 == 7 && D_801525BA < t->unk1) {
                D_801525BA = t->unk1;
            }
            arg1->unkE4 = q->x;
            if (arg3 != 0) {
                arg1->unkE6 = 0;
            } else {
                arg1->unkE6 = q->y;
            }
            arg1->unkE8 = q->z + arg3;
            func_80035D50(node->unk1C, 0.0f, 0.0f, 0.0f, 1.0f, arg1->unkE4, arg1->unkE6, arg1->unkE8);
            node->unk18 &= 0x7F;
        } else {
            arg1->unk8.unk10 = D_800F3DA0;
            arg1->unk8.unk18 = 0x80;
        }
        func_80001684(node, node->unk1B);
        node->unk8 = &arg1[1].unk8;
        t++;
        q++;
        n++;
        arg1++;
        D_801525B4++;
        if (D_801525B4 >= 0x20) {
            node->unk8 = NULL;
            break;
        }
    }
    return n;
}
#endif
