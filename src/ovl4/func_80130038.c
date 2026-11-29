#include "common.h"

typedef struct { char pad0[0x80]; u16 f80; char pad82[8]; u16 f8A; char pad8C[0x74]; f32 f100; char pad104[0x1EA]; u8 f2EE; u8 f2EF; } T;
extern s32 func_801300F0(T *);
void func_80130038(T *a) {
    switch (a->f2EE) {
    case 2:
        a->f100 = 0.0f;
        break;
    case 1:
    case 3:
    case 7:
        a->f100 = 90.0f;
        break;
    }
    func_801300F0(a);
    if (a->f2EE == 0) {
        if (*(u16 *)((char *)a + 0x82) & 4) {
            a->f100 = 0.0f;
        } else {
            a->f100 = 90.0f;
        }
    }
}
