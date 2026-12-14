#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060BA0 */
extern void *D_80060BA0[];
#endif
extern short D_800619B2;
extern char D_80062BA8[];
float sqrtf(float);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 and func_80038B20 */
void func_80001E08(void *, void *, void *);
void func_80038B20(void *, int, int, int, void *, void *, void *);
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's WorkBlock and SceneNode. The N64 tests bit 31 and bits 16 to 23 of the word at the
 * node's +0x18, which are bit 7 of its byte +0x18 and the whole byte +0x19 there. It passes the bits of unkC[0] to
 * unkC[2] in a1 to a3 to func_80038B20, which reads them as floats. */
void func_800022D8(void) {
    u32 i;

    for (i = 0; i < D_800619B2; i++) {
        WorkBlock *t = D_80060BA0[i];
        SceneNode *o = t->node;

        if (!(o->unk18 & 0x80) && o->unk19 == 0) {
            func_80001E08(o->world, D_80062BA8, o->unk9C);
            func_80038B20(o->unk9C, t->unkC[0], t->unkC[1], t->unkC[2], &t->unkC[3], &t->unkC[4], &t->unkC[5]);
            t->unk28 = (t->unk24 + t->unkC[5]) * 1024.0;
            t->unk28 = t->unk28 + sqrtf(t->unkC[3] * t->unkC[3] + t->unkC[4] * t->unkC[4]);
        } else {
            t->unk28 = t->unk24 * 1024.0;
        }
    }
}
#else
typedef struct { int pad0; struct { char p[0x18]; int flags; } *obj; int pad8; int a; int b; int c; float x, y, z, w, v; } T;
void func_800022D8(void) {
    u32 i;
    for (i = 0; i < D_800619B2; i++) {
        T *t = D_80060BA0[i];
        char *o = (char *)t->obj;
        if (!(t->obj->flags & 0x80FF0000)) {
            func_80001E08(o + 0x5C, D_80062BA8, o + 0x9C);
            func_80038B20(o + 0x9C, t->a, t->b, t->c, &t->x, &t->y, &t->z);
            t->v = (t->w + t->z) * 1024.0;
            t->v = t->v + sqrtf(t->x * t->x + t->y * t->y);
        } else {
            t->v = t->w * 1024.0;
        }
    }
}
#endif
