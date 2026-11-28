#include "common.h"

extern u8 D_8005D410[];
extern s32 D_8005D8C0;
extern u16 D_8005D8D4;
void func_800344C0(void);
void func_80036CD0(void *, void *, s32);
void func_80036E00(void *, void *, s32);
void func_80036FE0(void *);
void func_800371EC(void *);
void func_80037220(void);
s32 func_80037240(s32);
void func_80000F98(void) {
    u8 *sp10;
    u8 *sp14;
    s32 a;
    s32 s0;
    s32 s1;
    while (1) {
        func_80036CD0(D_8005D410, &sp10, 1);
        if (!(D_8005D8D4 & 2)) {
            s0 = 0;
            func_800344C0();
            s1 = D_8005D8C0;
            if (s1 != 0) {
                s0 = 2;
                func_80037220();
                func_80036CD0(D_8005D410 + 0x70, &sp14, 1);
                if (func_80037240(s1 + 0x10) != 0) {
                    s0 = 1;
                }
            }
            *(u8 **)(D_8005D410 + 0x4B4) = sp10;
            func_80036FE0(sp10 + 0x10);
            func_800371EC(sp10 + 0x10);
            func_80036CD0(D_8005D410 + 0x70, &sp14, 1);
            *(s32 *)(D_8005D410 + 0x4B4) = 0;
            if (*(s32 *)(D_8005D410 + 0x4B8) != 0) {
                func_80036E00(D_8005D410 + 0xE0, &sp14, 1);
            }
            if (s0 == 1) {
                a = s1 + 0x10;
                func_80036FE0((void *)a);
                func_800371EC((void *)a);
            } else if (s0 == 2) {
                func_80036E00(D_8005D410 + 0x70, &sp14, 1);
            }
        }
        func_80036E00(*(void **)(sp10 + 0x50), *(void **)(sp10 + 0x54), 1);
    }
}
