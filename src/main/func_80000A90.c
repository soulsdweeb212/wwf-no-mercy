#include "common.h"

typedef struct {
    u8 mq[0x18];
    void *msgs[8];
} MQ;

typedef struct {
    s16 unk0;
    u8 pad2[0x20 - 0x2];
    s16 unk20;
    u8 pad22[0x40 - 0x22];
    MQ q;
    u8 pad78[0xB0 - 0x78];
    u8 thread[0x1B0];
    s32 unk260;
    u8 pad264[0x27C - 0x264];
    s32 unk27C;
} Sched;

typedef struct {
    MQ q[6];
    u8 thread1[0x1B0];
    u8 thread2[0x1B0];
} SchedGlobals;

void func_80036B60(void *, void *, s32);
void func_80036F30(s32, void *, s32);
void func_80037520(void *, s32, void (*)(void *), void *, void *, s32);
void func_800376E0(void *);
void func_80037EB0(s32);
void func_800381F0(void *, s32, s32);
void func_80038250(void *);
void func_800387C0(s32);
void func_80000E3C(void *);
void func_80000F98(void *);
void func_800010F4(void *);
extern s32 D_80000300;
extern u8 D_80053810[][0x50];
extern u8 D_80059410[0x2000];
extern u8 D_8005B410[0x2000];
extern SchedGlobals D_8005D410;
extern s32 D_8005D8C0;
extern s32 D_8005D8C4;
extern s32 D_8005D8C8;
extern Sched *D_8005D8D0;
extern s16 D_8005D8D4;
extern u16 D_8005D8D6;

void func_80000A90(Sched *sc, void *stack, s32 arg2, u8 mode, u8 retrace) {
    sc->unk0 = 1;
    D_8005D8D0 = sc;
    sc->unk260 = 0;
    sc->unk27C = 0;
    sc->unk20 = 4;
    D_8005D8C0 = 0;
    D_8005D8C4 = 0;
    D_8005D8C8 = 0;
    D_8005D8D4 = 0;
    if (D_80000300 == 0) {
        D_8005D8D6 = 25;
    } else {
        D_8005D8D6 = 30;
    }
    D_8005D8D6 = D_8005D8D6 / retrace - 3;
    func_80036B60(&sc->q.mq, sc->q.msgs, 8);
    func_80036B60(&D_8005D410.q[1].mq, D_8005D410.q[1].msgs, 8);
    func_80036B60(&D_8005D410.q[0].mq, D_8005D410.q[0].msgs, 8);
    func_80036B60(&D_8005D410.q[2].mq, D_8005D410.q[2].msgs, 8);
    func_80036B60(&D_8005D410.q[3].mq, D_8005D410.q[3].msgs, 8);
    func_80036B60(&D_8005D410.q[5].mq, D_8005D410.q[5].msgs, 8);
    func_80036B60(&D_8005D410.q[4].mq, D_8005D410.q[4].msgs, 8);
    func_80037EB0(0xFE);
    func_80038250(D_80053810[mode]);
    func_800387C0(1);
    func_800381F0(&sc->q.mq, 0x29A, retrace);
    func_80036F30(0xE, &sc->q.mq, 0x29D);
    func_80036F30(4, &D_8005D410.q[2].mq, 0x29B);
    func_80036F30(9, &D_8005D410.q[3].mq, 0x29C);
    func_80037520(sc->thread, 4, func_80000E3C, sc, stack, 0x78);
    func_800376E0(sc->thread);
    func_80037520(D_8005D410.thread1, 0x12, func_80000F98, &D_8005D410, D_80059410 + 0x2000, 0x6E);
    func_800376E0(D_8005D410.thread1);
    func_80037520(D_8005D410.thread2, 0x11, func_800010F4, &D_8005D410, D_8005B410 + 0x2000, 0x64);
    func_800376E0(D_8005D410.thread2);
}
