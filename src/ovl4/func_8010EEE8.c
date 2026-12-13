#include "common.h"

typedef struct { s32 x, y, z; } V3i;
extern V3i D_80146100[];
extern V3i D_80146130[];
extern s32 D_8014D1F8[];
extern s32 D_8014D208[];

typedef struct Obj8010EEE8 {
    u8 pad0[0x8A];
    u16 flags;
    u8 pad8C[0xFC - 0x8C];
    V3i v;
    u8 pad108[4];
    s32 val;
} Obj8010EEE8;

#ifdef TARGET_PC
/* PC: the N64 function returns nothing, but both of its paths leave v, the word they load last, in v0, and a caller
 * reads it there. The PC returns it. port_decls.h declares the record void *, as each caller has a type of its own
 * for it. */
s32 func_8010EEE8(void *obj, s32 arg1, s32 arg2) {
    Obj8010EEE8 *arg0 = obj;
#else
void func_8010EEE8(Obj8010EEE8 *arg0, s32 arg1, s32 arg2) {
#endif
    s32 v;
    if (arg0->flags & 1) {
        arg0->v = D_80146130[arg1];
        v = D_8014D1F8[arg1];
    } else {
        arg0->v = D_80146100[arg1];
        v = D_8014D208[arg1];
    }
    if (arg2) arg0->val = v;
#ifdef TARGET_PC
    return v;
#endif
}
