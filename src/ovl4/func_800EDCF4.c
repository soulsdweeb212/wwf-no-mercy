#include "common.h"

typedef struct { s16 id; s16 flags; } Tbl;
#ifdef TARGET_PC
/* PC: SLOT_OF and SLOT_PTR need a name for the type that the field points to. */
typedef struct { char pad[0x24]; s16 unk24; } P348;
#endif
typedef struct {
    char pad0[0x1C];
    s32 unk1C;
    char pad20[0x64];
    u16 unk84;
    char pad86[6];
    u16 unk8C;
    char pad8E[0x10];
    s16 unk9E;
    char padA0[0x30];
    u16 unkD0;
    char padD2[0x2A];
    f32 pos[3];
    char pad108[0x240];
#ifdef TARGET_PC
    SLOT_OF(P348) unk348;
#else
    struct { char pad[0x24]; s16 unk24; } *unk348;
#endif
} En;
extern s32 D_80097EC0, D_800A9950;
extern Tbl D_80145140[];
extern s32 D_80159608[4];
extern s32 D_80159628, D_80159670;
extern Ent358 D_80159990[];
extern s32 D_8016B340, D_8016B348;
extern u8 D_8016B598;
void func_800DA2F0(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(En *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(f32 *, f32 *);
#endif

s32 func_800EDCF4(En *p, En *q) {
    f32 d[4];
    s32 f;
    s32 t;
    s32 i, j;
    s32 n, s;
    s32 v, w;
    f32 a, b;

    if (D_80097EC0 & 0x100000) {
        return 0;
    }
    if (D_800A9950 & 0x200000) {
        return 0;
    }
    p->unk8C |= 0x8000;
    D_8016B348 = D_80159628;
    for (t = 0; D_80145140[t].id != -1; t++) {
        if (D_80145140[t].id != SLOT_PTR(P348, p->unk348)->unk24) {
            continue;
        }
        f = D_80145140[t].flags;
        if (f & 0x8000) {
            D_80159670 = D_80159628 + 10;
        } else if (f & 0x4000) {
            D_80159670 = D_80159628 - 10;
        } else if (f & 0x2000) {
            D_80159670 = D_8016B340 + 10;
        } else {
            D_80159670 = f & 0xFF;
        }
        func_800DA2F0(D_80159670);
        func_800EB5E0(p, 0xBE);
        if (f & 0x1000) {
            D_8016B598 |= 4;
            if (p->unk1C == 3) {
                p->unkD0 = 6;
            } else {
                p->unkD0 = 4;
            }
        } else {
            p->unkD0 = 10000;
        }
        if (q != NULL) {
            func_800EB5E0(q, 0xBE);
            q->unkD0 = p->unkD0;
        }
        for (i = 3; i >= 0; i--) {
            D_80159608[i] = -1;
        }
        s = 2;
        if (p->unk1C == 3) {
            D_80159608[0] = (s16)(p->unk9E | 0x100);
            s = 1;
            p->unk84 |= 1;
        } else {
            D_80159608[0] = (s16)(p->unk9E | 0x200);
            D_80159608[1] = (s16)(q->unk9E | 0x400);
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && i != (D_80159608[0] & 0xFF) && i != (D_80159608[1] & 0xFF)) {
                D_80159608[s + n] = i;
                d[s + n] = func_8012EA74(p->pos, (f32 *)((char *)&D_80159990[i] + 0xFC));
                n++;
            }
        }
        for (i = s; i < s + n - 1; i++) {
            for (j = i + 1; j < s + n; j++) {
                a = d[i];
                b = d[j];
                if (b < a) {
                    d[j] = a;
                    d[i] = b;
                    v = D_80159608[i];
                    w = D_80159608[j];
                    D_80159608[j] = v;
                    D_80159608[i] = w;
                }
            }
        }
        return 1;
    }
    return 0;
}
