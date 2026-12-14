#include "common.h"

typedef struct {
    u8 p0[0x10]; s32 unk10;
    u8 p14[0x82 - 0x14]; u16 unk82;
    u8 p84[0x9E - 0x84]; s16 unk9E;
    u8 pA0[0x10C - 0xA0]; s32 unk10C;
    u8 p110[0x298 - 0x110]; s32 unk298;
} Obj;
typedef struct {
    u8 p0[0x80]; u16 unk80; u16 unk82;
    u8 p84[0x9E - 0x84]; s16 unk9E;
    u8 pA0[0x358 - 0xA0];
} Slot;
typedef struct {
    u8 p0[0x20]; u16 unk20;
    u8 p22[0x2C - 0x22]; SLOT_OF(Obj) unk2C;
} Arg;
#ifdef TARGET_PC
/* PC: D_8014D234 names an address before the object at D_8014D238, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8014D238[];
#define D_8014D234 ((u8 *)((uptr)D_8014D238 - 0x4))
#else
extern u8 D_8014D234[];
#endif
extern Slot D_80159990[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132F28 */
extern s32 func_80132F28(u16);
#endif
extern s32 func_8012BF50(Obj *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
extern s32 func_8012EA9C(void *, void *);
#endif
extern s32 func_8012E294(s32, s32);
extern s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4(Obj *, s32);
#endif
extern void func_80141880(Obj *, s32);

s32 func_8013E108(Arg *arg0) {
    s32 i;
    s32 t;
    Slot *p;
    Slot *base;

    if ((arg0->unk20 & 4) && !(SLOT_PTR(Obj, arg0->unk2C)->unk82 & 0x400)) {
        t = func_80132F28(arg0->unk20);
        if (t == 0) {
            SLOT_PTR(Obj, arg0->unk2C)->unk298 = SLOT_PTR(Obj, arg0->unk2C)->unk10C;
        } else {
            SLOT_PTR(Obj, arg0->unk2C)->unk298 = *(s32 *)(D_8014D234 + t * 4);
        }
        base = D_80159990;
        for (i = 0; i < 4; i++) {
            if (i == SLOT_PTR(Obj, arg0->unk2C)->unk9E) continue;
            if (i == SLOT_PTR(Obj, arg0->unk2C)->unk10) continue;
            p = &base[i];
            if (!(SLOT_PTR(Obj, arg0->unk2C)->unk82 & p->unk82 & 0x3C5)) continue;
            if (!(p->unk80 & 8)) continue;
            if (func_8012BF50(SLOT_PTR(Obj, arg0->unk2C), (u8 *)SLOT_PTR(Obj, arg0->unk2C) + 0x288, -1) != p->unk9E) continue;
#ifdef TARGET_PC
            /* PC: the N64's statement; with the handle macros it needs more than one line. */
            if (func_8012E0DC(func_8012E294(func_8012EA9C((u8 *)SLOT_PTR(Obj, arg0->unk2C) + 0x120, (u8 *)p + 0x120),
                                            SLOT_PTR(Obj, arg0->unk2C)->unk298)) < 0x38E) {
#else
            if (func_8012E0DC(func_8012E294(func_8012EA9C((u8 *)arg0->unk2C + 0x120, (u8 *)p + 0x120), arg0->unk2C->unk298)) < 0x38E) {
#endif
                SLOT_PTR(Obj, arg0->unk2C)->unk10 = p->unk9E;
                func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 0x9E);
                func_80141880(SLOT_PTR(Obj, arg0->unk2C), 0);
                return 1;
            }
        }
        func_800EB6D4(SLOT_PTR(void, arg0->unk2C), 3);
        return 1;
    }
    return 0;
}
