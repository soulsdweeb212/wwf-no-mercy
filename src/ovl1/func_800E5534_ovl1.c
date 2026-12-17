#include "common.h"

typedef struct {
    u8 a[4][0x44];
    u8 sum[4];
} RecA;

typedef struct {
    u8 a[0xD8];
    u8 sum[4];
} RecB;

typedef struct {
    RecA unk0[0x12];
    RecB unk1368[0x12];
    u8 sum[4];
} Save;

void bzero(void *, s32);
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares these five functions */
void func_8000B834(s32, s32, u8 *);
void func_8000B914(s32, u8 *);
void func_800E299C_ovl1(u8 *, u8 *);
void func_800E2AC0_ovl1(RecB *, u8 *);
void func_800E4B30_ovl1(u8 *, void *, s32);
#endif
extern Save *D_80104BD0;

/* func_800E5534_ovl1 - name: pakBuildImage()
 *
 * Fills the Controller Pak's save image with the 0x12 wrestlers 0xB01 to 0xB12: for each, his four costumes
 * (func_8000B834, packCostume) and his 216-byte record (func_8000B914, packWrestler), each part with its checksum, and
 * a checksum of the whole image at its end (storeChecksum, func_800E4B30_ovl1).
 */
#ifdef TARGET_PC
/* PC: the same steps, with the costume record as func_8000B834 takes it (char, port_decls.h). */
void func_800E5534_ovl1(void) {
    char costume[0x50];
    u8 wrestler[0xD8];
    s32 i;
    s32 j;

    bzero(D_80104BD0, 0x2300);
    func_8000B168();
    for (i = 0; i < 0x12; i++) {
        for (j = 0; j < 4; j++) {
            func_8000B834(i + 0xB01, j, costume);
            func_800E299C_ovl1(D_80104BD0->unk0[i].a[j], costume);
        }
        func_8000B914(i + 0xB01, wrestler);
        func_800E2AC0_ovl1(&D_80104BD0->unk1368[i], wrestler);
        func_800E4B30_ovl1(D_80104BD0->unk0[i].sum, &D_80104BD0->unk0[i], 0x110);
        func_800E4B30_ovl1(D_80104BD0->unk1368[i].sum, &D_80104BD0->unk1368[i], 0xD8);
    }
    func_800E4B30_ovl1(D_80104BD0->sum, D_80104BD0, 0x22E0);
    func_8000B1C4();
}
#else
void func_800E5534_ovl1(void) {
    u8 sp10[0x50];
    u8 sp60[0xD8];
    s32 i;
    s32 j;

    bzero(D_80104BD0, 0x2300);
    func_8000B168();
    for (i = 0; i < 0x12; i++) {
        for (j = 0; j < 4; j++) {
            func_8000B834(i + 0xB01, j, sp10);
            func_800E299C_ovl1(D_80104BD0->unk0[i].a[j], sp10);
        }
        func_8000B914(i + 0xB01, sp60);
        func_800E2AC0_ovl1(&D_80104BD0->unk1368[i], sp60);
        func_800E4B30_ovl1(D_80104BD0->unk0[i].sum, &D_80104BD0->unk0[i], 0x110);
        func_800E4B30_ovl1(D_80104BD0->unk1368[i].sum, &D_80104BD0->unk1368[i], 0xD8);
    }
    func_800E4B30_ovl1(D_80104BD0->sum, D_80104BD0, 0x22E0);
    func_8000B1C4();
}
#endif
