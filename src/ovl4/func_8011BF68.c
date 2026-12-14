#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x5C];
    s32 unk78;
    char pad7C[6];
    u16 unk82;
    u16 unk84;
    char pad86[4];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[2];
    u16 unkD0;
    char padD2[0x2A];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x15C];
    Vec3 unk288;
    char pad294[0x44];
    f32 unk2D8;
    char pad2DC[0x6C];
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
    SLOT_OF(void) unk348;
#else
    struct { char pad0[0x18]; Vec3 unk18; char pad24[4]; u16 unk28; } *unk348;
#endif
    char pad34C[8];
    SLOT_OF(void) unk354;
} Man;                                  /* 0x358 */
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern u16 D_801465A0[];
extern u16 D_801465A8[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011C1C8 */
s32 func_8011C1C8(Man *, Man *);
#endif

/* Limits the direction bits *arg2 to the two sides along side unkCC; 1 when the wanted one is not among them. */
s32 func_8011BF68(Man *arg0, Man *arg1, u16 *arg2) {
    u16 mask;
    s32 taken;

    mask = D_801465A8[arg0->unkCC] | D_801465A0[arg0->unkCC];
    *arg2 = *arg2 & mask;
    if (!(*arg2 & 0xF00)) {
        taken = func_8011C1C8(arg0, arg1);
        /* a single | between two truth values, as in Revenge (chooseRopeDragDirection) */
        if (((taken & 0xFFFF) == 0) | ((taken & 0xFFFF) == mask)) {
            switch (arg0->unkCC) {
            case 0:
                if (arg0->unkFC.x < 0.0f) {
                    *arg2 = 0x200;
                } else {
                    *arg2 = 0x100;
                }
                break;
            case 1:
                if (arg0->unkFC.z > 0.0f) {
                    *arg2 = 0x800;
                } else {
                    *arg2 = 0x400;
                }
                break;
            case 2:
                if (arg0->unkFC.x > 0.0f) {
                    *arg2 = 0x100;
                } else {
                    *arg2 = 0x200;
                }
                break;
            case 3:
                if (arg0->unkFC.z < 0.0f) {
                    *arg2 = 0x400;
                } else {
                    *arg2 = 0x800;
                }
                break;
            }
        } else if (D_801465A0[arg0->unkCC] & taken) {
            *arg2 = D_801465A8[arg0->unkCC];
        } else {
            *arg2 = D_801465A0[arg0->unkCC];
        }
    }
    if (arg0->unk14 == 0x11) {
        if (*arg2 & D_801465A0[arg0->unkCC]) {
            *arg2 = D_801465A0[arg0->unkCC];
            return 0;
        }
        *arg2 = D_801465A8[arg0->unkCC];
        return 1;
    }
    if (*arg2 & D_801465A8[arg0->unkCC]) {
        *arg2 = D_801465A8[arg0->unkCC];
        return 0;
    }
    *arg2 = D_801465A0[arg0->unkCC];
    return 1;
}
