#include "common.h"

typedef struct {
    s8 f0, f1, f2, f3, f4, f5; u8 f6; u8 pad7[0xD];
    int f14, f18, f1C; u8 pad20[0x10];
    int f30;
} S;
int func_80003C94(void *, int, void *);
void func_8000BEB0(void *, void *);
void func_8000C1A8(int, void *);
void func_8000C314(void *, int, int, int);
void func_8000F278(void *);
int func_80010980(int, int);
int func_800109E8(int, int);
extern u8 D_800698F0;
extern u8 D_800698F1;
extern u8 D_800698F2;
extern u8 D_800698F3;

void func_8000C398(S *arg0, u16 arg1) {
    char sp10[16];
    u8 *p = &D_800698F0;
    int a1;
    int a2;
    func_80003C94(sp10, arg1, p);
    arg0->f6 = D_800698F1 & 0x80;
    D_800698F1 &= 0x7F;
    arg0->f0 = 1;
    arg0->f2 = D_800698F1;
    arg0->f1 = D_800698F2;
    arg0->f4 = D_800698F3 >> 4;
    arg0->f5 = D_800698F3 & 0xF;
    if (arg0->f30 == 0) {
        a1 = arg0->f2;
        if (a1 > 0) {
            a2 = arg0->f1;
            if (a2 > 0) {
                func_8000C314(arg0, a1, a2, 0x18);
                if (arg0->f2 > 0) {
                    func_8000C1A8(arg0->f14, p);
                }
                if (arg0->f1 > 0) {
                    func_8000BEB0(arg0, p);
                    func_8000F278(arg0);
                }
                return;
            }
            goto set_f14; /* goto kept: a1 re-tested after the if/else, or the f14 call repeated here (cse makes it f(0, ..)) */
        }
    } else {
        a1 = arg0->f2;
    }
    if (a1 > 0) {
set_f14:
        arg0->f14 = func_80010980(arg0->f30, (u16)a1);
    }
    if (arg0->f1 > 0) {
        arg0->f1C = func_800109E8(arg0->f30, (u16)((arg0->f1 / 2) + 5));
        arg0->f18 = func_800109E8(arg0->f30, 0x18);
    }
    if (arg0->f2 > 0) {
        func_8000C1A8(arg0->f14, p);
    }
    if (arg0->f1 > 0) {
        func_8000BEB0(arg0, p);
        func_8000F278(arg0);
    }
}
