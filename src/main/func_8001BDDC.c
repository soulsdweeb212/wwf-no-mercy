#include "common.h"

#ifndef TARGET_PC /* on PC, the records are port.h's SceneNode and WorkBlock */
typedef struct Ent { s32 unk0; char pad4[0x1C]; f32 unk20; f32 unk24; } Ent;
typedef struct R1 { Ent *p; char pad[0xD8]; } R1;
typedef struct R2 { u8 b; char pad[0xDB]; } R2;
#endif
typedef struct Q { f32 f; char pad[0xB20]; } Q;
#ifdef TARGET_PC
/* PC: the size of the variable (asm/data/57270.bss.s: 4 bytes) and the type other files give it. The N64 code reads
 * D_8007D780[1], which is the address of D_8007D784, a variable of its own; the PC names it so (below). */
extern f32 D_8007D780;
#else
extern f32 D_8007D780[2];
#endif
extern f32 D_8007D784, D_8007D788;
extern s16 D_8007D794, D_8007D798;
extern s32 D_8007D79C, D_8007D7A0;
extern f64 D_80055D30, D_80055D38, D_80055D40, D_80055D50;
extern const f64 D_80055D48;
#ifndef TARGET_PC /* on PC, the code uses the records of port_decls.h, whose fields the others are */
extern R1 D_800785C4[];
extern R2 D_800785C8[];
extern u8 D_800785CC[], D_8007885C, D_8007A2A8[], D_8007A3B0[], D_8007AB28[], D_8007AB40[], D_8007AC08[];
#endif
extern u8 D_8005089C;
extern s8 D_8005089D;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007AC04 */
extern s32 D_8007AC04, D_80097EC0;
#else
extern s32 D_80097EC0;
#endif
extern u8 D_80097FD8;
extern u16 D_8009FDE0;
#ifdef TARGET_PC
/* PC: D_800A1204 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1204 ((Q *)(D_800A1130 + 0xD4))
#else
extern Q D_800A1204[];
#endif
extern s16 D_800A9352;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007A290 */
extern u8 D_8007A290[];
#endif
f32 func_8000567C(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(void *, f32, f32, f32);
#endif
void func_80002268(void *);
void func_8000E670(f32 *, f32 *, f32 *);
f32 sqrtf(f32);
s32 func_800EE69C(void);
#ifdef TARGET_PC
/* PC: the type of the definition (src/ovl4/func_800EE640.c), which takes no parameter. The PC program links overlay 4
 * in, so the call reaches it by name. */
u16 func_800EE640(void);
#else
u16 func_800EE640(void *);
#endif
void func_8001AF80(void *, s32, s32);
void func_8001D21C(void);
void func_8001DA04(void);
void func_8001DF38(void);
void func_8001ED20(void);

void func_8001BDDC(void) {
    f32 sp10, sp14, sp18;
    f64 lim, ref;
    s32 s4, a1, a3, v1, idx;
    u16 i;
    s32 gm;
    s8 s3;
    f32 t;
    f32 z;
#ifdef TARGET_PC
    SceneNode *p1;
#else
    u8 *p1;
    u8 *p0;
#endif

    lim = D_80055D30;
    s4 = 0xFF;
#ifdef TARGET_PC
    /* PC: D_8007D780[0] is D_8007D780 and D_8007D780[1] is D_8007D784 (see the declaration). */
    if (lim < (f64)func_8000567C(D_8007D780 - D_8007D784)) {
        D_8007D784 = D_8007D784 + D_8007D788;
    } else {
        D_8007D780 = -((f64)D_8007D780 * D_80055D38);
        if ((f64)func_8000567C(D_8007D780) < lim) {
            D_8007D780 = 0;
            D_8007D784 = 0;
            D_8007D788 = 0;
        } else {
            D_8007D788 = (f64)(D_8007D780 - D_8007D784) * D_80055D40;
        }
    }
#else
    if (lim < (f64)func_8000567C(D_8007D780[0] - D_8007D780[1])) {
        D_8007D780[1] = D_8007D780[1] + D_8007D788;
    } else {
        D_8007D780[0] = -((f64)D_8007D780[0] * D_80055D38);
        if ((f64)func_8000567C(D_8007D780[0]) < lim) {
            D_8007D780[0] = 0;
            D_8007D780[1] = 0;
            D_8007D788 = 0;
        } else {
            D_8007D788 = (f64)(D_8007D780[0] - D_8007D780[1]) * D_80055D40;
        }
    }
#endif
    if (D_8007D798 != 0x1E) {
#ifdef TARGET_PC
        if (!(D_800785B0[3].unk18 & 0x80)) {
#else
        if (!(D_8007885C & 0x80)) {
#endif
            /* The sort key of meshes 3 to 12: 0 when the mesh's +0x20 is below mesh 0's +0x20 minus D_80055D48, else 1.
             * The key picks the graphics task the mesh is drawn in (func_80002FA4). */
            for (i = 0; i < 10; i++) {
#ifdef TARGET_PC
                ref = (f64)D_800785B0[0].work->unkC[5] - D_80055D48;
                idx = i + 3;
                if ((f64)D_800785B0[idx].work->unkC[5] < ref) {
                    D_800785B0[idx].unk18 = 5;
                    D_800785B0[idx].work->unk24 = 500.0f;
                    D_800785B0[idx].work->key = 0;
                } else {
                    D_800785B0[idx].unk18 = 0;
                    D_800785B0[idx].work->unk24 = 25000.0f;
                    D_800785B0[idx].work->key = 1;
                }
#else
                ref = (f64)D_800785C4[0].p->unk20 - D_80055D48;
                idx = i + 3;
                if ((f64)D_800785C4[idx].p->unk20 < ref) {
                    D_800785C8[idx].b = 5;
                    D_800785C4[idx].p->unk24 = 500.0f;
                    D_800785C4[idx].p->unk0 = 0;
                } else {
                    D_800785C8[idx].b = 0;
                    D_800785C4[idx].p->unk24 = 25000.0f;
                    D_800785C4[idx].p->unk0 = 1;
                }
#endif
            }
            if ((D_80097EC0 & 0x100000) && D_80097FD8 == 3) {
#ifdef TARGET_PC
                D_8007A290.unk18 |= 0x80;
#else
                D_8007A2A8[0] |= 0x80;
#endif
            }
        }
    }
    z = 0.0f;
#ifdef TARGET_PC
    func_80010FC4(D_800785B0[0].local, z, D_8007D784, z);
    func_80002268(D_800785B0);
#else
    func_80010FC4(D_800785CC, z, D_8007D784, z);
    func_80002268(D_800785CC - 0x1C);
#endif
    if (D_8007AC04 != 0) {
        func_8000E670(&sp10, &sp14, &sp18);
        t = sqrtf(sp10 * sp10 + sp18 * sp18);
        gm = D_80097FD8;
        sp14 = t;
        if (gm == 1) {
            v1 = func_800EE69C();
            if (v1 == 2) D_8007D79C = gm;
            if ((D_8007D79C != 0) | (v1 != 0)) {
                sp10 = z;
                for (i = 0; i < 4; i++) {
                    sp18 = D_800A1204[i].f;
                    if (sp10 < sp18) sp10 = sp18;
                }
                sp10 = sp10 - 100.0f;
                sp14 = sp10 * 0.0033333334f;
                if ((f64)sp14 < 0.0) sp14 = 0.0f;
                else if (D_80055D50 < (f64)sp14) sp14 = 1.0f;
                if (D_8007D79C == 0) {
                    a1 = (u32)(sp14 * 255.0f);
                    s4 = a1;
                }
            } else {
                sp14 = z;
            }
        } else if (t < 600.0f) {
            sp14 = z;
        }
        s3 = 0;
        D_800A9352 = 0;
        if (D_8007D794 != 0) {
            s32 k;
            s3 = (D_8007D794 & 2) * 2 - 2;
            p1 = D_8007A3B0;
            do {
                i = 0;
            } while (0);
            z = 0.0f;
            k = s3;
#ifdef TARGET_PC
            for (; i < 7; i++, p1++) {
                func_80010FC4(p1->local, z, (f32)k, z);
            }
#else
            p0 = p1 + 0x1C;
            for (; i < 7; ) {
                func_80010FC4(p0, z, (f32)k, z);
                i++;
                p1 += 0xDC;
                p0 = p1 + 0x1C;
            }
#endif
            D_8007D794 = D_8007D794 - 1;
#ifdef TARGET_PC
            /* PC: func_800EE640 takes no parameter; the N64 call's argument has no effect. */
            D_8009FDE0 = func_800EE640();
#else
            D_8009FDE0 = func_800EE640(p0);
#endif
            if ((D_8009FDE0 & 1)) D_8009FDE0 = 1;
            else if (D_8009FDE0 & 2) D_8009FDE0 = 2;
            if (D_8009FDE0 != 0) D_800A9352 = s3;
        }
        if (sp14 == 0.0f) {
            D_8005089C = 0;
#ifdef TARGET_PC
            D_8007AB28.unk18 |= 0x80;
#else
            D_8007AB40[0] |= 0x80;
#endif
        } else {
            a3 = D_8005089C;
            a1 = a3 & 0xFF;
            if ((s4 & 0xFF) != a1 || s3 != D_8005089D) {
#ifdef TARGET_PC
                D_8007AB28.unk18 &= 0x7F;
#else
                D_8007AB40[0] &= 0x7F;
#endif
                if (D_80097FD8 != 3 && a1 + 8 < (s4 & 0xFF)) s4 = a3 + 8;
#ifdef TARGET_PC
                func_8001AF80(&D_8007AC08, s4 & 0xFF, D_8005089D);
#else
                func_8001AF80(D_8007AC08, s4 & 0xFF, D_8005089D);
#endif
                D_8005089C = s4;
                D_8005089D = s3;
            }
        }
    }
    if (D_8007D798 != 0x1E) {
        if (D_80097EC0 & 0x10000) {
            func_80002268(D_8007A3B0);
#ifdef TARGET_PC
            func_80002268(&D_8007AB28);
#else
            func_80002268(D_8007AB28);
#endif
        }
#ifdef TARGET_PC
        if (D_80097EC0 & 0x100000) func_80002268(&D_8007A290);
#else
        if (D_80097EC0 & 0x100000) func_80002268(D_8007A290);
#endif
        func_8001D21C();
        func_8001DA04();
        func_8001DF38();
        if (D_80097FD8 != 3) func_8001ED20();
    }
    D_8007D7A0++;
}
