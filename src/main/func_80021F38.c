#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's, which are larger than on the N64. */
typedef WorkBlock Obj;
typedef SceneNode Ent;
#else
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
#endif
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
#ifdef TARGET_PC
    e->vtx = func_800007D4(0x540);
#else
    e->f0C = (u8 *)func_800007D4(0x540);
#endif
#ifdef TARGET_PC /* on PC, 0x18 commands of 16 bytes */
    e->dl = func_800007D4(0x18 * sizeof(Gfx));
    func_80021D64(e->dl);
#else
    e->f10 = (u8 *)func_800007D4(0xC0);
    func_80021D64(e->f10);
#endif
    row = D_80084370[arg0];
    for (i = 0; i < 6; i++) {
#ifdef TARGET_PC
        e->work = NULL;
        func_80001684(e, 0);
        func_8000161C(e);
        o = e->work;
        o->key = 1;
        o->vtxCount = 0x18;
        o->firstVtx = 0;
        o->vtx = (u8 *)e->vtx + i * 0xC0;
        o->unkC[0] = -0xBB + i * 0x4A;
        o->unkC[1] = 200.0f;
#else
        e->f14 = 0;
        func_80001684(e, 0);
        func_8000161C(e);
        o = e->f14;
        o->f0 = 1;
        o->f2C = 0x18;
        o->f2E = 0;
        o->f30 = (s32)(e->f0C + i * 0xC0);
        o->fC = -0xBB + i * 0x4A;
        o->f10 = 200.0f;
#endif
        row[i] = o;
    }
    func_80021980(e, arg1);
#ifdef TARGET_PC
    func_80021B10(e->vtx, arg0);
#else
    func_80021B10(e->f0C, arg0);
#endif
}
