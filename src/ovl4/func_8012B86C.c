#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x20];
    s32 unk3C;
    s32 unk40;
    char pad44[0x3E];
    u16 unk82;
    char pad84[0x78];
    Vec3 unkFC;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    char pad114[0xC];
    Vec3 unk120;
    char pad12C[0x15C];
    Vec3 unk288;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;
typedef struct Row { s32 v[45]; } Row;
#ifdef TARGET_PC
/* PC: D_8016AE24 is inside the records at D_8016AE10. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE24 ((Row *)(D_8016AE10 + 0x14))
#else
extern Row D_8016AE24[];
#endif
void func_800EB948(Man *, s32);
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 and func_8012C928 */
void func_80112074(Man *, Man *);
void func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif

void func_8012B86C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    f32 y;
    s32 n;

    switch (man->unk18) {
    case 0:
        func_80131BD0(man, &man->unk288);
        man->unk288.y += -3.0;
        y = 10.0f;
        if (man->unk82 & 1) {
            y = 100.0f;
        }
        if (man->unk120.y <= y) {
            man->unkFC.y = y - 10.0;
            man->unk82 &= 0xFFE7;
            D_8016AE24[man->unk3C].v[man->unk40] = -1;
            func_800EB948(man, 1);
        }
        break;
    case 1:
        if ((s32)func_8012E0F0(func_8012E294(0, man->unk108)) > 0x200) {
            n = man->unk108 > 0 ? 0 : 2;
        } else {
            n = man->unk110 > 0 ? 3 : 1;
        }
        func_8012F848(man, n + 0x32CA, 1);
        func_800EC880(man, 0x51);
        func_800EC8EC(man, man);
        func_80112074(man, man);
        man->unk18++;
    case 2:
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x200);
        break;
    }
}
