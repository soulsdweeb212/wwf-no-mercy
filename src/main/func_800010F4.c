#include "common.h"

typedef struct Msg { s32 f0; s32 f4; s32 f8; s32 fC; u8 pad[0x40]; s32 f50; void *f54; } Msg;
s32 func_80000D38(s32, void *, void *);
void func_800012B0(Msg *);
s32 func_8002E980(s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80036E00(s32, void *, s32);
void func_80036FE0(void *);
void func_800371EC(void *);
void func_80038410(f32);
void func_80038460(s32);
void func_800387C0(s32);
extern s32 D_80000300;
extern s32 D_80043600;
extern u8 D_8005D528[];
extern Msg *D_8005D8C0;
extern s32 D_8005D8C4;
extern Msg *D_8005D8C8;
extern s32 D_8005D8D0;
extern u16 D_8005D8D4;

void func_800010F4(void) {
    u8 sp10[8];
    Msg *msg;
    u8 *q;
    u8 *base;
    s32 sp1C;
    s32 a0;
    void *a1;

    base = D_8005D528;
    func_80000D38(D_8005D8D0, sp10, base);
    q = base - 0xE0;
    while (1) {
        func_80036CD0(q, &msg, 1);
        if (D_8005D8D4 & 2) {
            a1 = msg;
            a0 = msg->f50;
        } else {
            func_800012B0(msg);
            a0 = func_8002E980(1);
            if (D_8005D8C4 != 0) {
                D_8005D8C8 = msg;
                func_8002E980(a0);
                func_80036CD0(q + 0xA8, &sp1C, 1);
                a0 = func_8002E980(1);
                D_8005D8C8 = 0;
            }
            func_8002E980(a0);
            a0 = func_8002E980(1);
            D_8005D8C0 = msg;
            func_8002E980(a0);
            func_80036FE0((u8 *)msg + 0x10);
            func_800371EC((u8 *)msg + 0x10);
            func_80036CD0(q + 0x38, &sp1C, 1);
            a0 = func_8002E980(1);
            D_8005D8C0 = 0;
            func_8002E980(a0);
            func_80036CD0(q + 0x70, &sp1C, 1);
            if (msg->f8 & 0x40) {
                if (D_80043600 != 0) {
                    if (D_80000300 == 0) {
                        func_80038410(0.833f);
                    }
                    func_800387C0(0);
                    D_80043600 = 0;
                }
                func_80038460(msg->fC);
            }
            a0 = msg->f50;
            a1 = msg->f54;
        }
        func_80036E00(a0, a1, 1);
    }
}
