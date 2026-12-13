#include "common.h"

typedef struct W {
    u8 pad0[8];
    s32 id;
    u8 pad1[0x76];
    s16 unk82;
    u8 pad2[0xA];
    u16 unk8E;
    u8 pad3[0x12];
    s16 unkA2;
} W;
typedef struct P {
    u8 pad[0x2C];
    W *a;
    W *b;
} P;
extern u8 D_8014DB00[];
extern u8 D_80159990[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EB760 */
s32 func_800EB6D4(void *, s32);
s32 func_800EB760(void *);
#endif
s32 func_800EC880(void *, s32);
s32 func_800EC8EC(void *, void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
s32 func_800EC990(void *, void *, s32);
#endif
s32 func_800ECEEC(void *);
s32 func_800ED6E8(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074, func_801227A4 and func_8012FFF0 */
s32 func_80112074(void *, void *);
s32 func_801227A4(void *, void *, void *, s32);
s32 func_8012FFF0(void *);
#endif

s32 func_8012F660(P *p, u16 f) {
    W *w;
    u16 g = f;
    if (p->a->unkA2 < 2) {
    if (f & 0x40) {
        func_800EC880(p->a, D_8014DB00[f & 0x3F]);
        func_800EC8EC(p->a, p->a);
        func_80112074(p->b, p->a);
    }
    if (f & 0x2000) {
        if (f & 0x4000) {
            func_800EC8EC(p->b, p->a);
            func_80112074(p->b, p->a);
        } else {
            func_800EC8EC(p->a, p->b);
            func_80112074(p->a, p->b);
        }
    }
    if ((g & 0x400) && func_800ECEEC(p)) return 1;
    if (g & 0x80) {
        w = (g & 0x100) ? p->b : p->a;
        func_800EC990(w, D_80159990 + w->id * 0x358, g & 0x3F);
    }
    func_8012FFF0(p->a);
    func_800EB760(p->a);
    if (g & 0x200) {
        func_800ED6E8(p->a);
        if (g & 0x800) {
            w = (g & 0x1000) ? p->b : p->a;
            func_801227A4(w, p->b, p->a, 2);
        }
        return 1;
    }
    if (p->a->unk8E & 0x40) {
        func_800EB6D4(p->a, 0x30);
        p->a->unk8E |= 0x40;
    } else {
        func_800EB6D4(p->a, 0x30);
    }
    return 1;
    }
    return 0;
}
