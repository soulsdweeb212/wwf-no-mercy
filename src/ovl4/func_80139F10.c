#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Item {
    char pad0[0x44];
    Vec3 unk44;
    char pad50[0x64];
} Item;                                  /* 0xB4 */
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    char pad18[0x2C];
    s32 unk44;
    char pad48[0x38];
    u16 unk80;
    char pad82[0x68];
    u8 unkEA;
    char padEB[0x35];
    Vec3 unk120;
    char pad12C[0x1DC];
    s16 unk308;
    char pad30A[0x4E];
} Man;                                  /* 0x358 */
extern Man D_80159990[4];
#ifdef TARGET_PC
/* PC: D_801667C0 names a place 100 rows before the records at D_8016AE10, whose numbers start at 100. On the PC the
 * two would be separate variables, so the PC counts from the records. */
extern u8 D_8016AE10[];
#define D_801667C0 ((Item *)((uptr)D_8016AE10 - 0x4650))
#else
extern Item D_801667C0[];                /* items are numbered from 100: D_8016AE10 - 100 */
#endif
s32 func_8012069C(Man *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
s32 func_8013A1A4(Man *, Man *);
void func_8013A2F0(Man *, Man *);
void func_80141D70(s32, s32, Vec3 *);

/* did the dive hit a man or an item? n stays unset for the other moves */
#ifdef TARGET_PC
s32 func_80139F10(void *arg0, void *arg1) {
    /* PC: port_decls.h declares the two records void *, because each caller has a type of its own for them. */
    Man *man = arg0;
    Man *opp = arg1;
#else
s32 func_80139F10(Man *man, Man *opp) {
#endif
    Vec3 v;
    s32 n;
    s32 hit;
    Man *other;

    switch (man->unk308) {
    case 0x4B:
        n = 0x1C;
        break;
    case 0x10D:
        n = 6;
        break;
    case 0x10C:
        n = 5;
        break;
    case 0x116:
        n = 9;
        break;
    case 0x10E:
        n = 7;
        break;
    case 0x10F:
    case 0x110:
        n = 8;
        break;
    case 0x109:
    case 0x10A:
        n = 0xC;
        break;
    case 0x111:
    case 0x113:
        n = 0xA;
        break;
    case 0x112:
        n = 0xB;
        break;
    case 0x119:
        n = 0x10;
        break;
    case 0x3D:
        n = 0x1F;
        break;
    }
    if (n == 0xB && (opp->unk80 & 0xC0)) {
        opp->unk80 |= 8;
        D_80159990[opp->unk8].unk80 |= 8;
        hit = func_8012069C(man, 0, n);
        opp->unk80 &= ~8;
        D_80159990[opp->unk8].unk80 &= ~8;
    } else {
        hit = func_8012069C(man, 0, n);
    }
    if (hit != -1) {
        if (hit < 0x64) {
            other = &D_80159990[hit];
            if (func_8013A1A4(other, man)) {
                return 0;
            }
            func_8013A2F0(man, other);
            man->unkEA |= 8;
            return 1;
        }
        func_8012EAC4(func_8012EA9C(&man->unk120, &D_801667C0[hit].unk44), 1.0f, &v);
        func_80141D70(hit - 0x64, 3, &v);
        return 1;
    }
    return 0;
}
