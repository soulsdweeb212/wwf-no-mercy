#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and WorkBlock, whose fields have other names than here. */
typedef SceneNode Model;
#define node work
#define flags unk18
#else
typedef struct {
    s32 unk0;
    char pad4[0x20];
    f32 unk24;
} Node;

typedef struct Model {
    s32 unk0;
    s32 unk4;
    struct Model *next;
    s32 vtx;
    s32 dl;
    Node *node;
    u8 flags;
    char pad19[3];
    f32 mtx[4][4]; /* 0x1C */
    char pad5C[0x80];
} Model;
#endif

#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
typedef ModelPart Sprite;
#else
typedef struct { char pad[0x34]; } Sprite;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Model *, s32, f32, f32, f32);
#endif
void func_8000161C(Model *);
void func_80001684(Model *, s32);
void func_80002268(Model *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C548 and func_8000C58C */
void func_8000C548(Model *, Sprite *, s32, f32, f32, f32);
void func_8000C58C(Model *, Sprite *, s32, s16, s32, s32, Model *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CA18 */
void func_8000CA18(Sprite *, s16, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010314 */
s32 func_80010314(Sprite *, s16 *, u16 *, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001062C */
void func_8001062C(Model *, Sprite *, s32, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FD4 */
void func_80010FD4(f32 (*)[4], f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AEE0 */
void func_8001AEE0(s32);
#endif
void func_8001AF80(Sprite *, s32, s32);
void func_8001CD34(void);
void func_8001D8EC(void);
void func_8001DB4C(void);
void func_8001EB18(void);
void func_80038900(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

extern s16 D_80050040[], D_80050044[], D_80050064[], D_80050068[], D_80050070[], D_80050098[], D_800500A0[], D_800500A8[], D_80050338[], D_80050348[];
extern u16 D_80050048[], D_8005006C[], D_80050084[], D_8005009C[], D_800500B0[], D_8005034C[], D_8005035C[];
extern s16 D_800507B4[], D_800507C4[];
extern u16 *D_800507D4[];
#ifndef TARGET_PC /* on PC, port_decls.h declares these arrays and single records */
extern Model D_800785B0[], D_8007A290, D_8007A3B0[], D_8007AB28;
extern Sprite D_80079B30[], D_8007A048[], D_8007A080[], D_8007A228[], D_8007A370[], D_8007A9B8[], D_8007AC08[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007A044, D_8007A07C, D_8007A220, D_8007A36C and D_8007AC04 */
extern s32 D_8007A044, D_8007A07C, D_8007A220, D_8007A36C, D_8007AC04;
#endif
extern f32 D_8007D780, D_8007D784, D_8007D788;
extern s32 D_8007D790;
extern s16 D_8007D794, D_8007D798;
extern s32 D_8007D79C, D_8007D7A0;
extern u32 D_80097EC0;
extern u8 D_80097FD8;
extern s16 D_8009FDE0, D_800A8968, D_800A9352;

/* Builds the models of an arena: D_800785B0 is the chain of 2 + 1 + 10 + 4 * 3 parts (the last 12 are three parts turned
 * by 0, 90, 180 and 270 degrees), D_8007A290 a single part that only exists with bit 0x100000 of D_80097EC0, and D_8007A3B0
 * (7 parts) with D_8007AB28 the set that is only shown with bit 0x10000. Arena 0x1E has only the first 2 and the 12 parts and
 * uses the list of arena 1 for the second one. Each corner of the ring is three model parts (Sprite here is
 * func_8000C398.c's model part, 0x34 bytes): the meshes D_800500A0 (0x54B, 0x54C, 0x54D; with bit 0x10000, D_800500A8,
 * whose first is 0x569) with the palettes D_800500B0 (0x7F7, 0x7F9, 0x7FB), each part's texture the id after its
 * palette (func_8000C58C, func_8000CA18). */
void func_8001B548(s16 arg0) {
    f32 mtx[4][4];
    Model *model = D_800785B0;
    Sprite *sprite = D_80079B30;
    u32 i;
    u32 k;
    s16 arena;
    s32 type;

    D_800A8968 = arg0;
    D_8007D798 = arg0;
    D_8009FDE0 = 0;
    D_800A9352 = 0;
    D_8007D794 = 0;
    if (arg0 == 0x1E) {
        arena = 1;
    } else {
        arena = arg0;
    }
    if (D_80097EC0 & 0x10000) {
#ifdef TARGET_PC
        D_8007A044 = func_80010314(&D_8007A048, D_80050044, D_80050048, 1);
#else
        D_8007A044 = func_80010314(D_8007A048, D_80050044, D_80050048, 1);
#endif
        D_8007A07C = func_80010314(D_8007A080, D_800507C4, D_800507D4[arena], 8);
        D_8007A220 = func_80010314(D_8007A228, D_80050068, D_8005006C, 2);
#ifdef TARGET_PC
        D_8007AC04 = func_80010314(&D_8007AC08, D_80050348, D_8005035C, 1);
        func_8001AEE0(D_8007AC04);
        func_8001AF80(&D_8007AC08, 0xFF, 0);
#else
        D_8007AC04 = func_80010314(D_8007AC08, D_80050348, D_8005035C, 1);
        func_8001AEE0(D_8007AC04);
        func_8001AF80(D_8007AC08, 0xFF, 0);
#endif
    } else {
#ifdef TARGET_PC
        D_8007A044 = func_80010314(&D_8007A048, D_80050040, D_80050048, 1);
#else
        D_8007A044 = func_80010314(D_8007A048, D_80050040, D_80050048, 1);
#endif
        D_8007A07C = func_80010314(D_8007A080, D_800507B4, D_800507D4[arena], 8);
        if (D_8007D798 != 0x1E) {
            D_8007A220 = func_80010314(D_8007A228, D_80050064, D_8005006C, 2);
        }
        D_8007AC04 = 0;
    }
    func_8000C548(model, sprite++, 6, 0.0f, 0.0f, 0.0f);
#ifdef TARGET_PC
    func_8001062C(model, &D_8007A048, D_8007A044, 0);
#else
    func_8001062C(model, D_8007A048, D_8007A044, 0);
#endif
    func_8000161C(model);
    model->node->unk24 = 0.0f;
    model->next = model + 1;
    model++;
    func_8000C548(model, sprite++, 6, 0.0f, 0.0f, 0.0f);
    func_8001062C(model, D_8007A080, D_8007A07C, 0);
    func_8000161C(model);
    model->node->unk24 = 150.0f;
    model->next = model + 1;
    model++;
    if (D_8007D798 != 0x1E) {
        func_8000C548(model, sprite++, 0, 0.0f, 0.0f, 0.0f);
        func_8001062C(model, D_8007A228, D_8007A220, 0);
        func_8000161C(model);
        model->node->unk24 = 400.0f;
        model->next = model + 1;
        model++;
        for (i = 0; i < 10; i++, model++, sprite++) {
            func_8000C548(model, sprite, 0, 0.0f, 0.0f, 0.0f);
            func_8000C58C(model, sprite, 0, D_80050070[i], 0, 0, model + 1);
            func_8000CA18(sprite, D_80050084[i] + 1, D_80050084[i]);
            model->node->unk24 = 0.0f;
        }
    }
    for (i = 0; i < 4; i++) {
        func_80010FD4(mtx, i * 90.0);
        for (k = 0; k < 3; k++, model++, sprite++) {
            func_8000C548(model, sprite, 3, 0.0f, 0.0f, 0.0f);
            if (D_80097EC0 & 0x10000) {
                func_8000C58C(model, sprite, 0, D_800500A8[k], 0, 0, model + 1);
            } else {
                func_8000C58C(model, sprite, 0, D_800500A0[k], 0, 0, model + 1);
            }
            func_8000CA18(sprite, D_800500B0[k] + 1, D_800500B0[k]);
#ifdef TARGET_PC
            func_80038900(mtx, model->local, model->local);
#else
            func_80038900(mtx, model->mtx, model->mtx);
#endif
            if (((D_80097EC0 >> 16) & 1) & (k == 2)) {
                model->flags |= 0x80;
            }
        }
    }
    model[-1].next = NULL;
    func_80002268(D_800785B0);
    model = &D_8007A290;
    func_800015B4(model, 0, 0.0f, 0.0f, 0.0f);
    if (D_80097EC0 & 0x100000) {
#ifdef TARGET_PC
        D_8007A36C = func_80010314(&D_8007A370, D_80050098, D_8005009C, 1);
        func_8001062C(model, &D_8007A370, D_8007A36C, 0);
#else
        D_8007A36C = func_80010314(D_8007A370, D_80050098, D_8005009C, 1);
        func_8001062C(model, D_8007A370, D_8007A36C, 0);
#endif
        func_8000161C(model);
        D_8007A290.node->unk24 = 0.0f;
        D_8007A290.next = NULL;
        D_8007A290.flags &= 0x7F;
    } else {
        D_8007A36C = 0;
        D_8007A290.next = NULL;
        D_8007A290.flags = 0x80;
    }
    func_80002268(&D_8007A290);
    if (D_8007D798 != 0x1E) {
        model = D_8007A3B0;
        sprite = D_8007A9B8;
        if (D_8007AC04 != 0) {
            for (i = 0; i < 7; i++, model++, sprite++) {
                type = 3;
                if (i < 3) {
                    type = 5;
                }
                func_8000C548(model, sprite, type, 0.0f, 0.0f, 0.0f);
                func_8000C58C(model, sprite, 0, D_80050338[i], 0, 0, model + 1);
                func_8000CA18(sprite, D_8005034C[i] + 1, D_8005034C[i]);
                model->node->unk24 = 200.0f;
            }
            model[-1].next = NULL;
        } else {
            for (i = 0; i < 7; i++, model++, sprite++) {
                func_8000C548(model, sprite, 4, 0.0f, 0.0f, 0.0f);
                func_80001684(model, 0);
                func_8000161C(model);
                model->flags = 0x80;
                model->next = NULL;
            }
        }
        func_80002268(D_8007A3B0);
        model = &D_8007AB28;
#ifdef TARGET_PC
        sprite = &D_8007AC08;
#else
        sprite = D_8007AC08;
#endif
        func_800015B4(model, 0, 0.0f, 0.0f, 0.0f);
        if (D_8007AC04 != 0) {
            func_8001062C(model, sprite, D_8007AC04, 0);
            D_8007AB28.flags = 4;
            D_8007AB28.node->unk24 = 0.0f;
            func_8000161C(model);
        } else {
            D_8007AB28.next = NULL;
            D_8007AB28.flags |= 0x80;
        }
        func_80002268(&D_8007AB28);
        D_8007D79C = 0;
    }
    D_8007D780 = 0.0f;
    D_8007D784 = 0.0f;
    D_8007D788 = 0.0f;
    if (D_8007D798 == 0x1E) {
        D_8007D790 = 0xE;
    } else {
        func_8001CD34();
        func_8001D8EC();
        func_8001DB4C();
        if (D_80097FD8 != 3) {
            func_8001EB18();
        }
        D_8007D790 = 0x19;
    }
    D_8007D7A0 = 0;
}
