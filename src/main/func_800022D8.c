#include "common.h"

extern void *D_80060BA0[];
extern short D_800619B2;
extern char D_80062BA8[];
float sqrtf(float);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 and func_80038B20 */
void func_80001E08(void *, void *, void *);
void func_80038B20(void *, int, int, int, void *, void *, void *);
#endif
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
