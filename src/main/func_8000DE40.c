#include "common.h"

typedef struct SD {
    u16 a;
    s16 b;
    u8 *c;
    u8 *d[3];
    u8 *e;
    u8 *f[3];
} SD;

void func_8000093C(void *);

void func_8000DE40(SD *s) {
    u32 i;
    if (s->a != 0) {
        s->a = 0;
        func_8000093C(s->c);
        s->c = 0;
        for (i = 0; i < 3; i++) {
            s->d[i] = 0;
        }
        func_8000093C(s->e);
        s->e = 0;
        for (i = 0; i < 3; i++) {
            s->f[i] = 0;
        }
    }
}

typedef struct P {
    u8 pad[0x18];
    f32 x;
    f32 y;
    f32 z;
} P;
f32 func_8000567C(f32);
extern f64 D_80055828;


#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001918 */
void func_80001918(s32, s32, u8 *);
#endif

