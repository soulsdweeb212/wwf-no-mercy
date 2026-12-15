#include "common.h"

typedef struct {
    char p[0x2F30];
    void *f2F30;
    void *f2F34;
    s16 f2F38;
    char q[0x1E];
} Blk;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
} ViMode;
extern char D_57270[];
extern char D_57310[];
extern int D_80000300;
extern u8 D_80043614;
extern char D_80054990[];
extern char D_800549E0[];
extern char D_80054A30[];
extern Blk *D_8005D8E0[];
extern char D_8005E8F0[];
extern char D_8005EAA0[];
extern char D_80060AA0[];
extern char D_80060AA8[];
extern char D_80060AC0[];
extern char D_80060B00[];
extern char D_80060B18[];
extern char D_80060B20[];
extern char D_80060B38[];
extern ViMode D_80060B40;
extern char *D_80060B90;
extern s16 D_800619B0;
extern s16 D_800619B2;
extern s16 D_800619B4;
extern char *D_800BD94C;
extern void func_80000590();
extern void func_8000062C();
extern char *func_800007D4();
extern void func_80001A04();
extern int func_8002E980();
extern void bcopy();
extern void bzero();
extern void func_80036B60();
extern void func_80037520();
extern void func_800376E0();
extern void func_80038250();
extern void func_800382A0();
extern void func_800387C0();
extern void func_80003138();

void func_80001340(void) {
    u32 i;
    Blk *b;
    int mask;

    if (D_80043614 == 1) {
        D_80043614 = 0;
        {
            char *e = D_57310;
            char *s = D_57270;
            int n = e - s;
            D_800BD94C = func_800007D4(n);
            func_8000062C(s, D_800BD94C, n);
        }
        func_80036B60(D_80060AA8, D_80060AC0, 0x10);
        func_80000590(D_80060AA0, D_80060AA8);
        func_80037520(D_8005E8F0, 3, func_80003138, 0, D_8005EAA0 + 0x2000, 0x46);
        func_80036B60(D_80060B00, D_80060B18, 1);
        func_80036B60(D_80060B20, D_80060B38, 1);
        func_800376E0(D_8005E8F0);
        if (D_80000300 == 1) {
            bcopy(D_80054990, &D_80060B40, 0x50);
        } else if (D_80000300 == 2) {
            bcopy(D_800549E0, &D_80060B40, 0x50);
        } else {
            bcopy(D_80054A30, &D_80060B40, 0x50);
        }
        mask = func_8002E980(0x80401);
        D_80060B40.f8 = 0x1E0;
        D_80060B40.f20 = 0x300;
        D_80060B40.f28 = 0x3C0;
        D_80060B40.f3C = 0x3C0;
        func_8002E980(mask);
        func_80038250(&D_80060B40);
        func_800382A0(0x6A);
        func_800387C0(1);
        for (i = 0; i < 2; i++) {
            b = (Blk *)func_800007D4(0x2F58);
            D_8005D8E0[i] = b;
            b->f2F38 = 2;
            b->f2F30 = D_80060AA8;
            b->f2F34 = (char *)D_8005D8E0[i] + 0x2F38;
        }
        /* The work-block pool: 900 blocks of 0xB8 bytes, one per mesh the game draws, sort key at +0x00. It is made and
         * cleared only here, once at boot; nothing clears it again (a block handed out gets only its key, node and
         * next cleared). So a second match finds what the first left in it: at its first frame three of the ten
         * meshes func_8001BDDC sorts (indices 4, 5, 7) still have the key 0 of the first match's last frame, and are
         * drawn in a later graphics task (func_80002FA4 makes one task per run of equal keys). From frame 2 on the
         * keys are equal again. (measured on the PC) */
        D_80060B90 = func_800007D4(0x286E0);
        bzero(D_80060B90, 0x286E0);
        func_80001A04();
    }
    D_800619B0 = 0;
    D_800619B2 = 0;
    D_800619B4 = 0;
}
