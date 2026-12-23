#include "common.h"

typedef struct {
    char pad0[3];
    s8 unk3;
    char pad4[2];
    s8 unk6;
    char pad7[0x29];
    s8 unk30;
} Arg;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9A10_ovl1 */
void func_800D9A10_ovl1(s32);
#endif
void func_800E2C44_ovl1(void);

void func_80106AEC_ovl5(Arg *arg0) {
    if (arg0->unk6 == 0x57) {
        func_800D9A10_ovl1(0x32);
    } else if (arg0->unk6 == 0x5C) {
        func_800D9A10_ovl1(0x33);
    } else if (arg0->unk6 == 0x5D) {
        func_800D9A10_ovl1(0x34);
    } else if (arg0->unk6 == 0x5E) {
        func_800D9A10_ovl1(0x35);
    }
    if (arg0->unk3 == 0xF) {
        func_800D9A10_ovl1(0x12);
    } else if (arg0->unk3 == 0x21) {
        func_800D9A10_ovl1(0x26);
    } else if (arg0->unk3 == 0x2C) {
        func_800D9A10_ovl1(0x13);
    } else if (arg0->unk3 == 0x4F) {
        func_800D9A10_ovl1(0x16);
    } else if (arg0->unk3 == 0x73) {
        func_800D9A10_ovl1(0x20);
    }
    if (arg0->unk30 == 0x2D) {
        func_800D9A10_ovl1(0x65);
    } else if (arg0->unk30 == 0x3E) {
        func_800D9A10_ovl1(0x6E);
    } else if (arg0->unk30 == 0x3F) {
        func_800D9A10_ovl1(0x6F);
    }
    func_800E2C44_ovl1();
}
