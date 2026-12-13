#include "common.h"

extern s32 D_80084620[];
extern u8 D_80084000[];
extern u8 D_8005288C[];
extern u8 D_800528BC[];
s16 func_8000214C(void *, void *);
void func_80022098(void *);
void func_80001684(void *, s16);

typedef struct T_80023598 { u8 p0[0xC]; s32 f0c; void *f10; s32 *f14; } T;

s32 func_80023234(s32 i);

void func_800231A4(void);

void func_800230E4(void);

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. a and b are addresses (vertices and a display list), s32 on the N64, and so are the fields that they go to. */
void func_80023598(void *node, void *a, void *b, s16 c) {
    T *t = node;
    s32 *q;
#else
void func_80023598(T *t, s32 a, s32 b, s16 c) {
    s32 *q;
#endif
    *((u8 *)t + 0x1A) = 0;
    t->f0c = a;
    func_80001684(t, c);
    q = t->f14;
    q[0] = 1;
    *(s16 *)((u8 *)q + 0x2C) = c;
    *(s16 *)((u8 *)q + 0x2E) = 0;
    q[0xC] = a;
    q[0xD] = b;
}
