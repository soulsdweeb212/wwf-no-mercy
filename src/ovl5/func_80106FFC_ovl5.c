#include "common.h"

typedef struct {
    u8 unk0[0x15];
    u8 unk15[0x1C];
    u8 unk31[0x17];
    u16 unk48;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
} Rec;

u8 *func_800E5AF8_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
void bcopy(void *, void *, s32);
void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(u8 *, u8 *);
#endif
void func_80106BEC_ovl5(u8 *, u8 *);
void func_8001A9A0(u8 *, u8 *);
void func_8000093C(void *);

/* Turns text record arg0 (0x80 bytes: names, height, weight, spelled out in digits) into arg1. */
void func_80106FFC_ovl5(s32 arg0, Rec *arg1) {
    u8 *src;
    u8 *buf;

    src = func_800E5AF8_ovl1() + (arg0 * 0x80 + 0x40);
    bcopy(src + 2, arg1, 0x10);
    bcopy(src + 0x12, arg1->unk15, 0xB);
    arg1->unk4C = 0;
    arg1->unk4B = 0x33;
    arg1->unk4A = (src[0x1D] - '5') * 12 + (src[0x1F] - '0') * 10 + (src[0x20] - '0');
    if (arg1->unk4A >= 0x24) {
        arg1->unk4A = 0x23;
    }
    arg1->unk48 = (src[0x23] - '1') * 100 + (src[0x24] - '0') * 10 + (src[0x25] - '0');
    if (arg1->unk48 >= 500) {
        arg1->unk48 = 499;
    }
    buf = func_800007D4(0x3F);
    bzero(buf, 0x3F);
    func_8001AC44(arg1->unk31, buf);
    func_80106BEC_ovl5(buf, src);
    func_8001A9A0(buf, arg1->unk31);
    func_8000093C(buf);
}
