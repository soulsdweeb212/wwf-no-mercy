#include "common.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
} Pad;

typedef struct {
    Pad *unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} E8009EDA0;

void bcopy(void *, void *, s32);
void func_80005818(s32);
void func_800DA7A4_ovl1(s32);
#ifndef TARGET_PC /* on PC, D_8009EDA0's entries are port_decls.h's PadRecord (declared below) */
extern E8009EDA0 D_8009EDA0[];
#endif
extern s32 D_800F2954;
extern s32 D_80104CFC;
extern s32 D_801059F4;
extern u8 D_80106328[4][16];
extern s16 D_80106498;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106638, a PadRecord, whose field at +0x08 is D_80106640 */
extern E8009EDA0 D_80106638;
extern u16 D_80106640;
#endif
extern u16 D_80106646[];

#ifdef TARGET_PC
/* PC: the controllers' entries D_8009EDA0 are port_decls.h's PadRecord, 12 bytes, which do not keep the address of the
 * port's status record that the N64 keeps at +0 (func_800056C0 puts &D_80063388[port] there). So the test of a plugged
 * controller reads that status record itself: libultra's OSContStatus (+0 the type, +2 the status, +3 the error), whose
 * error byte at +3 the N64 reads (lbu 0x3). D_80106638 is a PadRecord too, and D_80106640 its field at +0x08. */
typedef struct ContStatus {
    u16 type;   /* N64 +0x00 */
    u8 status;  /* +0x02 */
    u8 error;   /* +0x03: 0 when the controller answered */
} ContStatus;
extern ContStatus D_80063388[4];
extern PadRecord D_8009EDA0[4];

void func_800DA90C_ovl1(void) {
    s32 i;
    s32 j;
    s32 n;

    func_80005818(1);
    n = D_80104CFC;
    if (n != D_801059F4) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                D_80106328[i][j] = 0;
            }
        }
        D_801059F4 = n;
    }
    for (i = 0, D_800F2954 = 0; i < 4; i++) {
        if (D_80063388[i].error == 0 && D_800F2954 == i) {
            D_800F2954 = i + 1;
        }
        D_80106646[i] = 0;
        for (j = 0; j < 16; j++) {
            if ((D_8009EDA0[i].pressed >> j) & 1) {
                D_80106646[i] |= 1 << j;
                D_80106328[i][j] = 4;
            } else if ((D_8009EDA0[i].held >> j) & 1) {
                if (D_80106328[i][j]-- & 0x80) {
                    D_80106646[i] |= 1 << j;
                    D_80106328[i][j] = 1;
                }
            }
        }
    }
    if (n >= 4) {
        func_800DA7A4_ovl1(n);
    } else {
        bcopy(&D_8009EDA0[n], &D_80106638, sizeof(PadRecord));
        D_80106638.unk8 = D_80106646[n];
    }
    D_80106498 = 0;
}
#else
void func_800DA90C_ovl1(void) {
    s32 i;
    s32 j;
    s32 n;

    func_80005818(1);
    n = D_80104CFC;
    if (n != D_801059F4) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                D_80106328[i][j] = 0;
            }
        }
        D_801059F4 = n;
    }
    for (i = 0, D_800F2954 = 0; i < 4; i++) {
        if (D_8009EDA0[i].unk0->unk3 == 0 && D_800F2954 == i) {
            D_800F2954 = i + 1;
        }
        D_80106646[i] = 0;
        for (j = 0; j < 16; j++) {
            if ((D_8009EDA0[i].unk6 >> j) & 1) {
                D_80106646[i] |= 1 << j;
                D_80106328[i][j] = 4;
            } else if ((D_8009EDA0[i].unk4 >> j) & 1) {
                if (D_80106328[i][j]-- & 0x80) {
                    D_80106646[i] |= 1 << j;
                    D_80106328[i][j] = 1;
                }
            }
        }
    }
    if (n >= 4) {
        func_800DA7A4_ovl1(n);
    } else {
        bcopy(&D_8009EDA0[n], &D_80106638, 0xC);
        D_80106640 = D_80106646[n];
    }
    D_80106498 = 0;
}
#endif
