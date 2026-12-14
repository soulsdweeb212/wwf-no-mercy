#include "common.h"

#ifdef TARGET_PC
/* PC: a display-list command is port.h's Gfx, two pointer-wide words. */
typedef Gfx G;
#else
typedef struct G {
    u32 w0, w1;
} G;
#endif

#ifdef TARGET_PC /* on PC, port.h's SceneNode, whose addresses take 8 bytes each */
typedef SceneNode Model;
#else
typedef struct Node {
    s32 flags;
    u8 pad4[0x1C];
    f32 unk20;
    f32 unk24;
} Node;

typedef struct Model {
    u8 pad0[0x14];
    Node *node;
    u8 pad18;
    u8 unk19;
    u8 pad1A[0x9C - 0x1A];
    f32 mtx[4][4];
} Model;
#endif

typedef struct S800A945C {
    u8 pad0[0xF];
    u8 unkF;
} S800A945C;

typedef struct S800A5FB8 {
    u8 pad0[0x70];
    s32 unk70[0x906];
    s32 unk2488;
} S800A5FB8;

extern S800A945C D_800A945C;
extern S800A5FB8 D_800A5FB8;
extern s16 D_800A8968;
extern s32 D_80097EC0;
extern u8 D_80144728[];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80151F00;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80151FDC */
extern G *D_80151FDC[3];
#endif
extern s8 D_80151FEC[6];
extern s16 D_80151FF2;
extern s16 D_80151FF4;
extern s16 D_80151FF8;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80152000 and func_800007D4 */
extern void *D_80152000[0x29];

void *func_800007D4(u32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Model *, s32, f32, f32, f32);
#endif
void func_8000161C(Model *);
void func_80001684(Model *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08, func_80003BD0, func_80003C94 and func_80035040 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void func_80003BD0(s32 *, u16);
void func_80003C94(s32 *, u16, void *);
void func_80035040(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
void func_80035750(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32);
void func_800E4B48(s32);
s16 func_800E4B54(void);

void func_800DAAE4(void) {
#ifdef TARGET_PC
    ResDesc desc;
#else
    s32 desc[4];
#endif
    f32 proj[4][4];
    f32 view[4][4];
#ifndef TARGET_PC /* on PC, func_80003C94 returns its descriptor, which nothing here reads */
    s32 buf[4];
#endif
    u32 i;
    s32 id;
    G *g;
    void *p;

    func_800015B4(&D_80151F00, 5, 0.0f, 0.0f, 0.0f);
    func_80001684(&D_80151F00, 0);
    func_8000161C(&D_80151F00);
    func_80035750(proj, 0.0f, 480.0f, 0.0f, 240.0f, -1.0f, 10.0f, 1.0f);
    func_80035040(view, 0.0f, 240.0f, -1.0f, 0.0f, 240.0f, 0.0f, 0.0f, -1.0f, 0.0f);
#ifdef TARGET_PC
    func_80001E08(view, proj, D_80151F00.unk9C);
#else
    func_80001E08(view, proj, D_80151F00.mtx);
#endif
    D_80151F00.unk19 = 1;
#ifdef TARGET_PC
    D_80151F00.work->key |= 0x80;
    D_80151F00.work->unk24 = -5000.0f;
    D_80151F00.work->unkC[5] = 100.0f;
#else
    D_80151F00.node->flags |= 0x80;
    D_80151F00.node->unk24 = -5000.0f;
    D_80151F00.node->unk20 = 100.0f;
#endif
    for (i = 0; i < 3; i++) {
#ifdef TARGET_PC /* on PC, room for the same 0x200 commands, which are 16 bytes each, not 8 */
        g = func_800007D4(0x200 * (u32)sizeof(G));
        D_80151FDC[i] = (void *)g;
#else
        g = func_800007D4(0x1000);
        D_80151FDC[i] = g;
#endif
        g->w0 = 0xDF000000;
        g->w1 = 0;
    }
    for (i = 0; i < 0x29; i++) {
        id = i + 0x4C5;
#ifdef TARGET_PC
        func_80003BD0(&desc, id);
        p = func_800007D4(desc.size);
        D_80152000[i] = p;
        func_80003C94(id, p);
#else
        func_80003BD0(desc, id);
        p = func_800007D4(desc[2]);
        D_80152000[i] = p;
        func_80003C94(buf, id, p);
#endif
    }
    for (i = 0; i < 6; i++) {
        D_80151FEC[i] = 0;
    }
    D_80151FF4 = D_80144728[D_800A5FB8.unk2488];
    if (D_80097EC0 & 0x6000) {
        D_80151FF4 = 4;
    } else {
        if (D_80097EC0 & 0x28000) {
            D_80151FF4 = 3;
        } else if (D_80097EC0 & 0x11000) {
            D_80151FF4 = 2;
        }
        if (D_80097EC0 & 0x80000) {
            D_80151FF4++;
        }
    }
    D_80151FF2 = 0;
    for (i = 0; i < D_80151FF4; i++) {
        if (D_800A5FB8.unk70[i] != 0) {
            D_80151FF2++;
        }
    }
    if (D_80097EC0 & 0x400000) {
        D_80151FEC[1] = -1;
    }
    if (D_80097EC0 & 0x800000) {
        D_80151FEC[2] = -1;
    }
    func_800E4B48(D_800A945C.unkF);
    D_80151FF8 = func_800E4B54();
    if ((D_80097EC0 & 0x91000) != 0x1000 || D_800A8968 >= 10) {
        D_80151FEC[4] = -1;
        D_80151FF8 = 1;
    }
    func_800E4B48(D_80151FF8);
    if ((D_80097EC0 & 0x91000) != 0x1000 || D_800A8968 >= 10) {
        D_80151FEC[5] = -1;
    }
}
