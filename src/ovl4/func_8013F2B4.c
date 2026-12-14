#include "common.h"

typedef struct Sub310 { char pad[0x20]; s32 unk20; } Sub310;
typedef struct EntB {
    char pad0[8]; s32 unk8; char padC[8]; s32 unk14; char pad18[0x68]; u16 unk80; u16 unk82;
    char pad84[0x18]; u16 unk9C; char pad9E[0x4B]; u8 unkE9; char padEA[0x226]; SLOT_OF(Sub310) unk310;
    char pad314[0x44];
} EntB;
typedef struct TaskB { char pad[0x20]; u16 unk20; char pad22[0xA]; SLOT_OF(EntB) unk2C; SLOT_OF(EntB) unk30; } TaskB;
extern EntB D_80159990[];
extern s32 D_800A9950;
s32 func_800EB970(EntB *, EntB *, f32, s32, s32);
void func_80141880(EntB *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(EntB *, s32);
#endif

s32 func_8013F2B4(TaskB *t) {
    EntB *a;
    EntB *b;
    EntB *e;
    u16 v;
    f32 d;
    s32 x;
    s32 s;

    if (!(t->unk20 & 2)) {
        return 0;
    }
    a = SLOT_PTR(EntB, t->unk2C);
    b = SLOT_PTR(EntB, t->unk30);
    if (!(a->unk82 & b->unk82 & 0x3C5)) {
        return 0;
    }
    if (!(a->unkE9 & 4)) {
        return 0;
    }
    v = b->unk80;
    if (v & 0xC0) {
        if (v & 0x600) {
            return 0;
        }
        d = 200.0f;
        if (!func_800EB970(SLOT_PTR(EntB, t->unk2C), SLOT_PTR(EntB, t->unk30), d, 0, 0)
            && !func_800EB970(SLOT_PTR(EntB, t->unk2C), &D_80159990[SLOT_PTR(EntB, t->unk30)->unk8], d, 0, 0)) {
            return 0;
        }
        if (!(D_800A9950 & 0x4000) && !(SLOT_PTR(EntB, t->unk2C)->unk82 & 1)) {
            return 0;
        }
        e = SLOT_PTR(EntB, t->unk30);
        if (e->unkE9 & D_80159990[e->unk8].unkE9 & 0x10) {
            switch (e->unk14) {
            case 0x44:
            case 0x48:
            case 0x4A:
                e = SLOT_PTR(EntB, t->unk30);
                break;
            default:
                e = &D_80159990[SLOT_PTR(EntB, t->unk30)->unk8];
                break;
            }
            x = SLOT_PTR(EntB, t->unk30)->unk14;
            s = 0;
            switch (x) {
            case 0x48:
            case 0x49:
                if (D_800A9950 & 0x10) {
                    s = (SLOT_PTR(Sub310, e->unk310)->unk20 & 0x80) ? 0xA7 : 0;
                }
                if (e->unk9C & 0x200) {
                    s = 0xA7;
                }
                break;
            default:
                if (D_800A9950 & 0x20) {
                    s = 0xA6;
                }
                if (e->unk9C & 0x100) {
                    s = 0xA6;
                }
                break;
            }
            if (s) {
                func_80141880(SLOT_PTR(EntB, t->unk2C), 0);
                func_800EB5E0(SLOT_PTR(void, t->unk2C), s);
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
