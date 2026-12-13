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

#ifdef TARGET_PC
s32 func_801117E4(void *arg0, void *arg1, s32 flags) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Man *man = arg0;
    Man *other = arg1;
#else
s32 func_801117E4(Man *man, Man *other, s32 flags) {
#endif
    s32 angle;

    if (!(man->unk86 & 0x20)) {
        if ((flags & 4) && (man->unk82 & other->unk82 & 0x3C5) && (other->unk80 & 8)) {
            if (man->unk10 != other->unk9E) {
                if (man->unk86 & 0x2000) {
                    angle = man->unk28;
                } else {
                    angle = man->unk10C;
                }
                if (func_8012E0DC(func_8012E294(func_8012EA9C(&man->unk114[1], &other->unk114[1]), angle)) < 0x2AA) {
                    man->unk10 = other->unk9E;
                    if (man->unk86 & 0x2000) {
                        man->unk10C = man->unk28;
                    }
                    return 1;
                }
                return 0;
            }
            return 2;
        }
        return 0;
    }
    return 0;
}
