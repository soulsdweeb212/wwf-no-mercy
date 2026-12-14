#include "common.h"

typedef struct Obj {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0x84 - 0x1C];
    u16 flags84;
    u8 pad86[0x94 - 0x86];
    u16 unk94;
    u8 pad96[0xA2 - 0x96];
    s16 unkA2;
    u8 padA4[0xD0 - 0xA4];
    s16 timer;
    u8 padD2[0xE0 - 0xD2];
    s16 unkE0;
    u8 padE2[0xEE - 0xE2];
    u8 unkEE;
    u8 padEF[0xF7 - 0xEF];
    u8 unkF7;
} Obj;
typedef struct Task {
    u8 pad0[0x20];
    union {
        s32 w;
        u16 h[2];
    } input;
    u8 pad24[0x2C - 0x24];
    SLOT_OF(Obj) obj;
    SLOT_OF(Obj) other;
} Task;
typedef struct Other {
    u8 pad[0x14];
    s32 unk14;
} Other;
extern u8 D_8016B599;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Obj *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Obj *, s32);
#endif
s32 func_800F01B4(Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(Obj *, s32);
#endif
s32 func_8012DFF4(void);
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Obj *, s32, s32);
#endif

void func_800EF258(Task *arg0) {
    s32 base;
    s32 t;
    s32 r;
    Obj *o;

    base = (SLOT_PTR(Obj, arg0->obj)->flags84 & 1) << 2;
    switch (SLOT_PTR(Obj, arg0->obj)->state) {
    case 0:
        func_8012F848(SLOT_PTR(Obj, arg0->obj), base + 0x3245, 0xE);
        SLOT_PTR(Obj, arg0->obj)->state++;
        break;
    case 1:
        if (SLOT_PTR(Obj, arg0->obj)->unkA2 == 1) {
            func_8012F848(SLOT_PTR(Obj, arg0->obj), base + 0x3246, 9);
            t = (SLOT_PTR(Obj, arg0->obj)->unkEE & 4) ? 20 : 30;
            r = func_8012DFF4();
            o = SLOT_PTR(Obj, arg0->obj);
            t -= 5;
            o->timer = t + r % 10;
            SLOT_PTR(Obj, arg0->obj)->unkE0 = 0;
            SLOT_PTR(Obj, arg0->obj)->state++;
        }
        break;
    case 2:
        SLOT_PTR(Obj, arg0->obj)->unkF7 |= 8;
        if (D_8016B599 & 0x40) {
            func_800EB6D4(SLOT_PTR(Obj, arg0->obj), 0xC7);
        } else if (SLOT_PTR(Obj, arg0->obj)->timer < 0) {
            if (!(SLOT_PTR(Obj, arg0->obj)->unk94 & 0x1001) && ((Other *)SLOT_PTR(Obj, arg0->other))->unk14 != 0xC5) {
                if (SLOT_PTR(Obj, arg0->obj)->flags84 & 1) {
                    func_800EB5E0(SLOT_PTR(Obj, arg0->obj), 0xC5);
                } else {
                    func_800EB5E0(SLOT_PTR(Obj, arg0->obj), 0xC4);
                    SLOT_PTR(Obj, arg0->obj)->flags84 |= 1;
                }
            }
            break;
        } else if (arg0->input.h[1] & 0xC030) {
            SLOT_PTR(Obj, arg0->obj)->timer--;
        }
#ifdef TARGET_PC
        /* PC: the N64 reads both 16-bit numbers as one. 0x4000000 is bit 0x400 of its high half, h[0], and 8 lies in
         * its low half, h[1]. */
        if ((arg0->input.h[0] & 0x400) && (arg0->input.h[1] & 8)) {
#else
        if ((arg0->input.w & 0x4000008) == 0x4000008) {
#endif
            func_8012F848(SLOT_PTR(Obj, arg0->obj), base + 0x3247, 0xE);
            SLOT_PTR(Obj, arg0->obj)->state++;
            break;
        }
        if (arg0->input.h[0] & 0x400) {
            if (++SLOT_PTR(Obj, arg0->obj)->unkE0 > 20) {
                func_8012F848(SLOT_PTR(Obj, arg0->obj), base + 0x3247, 0xE);
                SLOT_PTR(Obj, arg0->obj)->state++;
                break;
            }
        } else {
            SLOT_PTR(Obj, arg0->obj)->unkE0 = 0;
        }
        if (SLOT_PTR(Obj, arg0->obj)->unkA2 == 1) {
            func_8011D05C(SLOT_PTR(Obj, arg0->obj), -5);
        }
        if (SLOT_PTR(Obj, arg0->obj)->unkEE & 1) {
            func_8012F848(SLOT_PTR(Obj, arg0->obj), func_800F01B4(SLOT_PTR(Obj, arg0->obj)), 0xE);
            func_800EB6D4(SLOT_PTR(Obj, arg0->obj), 0xC6);
        }
        break;
    case 3:
        func_8012F660(arg0, 0);
        break;
    }
}
