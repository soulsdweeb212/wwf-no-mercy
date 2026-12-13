#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x10];
    s32 unk10;
    char pad14[0x14];
    s32 unk28;
    char pad2C[0x54];
    u16 unk80;
    u16 unk82;
    char pad84[2];
    u16 unk86;
    char pad88[2];
    u16 unk8A;
    char pad8C[0x12];
    s16 unk9E;
    char padA0[0x6C];
    s32 unk10C;
    char pad110[4];
    Vec3 unk114[34];
} Man;

s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif

s32 func_800FD694(Man *man, Man *other) {
    return func_8012E0DC(func_8012E294(func_8012EA9C(&man->unk114[1], &other->unk114[1]), other->unk10C)) >= 0x400;
}
