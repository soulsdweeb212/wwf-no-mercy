#include "common.h"

typedef struct Man {
    char pad0[0xEE];
    u8 unkEE;
} Man;

extern Man *D_8016B8E8;
extern s8 D_8016B9CE;

void func_800FCEB4(s32);
void func_8010A084(void);

void func_80103A5C(void) {
    if (!(D_8016B8E8->unkEE & 6) && D_8016B9CE != 2) {
        func_8010A084();
    }
    func_800FCEB4(0);
}
