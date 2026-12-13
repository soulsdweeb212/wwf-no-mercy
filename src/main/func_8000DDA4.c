#include "common.h"

s32 func_80008350(s32 n, u8 *buf, s32 *pos);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800266D0 and func_800266E4 */
void func_800266D0(void *, s32, s32);
void func_800266E4(void *, s32, s32);
#endif
s32 func_80026798(void *, s32);
void bzero(s32, s32);

void func_800083BC(s32 a, u8 *buf, s32 n);

void func_80008468(s8 *buf, s32 unused, s32 n);

typedef struct SD {
    s16 a;
    s16 b;
    u8 *c;
    u8 *d[3];
    u8 *e;
    u8 *f[3];
} SD;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010980 and func_800109E8 */
u8 *func_80010980(s32, s32);
u8 *func_800109E8(s32, s32);
#endif

void func_8000DDA4(SD *s) {
    u32 i;
    s->a = 1;
    s->b = 0;
    s->c = func_80010980(0, 0xC0);
    for (i = 0; i < 3; i++) {
        s->d[i] = s->c + (i << 10);
    }
#ifdef TARGET_PC
    s->e = (u8 *)func_800109E8(0, 0xC);
#else
    s->e = func_800109E8(0, 0xC);
#endif
    for (i = 0; i < 3; i++) {
#ifdef TARGET_PC
        /* PC: a list is four commands, 16 bytes each here. */
        s->f[i] = s->e + i * 4 * sizeof(Gfx);
#else
        s->f[i] = s->e + (i << 5);
#endif
    }
}
