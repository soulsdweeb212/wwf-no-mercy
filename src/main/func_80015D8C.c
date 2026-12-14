#include "common.h"

#ifdef TARGET_PC
typedef SceneNode Node; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct Obj { char pad0[0x10]; f32 unk10; char pad14[0x10]; f32 unk24; } Obj;
typedef struct Node {
    s32 unk0;
    struct Node *unk4;
    struct Node *unk8;
    char padC[8];
    Obj *unk14;
    u8 unk18;
    char pad19[0xDC - 0x19];
} Node;
#endif
typedef struct Rec {
    char pad0[2];
    u8 unk2;
    u8 unk3;
    char pad4[0x10];
    s32 unk14;
    char pad18[0x1C];
} Rec;
typedef struct Ent8 { s16 id; char pad2[6]; } Ent8;
typedef struct Arg {
    Ent8 e[74];
    u8 unk250[4];
    u8 unk254;
    char pad255[5];
    s16 unk25A[3];
} Arg;
typedef struct V16 { char pad[16]; } V16;
typedef struct B16 { u8 b; char pad[15]; } B16;
typedef struct W16 { s32 w; char pad[12]; } W16;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern Node D_80091CC0[][28];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A4050 and D_80070D20 */
extern Rec D_800A4050[][28];
extern V16 D_80070D20[];
#endif
extern s8 D_800484E0[];
#ifndef TARGET_PC /* on PC, these are fields of port_decls.h's D_80076BC0 */
extern B16 D_80076BC2[][4], D_80076BC3[][4];
extern W16 D_80076BC4[][4];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C58C and func_8000D284 */
void func_8000C58C(Node *, Rec *, V16 *, s16, Node *, s32, Node *);
void func_8000D284(Node *, Rec *, Node *, Node *);
#endif
void func_80015D54(Node *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80018510 */
s32 func_80018510(s16, s32);
#endif

void func_80015D8C(Arg *arg0, s16 arg1) {
    Node *base;
#ifdef TARGET_PC
    /* PC: the records are port.h's ModelPart, which is larger than on the N64. */
    ModelPart *rb;
#else
    Rec *rb;
#endif
    Arg *p;
    u32 i;

    base = D_80091CC0[arg1];
    rb = D_800A4050[arg1];
#ifdef TARGET_PC
    base[0].child = &base[1];
#else
    base[0].unk4 = &base[1];
#endif
    p = arg0;
    for (i = 1; i < 20; i++) {
        if (p->e[i].id != 0) {
            func_8000C58C(&base[i], &rb[i], &D_80070D20[arg1], p->e[i].id, base, 0, &base[i + 1]);
        }
    }
#ifdef TARGET_PC
    base[19].next = NULL;
#else
    base[19].unk8 = NULL;
#endif
    for (i = 22; i < 25; i++) {
        Node *n = &base[i];
#ifdef TARGET_PC
        Node *q = &base[i - 21];
#else
        Node *q = (Node *)((i - 21) * sizeof(Node) + (u32)base);
#endif
        n->unk18 = q->unk18;
        func_8000C58C(n, &rb[i], &D_80070D20[arg1], p->e[i].id, q, 0, NULL);
#ifdef TARGET_PC
        q->child = n;
#else
        q->unk4 = n;
#endif
    }
    if (p->e[20].id != 0) {
        base[20].unk18 = base[5].unk18;
        func_8000C58C(&base[20], &rb[20], &D_80070D20[arg1], p->e[20].id, &base[5], 0, NULL);
#ifdef TARGET_PC
        base[5].child = &base[20];
#else
        base[5].unk4 = &base[20];
#endif
    } else {
        func_80015D54(&base[20]);
#ifdef TARGET_PC
        base[5].child = NULL;
#else
        base[5].unk4 = NULL;
#endif
    }
    if (p->e[21].id != 0) {
        base[21].unk18 = base[20].unk18;
        func_8000C58C(&base[21], &rb[21], &D_80070D20[arg1], p->e[21].id, &base[20], 0, NULL);
#ifdef TARGET_PC
        base[20].child = &base[21];
#else
        base[20].unk4 = &base[21];
#endif
    } else {
        func_80015D54(&base[21]);
#ifdef TARGET_PC
        base[20].child = NULL;
#else
        base[20].unk4 = NULL;
#endif
    }
    for (i = 0; i < 3; i++) {
        func_80015D54(&base[25 + i]);
    }
    for (i = 0; i < 3; i++) {
        s16 id = arg0->unk25A[i];
        if (id != 0) {
            s32 a = func_80018510(id, 3);
            s32 b = func_80018510(id, 0);
            if ((arg0->unk254 & 0x80) && (s16)a == 0) {
            } else {
                Node *n = &base[(s16)a + 25];
#ifdef TARGET_PC
                ModelPart *r = &rb[(s16)a + 25];
#else
                Rec *r = &rb[(s16)a + 25];
#endif
                Node *par = &base[(s16)b];
                func_8000C58C(n, r, &D_80070D20[arg1], (p->e + 25)[(s16)a].id, par, 0, NULL);
#ifdef TARGET_PC
                base[(s16)a + 25].next = par->child;
                par->child = n;
#else
                base[(s16)a + 25].unk8 = par->unk4;
                par->unk4 = n;
#endif
                if ((s16)func_80018510(id, 1) != 0 || (s16)func_80018510(id, 2) != 0) {
                    func_8000D284(n, r, &base[(s16)func_80018510(id, 1)], &base[(s16)func_80018510(id, 2)]);
                }
#ifdef TARGET_PC
                base[(s16)a + 25].work->unk24 = -20.0f;
#else
                base[(s16)a + 25].unk14->unk24 = -20.0f;
#endif
            }
        }
    }
    func_8000D284(&base[2], &rb[2], &base[1], &base[3]);
    func_8000D284(&base[23], &rb[23], &base[1], &base[3]);
    func_8000D284(&base[6], &rb[6], &base[8], &base[7]);
    func_8000D284(&base[13], &rb[13], &base[15], &base[14]);
    func_8000D284(&base[11], &rb[11], &base[9], &base[12]);
    func_8000D284(&base[16], &rb[16], &base[17], &base[19]);
    func_8000D284(&base[1], &rb[1], NULL, &base[14]);
    func_8000D284(&base[22], &rb[22], &base[7], &base[14]);
    func_8000D284(&base[5], &rb[5], NULL, &base[3]);
    func_8000D284(&base[3], &rb[3], NULL, &base[5]);
#ifdef TARGET_PC
    base[12].work->unkC[1] -= 5.0f;
    base[19].work->unkC[1] -= 5.0f;
    base[20].work->unk24 = -5.0f;
    base[5].work->unk24 = 0.0f;
    base[21].work->unk24 = -15.0f;
    base[7].work->unk24 = -5.0f;
    base[14].work->unk24 = -5.0f;
    base[6].work->unk24 = -7.0f;
    base[13].work->unk24 = -7.0f;
    base[8].work->unk24 = 7.0f;
    base[15].work->unk24 = 7.0f;
    base[26].work->unk24 = -5.0f;
    base[27].work->unk24 = -7.0f;
#else
    base[12].unk14->unk10 -= 5.0f;
    base[19].unk14->unk10 -= 5.0f;
    base[20].unk14->unk24 = -5.0f;
    base[5].unk14->unk24 = 0.0f;
    base[21].unk14->unk24 = -15.0f;
    base[7].unk14->unk24 = -5.0f;
    base[14].unk14->unk24 = -5.0f;
    base[6].unk14->unk24 = -7.0f;
    base[13].unk14->unk24 = -7.0f;
    base[8].unk14->unk24 = 7.0f;
    base[15].unk14->unk24 = 7.0f;
    base[26].unk14->unk24 = -5.0f;
    base[27].unk14->unk24 = -7.0f;
#endif
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        /* PC: on the N64, D_80076BC2 to D_80076BC4 are names for three fields of D_80076BC0's records. */
        D_80076BC0[arg1][i].vtxCount = D_800A4050[arg1][D_800484E0[i]].vtxCount;
        D_80076BC0[arg1][i].firstVtx = D_800A4050[arg1][D_800484E0[i]].firstVtx;
        D_80076BC0[arg1][i].vtx = D_800A4050[arg1][D_800484E0[i]].vtx;
#else
        D_80076BC2[arg1][i].b = D_800A4050[arg1][D_800484E0[i]].unk2;
        D_80076BC3[arg1][i].b = D_800A4050[arg1][D_800484E0[i]].unk3;
        D_80076BC4[arg1][i].w = D_800A4050[arg1][D_800484E0[i]].unk14;
#endif
    }
}
