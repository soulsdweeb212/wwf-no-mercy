#include "common.h"

typedef struct { s32 pad0[6]; s32 state; u8 pad1[0x86]; s16 a2; s16 a4; } Obj2C;
typedef struct { u8 pad[0x9C]; u16 flags; u8 pad2[8]; s16 a6; } Obj30;
typedef struct { u8 pad[0x2C]; Obj2C *p; Obj30 *q; } Obj;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80131BD0 */
extern void func_8012F848(Obj2C *, s32, s32);
extern void func_80131BD0(Obj2C *, void *);
#endif
extern void func_8012C974(Obj2C *, Obj30 *, s32, f32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 */
extern void func_8012C9B0(Obj2C *, Obj30 *, s32, f32, s32, s32);
#endif
extern void func_8012F660(Obj *, s32);

void func_800EF0AC(Obj *o) {
    switch (o->p->state) {
    case 0:
        func_8012F848(o->p, 0x321C, 2);
        o->p->state++;
        break;
    case 1:
        if (o->p->a2 == 1) {
            func_8012F848(o->p, 0x321E, 0);
            o->p->state++;
        }
        func_8012C974(o->p, o->q, 0, 1.0f, 2);
        break;
    case 2:
        func_80131BD0(o->p, (u8 *)o->q + 0x288);
        if (o->q->flags & 1) {
            func_8012F848(o->p, o->q->a6 + 1, 2);
            o->p->state++;
            if (o->q->flags & 2) {
                o->p->state++;
            }
        }
        func_8012C974(o->p, o->q, 0, 1.0f, 2);
        break;
    case 3:
        if (o->p->a4 >= 14) {
            func_8012C9B0(o->p, o->q, 0, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(o, 0x263);
        break;
    case 4:
        if (o->p->a4 >= 45) {
            func_8012C9B0(o->p, o->q, 0, 4.0f, 0, 0xFFFFE);
        }
        func_8012F660(o, 0);
        break;
    }
}
