#include "common.h"

typedef struct C2E4 { char p0[0x15]; s8 u15; char p16[0x1E]; u32 u34; char p38[4]; union { u32 w; u16 h; } f; } C2E4;
typedef struct B8E8 { char p0[0x18]; s32 u18; char p1C[0x5C]; u32 u78; char p7C[0x22]; s16 u9E; char pA0[0x244]; SLOT_OF(C2E4) u2E4; } B8E8;
typedef struct A6F0 { char p0[4]; s32 st; char p8[4]; u16 uC; u16 uE; u16 u10; u8 p12; u8 u13; u8 u14; char p15[3]; s32 u18; char p1C[8]; s32 u24; char p28[0x26]; s16 u4E; char p50[0x30]; u8 u80; char p81[7]; SLOT_OF(u8) u88; } A6F0;
typedef struct P9618 { char p[0xEE]; u8 uEE; } P9618;
extern A6F0 *D_8015A6F0;
extern B8E8 *D_8016B8E8;
extern P9618 *D_80159618;
extern s16 D_80145D84[], D_80145D90[];
extern u16 D_8014D218[], D_8014D228[], D_8014D258[];
extern s8 D_8016B718[];
extern s32 D_80159628;
extern u32 D_80097EC0;
extern s32 func_8012E040(s32);
extern s32 func_8012DFF4(void);
extern void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80102120 */
extern s32 func_801011E4(void), func_8010183C(void), func_80101A94(void), func_80101BDC(void), func_80101D4C(void), func_80101E44(void), func_80101FE8(void), func_80102120(void);
#else
extern s32 func_801011E4(void), func_8010183C(void), func_80101A94(void), func_80101BDC(void), func_80101D4C(void), func_80101E44(void), func_80101FE8(void);
#endif

void func_801009B0(void) {
    s32 s0, s1, idx, n, m, k;
    u32 x;
    C2E4 *c;
    A6F0 *q;
    switch (D_8015A6F0->st) {
    case 0:
        q = D_8015A6F0;
        q->u14 = 0;
        q->u10 = 0;
        s1 = 0xF;
        if (D_80159618->uEE & 4) {
            s0 = 7;
        } else {
            idx = SLOT_PTR(C2E4, D_8016B8E8->u2E4)->u15 / 3;
            s1 = D_80145D84[idx];
            s0 = D_80145D90[idx];
            if (func_8012E040(100)) {
                s1 = 0xF;
                s0 = 5;
            }
        }
        n = func_8012DFF4();
        D_8015A6F0->st++;
        D_8015A6F0->u18 = s1 + n % (s0 * 2) - s0;
        return;
    case 1:
        if (D_8015A6F0->u24 != 0xD) break;
        if (--D_8015A6F0->u18 >= 0) return;
        if (D_8016B718[D_8016B8E8->u9E] != 0) {
            if (func_801011E4() != 0) return;
        }
        if ((D_8016B8E8->u78 & 5) == 5) {
            c = SLOT_PTR(C2E4, D_8016B8E8->u2E4);
#ifdef TARGET_PC
            /* PC: the N64 reads the 16-bit number at +0x3C and the two bytes behind it as one number. 0x30000 lies
             * in its high half, the number at +0x3C: 3 there. */
            if (((c->f.h & 1) && (c->f.h & 2)) || !(c->f.h & 3)) {
#else
            if (((c->f.h & 1) && (c->f.h & 2)) || !(c->f.w & 0x30000)) {
#endif
                if (func_8012E040(200) && !(D_8016B8E8->u78 & 0x700)) {
                    D_8015A6F0->uC = D_8015A6F0->uE = 0x20;
                    D_8015A6F0->st = 3;
                    return;
                }
            }
            if (D_8016B8E8->u78 & 0x100) {
                if (func_8012E040(-(D_8015A6F0->u4E < 10) & 100)) {
                    D_8015A6F0->u10 = 0xC000;
                    D_8015A6F0->st++;
                    return;
                }
                if (D_8016B8E8->u78 & 0x80) {
                    if (!(SLOT_PTR(C2E4, D_8016B8E8->u2E4)->f.h & 0x40)) {
                        func_800FCEB4(0x1A);
                        return;
                    }
                } else if (!(SLOT_PTR(C2E4, D_8016B8E8->u2E4)->f.h & 0x20)) {
                    func_800FCEB4(0x1A);
                    return;
                }
                D_8015A6F0->u14 = 0x50;
                D_8015A6F0->st++;
                return;
            } else if (D_8016B8E8->u78 & 0x200) {
                if (SLOT_PTR(C2E4, D_8016B8E8->u2E4)->f.h & 0x80) {
                    D_8015A6F0->u14 = 0x50;
                } else {
                    D_8015A6F0->u10 = 0x8000;
                }
                D_8015A6F0->st++;
                return;
            } else if (D_8016B8E8->u78 & 0x400) {
                if (SLOT_PTR(C2E4, D_8016B8E8->u2E4)->f.h & 0x100) {
                    D_8015A6F0->u14 = 0x50;
                } else {
                    D_8015A6F0->u10 = 0x8000;
                }
                D_8015A6F0->st++;
                return;
            } else {
                if ((SLOT_PTR(C2E4, D_8016B8E8->u2E4)->u34 & 2) && !(D_8016B8E8->u78 & 0x80)) {
                    if (func_8012E040(0x2BC)) {
                        D_8015A6F0->u10 = 0x4000;
                        D_8015A6F0->st++;
                        return;
                    }
                }
                if (func_8012E040(-(D_8015A6F0->u4E < 10) & 100)) {
                    D_8015A6F0->u10 = 0xC000;
                } else {
                    if (D_8016B8E8->u78 & 0x80) {
                        m = SLOT_PTR(C2E4, D_8016B8E8->u2E4)->f.h & 2;
                    } else {
                        m = SLOT_PTR(C2E4, D_8016B8E8->u2E4)->f.h & 1;
                    }
                    if (m) {
                        D_8015A6F0->u14 = 0x50;
                        D_8015A6F0->st++;
                        return;
                    }
                    func_800FCEB4(0x1A);
                    return;
                }
                D_8015A6F0->st++;
                return;
            }
        } else {
            if (func_8012E040(100) && !(D_8016B8E8->u78 & 0x700)) {
                D_8015A6F0->uC = D_8015A6F0->uE = 0x20;
                D_8015A6F0->st = 3;
                return;
            }
            if ((D_8016B8E8->u78 & 0x180) == 0x100) {
                u8 *p = SLOT_PTR(u8, D_8015A6F0->u88);
                if ((*(u32 *)(p + 0x1928) & 0x8000) || (*(u32 *)(p + 0x194C) & 0x8000) || (*(u32 *)(p + 0x1CD0) & 0x8000)) n = 300;
                else n = 100;
                if (func_8012E040(n)) {
                    D_8015A6F0->uC = D_8015A6F0->uE = 0x20;
                    func_800FCEB4(0);
                    return;
                }
            }
            x = D_8016B8E8->u78;
            if (x & 0x600) {
                n = (x & 4) ? 150 : 300;
                if (func_8012E040(n)) {
                    D_8015A6F0->u10 = 4;
                } else {
                    D_8015A6F0->u10 = 0x8000;
                }
                D_8015A6F0->st++;
                return;
            } else if (x & 0x100) {
                if (x & 0x80) {
                    func_800FCEB4(0x1A);
                    return;
                }
                if (D_8015A6F0->u80 & 0x10) {
                    if (func_8012E040(-((x & 4) == 0) & 0x32)) {
                        D_8015A6F0->u10 = 4;
                        D_8015A6F0->st++;
                        return;
                    }
                }
                func_800FCEB4(0x1A);
                return;
            } else {
                if (!(x & 0x80)) {
                    if (D_8015A6F0->u80 & 0x10) {
                        if (D_80159628 >= 10 && func_8012E040(0x320)) {
                            D_8015A6F0->u10 = D_8014D258[func_80101D4C()] | 4;
                            D_8015A6F0->st++;
                            return;
                        }
                        if (func_8010183C()) return;
                        if (D_8016B8E8->u78 & 4) {
                            k = func_80101A94();
                            if (k != -1) {
                                D_8015A6F0->u10 = D_8014D228[k] | 4;
                                func_800FCEB4(0x75);
                                return;
                            }
                        }
                        if (!(D_8016B8E8->u78 & 4)) {
                            if (func_8012E040(0x4B)) {
                                D_8015A6F0->u10 = D_8014D258[func_80101E44()] | 4;
                                D_8015A6F0->st++;
                                return;
                            }
                        }
                        if (D_80097EC0 & 0x10000) {
                            if (func_8012E040(0x1F4)) {
                                D_8015A6F0->u10 = 1;
                                D_8015A6F0->st++;
                                return;
                            }
                        }
                        if (func_8012E040(0xFA)) {
                            D_8015A6F0->u10 = D_8014D218[func_80101BDC()] | 4;
                            D_8015A6F0->st++;
                            return;
                        }
                    }
                    x = D_8016B8E8->u78;
                }
                if (x & 0x80) {
                    if (func_80101FE8()) {
                        func_800FCEB4(0x6F);
                        return;
                    }
#ifdef TARGET_PC
                    /* PC: func_80102120 writes a0 and a1 before it reads them, and passes a2 and a3 on to
                     * func_801022F0, which reads neither, so any value does. */
                    if (func_80102120(NULL, 0, NULL, 0)) {
#else
                    if (func_80102120()) {
#endif
                        func_800FCEB4(0x70);
                        return;
                    }
                    func_800FCEB4(0x1A);
                    return;
                }
                if (x & 4) {
                    if (SLOT_PTR(C2E4, D_8016B8E8->u2E4)->u34 & 2) {
                        if (func_8012E040(0x2BC)) {
                            D_8015A6F0->u10 = 0x4000;
                            D_8015A6F0->st++;
                            return;
                        }
                    }
                }
                func_800FCEB4(0x1A);
                return;
            }
        }
    case 2:
        if (D_8015A6F0->u24 != 0xD) {
            if (D_8015A6F0->u24 != 0x20) break;
            return;
        }
        D_8015A6F0->u13 = D_8015A6F0->u14;
        D_8015A6F0->uC = D_8015A6F0->uE = D_8015A6F0->u10;
        return;
    case 3:
        if (D_8015A6F0->u24 != 0xD) break;
        if (D_8016B8E8->u18 >= 10) D_8015A6F0->st++;
        return;
    case 4:
        if (D_8015A6F0->u24 != 0xD) break;
        if (D_8016B8E8->u18 < 10) D_8015A6F0->st = 0;
        return;
    default:
        return;
    }
    func_800FCEB4(0);
}
