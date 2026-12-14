#include "common.h"

typedef struct {
    s32 id;
    s32 unk4;
    f32 dist;
} Cand;

typedef struct Wrestler_800EC484 {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    u8 pad10[0x9E - 0x10];
    s16 unk9E;
    u8 padA0[0x120 - 0xA0];
    u8 unk120[0x358 - 0x120];
} Wrestler;

typedef struct {
    s16 unk0;
    u8 pad2[0x358 - 2];
} StrideA30;

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0x358 - 0xC];
} StrideAA4;

#ifdef TARGET_PC
/* PC: these names are inside the records at D_80159990. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A30 ((StrideA30 *)(D_80159990 + 0xA0))
#define D_80159AA4 ((StrideAA4 *)(D_80159990 + 0x114))
#else
extern StrideA30 D_80159A30[];
extern StrideAA4 D_80159AA4[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
void func_800E144C(s8, s8);

#ifdef TARGET_PC
s32 func_800EC484(void *arg0, s32 flag) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    Wrestler *w = arg0;
#else
s32 func_800EC484(Wrestler *w, s32 flag) {
#endif
    Cand c[4];
    Cand tmp;
    s32 i, j, n, id;

    if (flag & 1) {
        for (i = 0; i < 4; i++) {
            c[i].id = -1;
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            StrideAA4 *p = &D_80159AA4[i];
            if (D_80159A30[i].unk0 != -1 && i != w->unk9E) {
                c[n].id = i;
                c[n].dist = func_8012EA74(w->unk120, p->unkC);
                n++;
            }
        }
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if (c[i].dist > c[j].dist) {
                    tmp = c[i];
                    c[i] = c[j];
                    c[j] = tmp;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (c[i].id == w->unkC) {
                c[i].id = -1;
            }
            if (c[i].id == w->unk8) {
                c[i].id = -1;
            }
        }
        for (i = 0; i < 4; i++) {
            id = c[i].id;
            if (id != -1) {
                w->unk8 = id;
                func_800E144C(w->unk9E, id);
                return 1;
            }
        }
    }
    return 0;
}
