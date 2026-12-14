#include "common.h"

#ifdef TARGET_PC
/* PC: the record is port.h's SceneNode, whose fields have other names than here. */
typedef SceneNode Ent;
#define flags unk18
#else
typedef struct Ent {
    u8 pad0[0x14];
    struct { u8 pad[0x24]; f32 f24; } *p;
    u8 flags;
    u8 pad1[0xDC - 0x19];
} Ent;
#endif
#ifdef TARGET_PC /* on PC, floats: func_80010FC4 takes f32, and the N64 passes these words' bits */
typedef struct V3 { f32 a, b, c; } V3;
#else
typedef struct V3 { s32 a, b, c; } V3;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80082D40 */
extern Ent D_80082D40[6];
#endif
extern s32 D_80052684[];
extern V3 D_800525D0[];
extern s32 D_80083FD8;
extern s16 D_80083FDC;
extern s16 D_80083FDE;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010FC4 */
void func_80010FC4(void *, s32, s32, s32);
#endif
void func_80010FD4(void *, f32);

void func_8001F088(void) {
    u32 i;
    Ent *e = D_80082D40;
    for (i = 0; i < 6; i++, e++) {
#ifdef TARGET_PC
        func_80010FD4(e->local, (f32)D_80052684[D_80083FDE]);
        func_80010FC4(e->local, D_800525D0[D_80083FDE].a, D_800525D0[D_80083FDE].b, D_800525D0[D_80083FDE].c);
#else
        func_80010FD4((u8 *)e + 0x1C, (f32)D_80052684[D_80083FDE]);
        func_80010FC4((u8 *)e + 0x1C, D_800525D0[D_80083FDE].a, D_800525D0[D_80083FDE].b, D_800525D0[D_80083FDE].c);
#endif
        e->flags &= 0x7F;
        if (i == 0 || i == 3) {
#ifdef TARGET_PC
            e->work->unk24 = 60.0f;
#else
            e->p->f24 = 60.0f;
#endif
        } else {
#ifdef TARGET_PC
            e->work->unk24 = 80.0f;
#else
            e->p->f24 = 80.0f;
#endif
        }
    }
    D_80083FDC = 0;
    D_80083FD8 = 0;
}
