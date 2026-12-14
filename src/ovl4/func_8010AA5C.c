#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    char pad10[3];
    s8 unk13;
    char pad14[0x10];
    s32 unk24;
    char pad28[0x2A];
    s16 unk52;
    char pad54[0x18];
    f32 unk6C[4];
} StateA6F0;
typedef struct {
    char pad0[0x9E];
    s16 unk9E;
    char padA0[0x4E];
    u8 unkEE;
} Man;
typedef struct {
    char pad0[0x2A4];
    s16 unk2A4;
    char pad2A6[0x448 - 0x2A6];
} E448;
#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((E448 *)((uptr)D_8008FA70 - 0xD4))
#else
extern E448 D_8008F99C[];
#endif
extern u16 D_8014D230[];
extern StateA6F0 *D_8015A6F0;
extern s16 D_8015A700[];
extern Man *D_8016B8E8;
extern s8 D_8016B9CE;
void func_800FCEB4(s32);

void func_8010AA5C(void) {
    s16 dir;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8016B8E8->unkEE & 2) {
            func_800FCEB4(0);
            return;
        }
        if (D_8016B9CE == 2) {
            func_800FCEB4(0);
            return;
        }
        switch (D_8015A700[D_8008F99C[D_8016B8E8->unk9E].unk2A4] + 0x3322) {
        case 0x42F3:
        case 0x42F4:
        case 0x42F6:
        case 0x4382:
        case 0x4385:
        case 0x4386:
        case 0x4388:
        case 0x4389:
        case 0x445E:
        case 0x445F:
        case 0x4460:
            D_8015A6F0->unkE = 4;
            dir = D_8015A6F0->unk52;
            if (D_8015A6F0->unk6C[(s16)(dir ^ 2)] > 100.0) {
                D_8015A6F0->unkC = D_8014D230[dir] | 4;
            } else {
                D_8015A6F0->unkC = D_8014D230[(s16)(dir ^ 1)] | 4;
            }
            D_8015A6F0->unk4++;
            return;
        default:
            func_800FCEB4(0);
            return;
        }
        break;
    case 1:
        switch (D_8015A6F0->unk24) {
        case 2:
            D_8015A6F0->unk13 = 0x50;
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 0x2B:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
