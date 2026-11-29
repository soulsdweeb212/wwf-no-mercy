#include "common.h"

typedef struct O { char p[0x18]; s32 k; char q[0x84-0x1C]; s16 w; s16 x; } O;
typedef struct S { char p[0x2C]; O *o; } S;
void func_8012C928(void *, s32, s32, s32);
void func_8012F660(void *, s32);
void func_8012F848(void *, s32, s32);
void func_80141880(void *, s32);
s32 func_80142E24(void);
void func_8014391C(S *s) {
    func_8012C928(s->o, 0x40800000, 0, 0xFFFFE);
    switch (s->o->k) {
    case 0:
        func_8012F848(s->o, func_80142E24() + 0x30E3, 3);
        s->o->k++;
        break;
    case 1:
        if (*(s16 *)((char *)s->o + 0xA4) == 0xE) func_80141880(s->o, 3);
        func_8012F660(s, 0);
        break;
    }
}
