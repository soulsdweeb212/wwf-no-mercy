#include "common.h"

typedef struct Obj {
    s32 f0; u8 pad[0x8]; f32 fC; f32 f10; u8 pad2[0x18]; s16 f2C; s16 f2E; s32 f30;
} Obj;
typedef struct Ent {
    u8 pad0[0xC];
    u8 *f0C;
    u8 *f10;
    Obj *f14;
    u8 pad[0xDC - 0x18];
} Ent;
extern Ent D_80084000[];
extern Obj *D_80084370[][10];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
s32 func_800007D4(s32);
#endif
void func_8000161C(void *);
void func_80001684(void *, s32);
void func_80021980(void *, s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80021B10 */
void func_80021B10(void *, s32);
#endif
void func_80021D64(void *);
void func_80021F38(s32 arg0, s16 arg1) {
    Ent *e = &D_80084000[arg0];
    Obj *o;
    Obj **row;
    s32 i;
    e->f0C = (u8 *)func_800007D4(0x540);
#ifdef TARGET_PC /* on PC, 0x18 commands of 16 bytes */
    e->f10 = (u8 *)func_800007D4(0x18 * sizeof(Gfx));
#else
    e->f10 = (u8 *)func_800007D4(0xC0);
#endif
    func_80021D64(e->f10);
    row = D_80084370[arg0];
    for (i = 0; i < 6; i++) {
        e->f14 = 0;
        func_80001684(e, 0);
        func_8000161C(e);
        o = e->f14;
        o->f0 = 1;
        o->f2C = 0x18;
        o->f2E = 0;
#ifdef TARGET_PC
        /* PC: f30 is an address. The record is a work block, whose PC layout is still to be made. */
        o->f30 = e->f0C + i * 0xC0;
#else
        o->f30 = (s32)(e->f0C + i * 0xC0);
#endif
        o->fC = -0xBB + i * 0x4A;
        o->f10 = 200.0f;
        row[i] = o;
    }
    func_80021980(e, arg1);
    func_80021B10(e->f0C, arg0);
}
