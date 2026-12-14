#include "common.h"

#define F(p,t,o) (*(t *)((u8 *)(p) + (o)))
extern u8 *D_80159618, *D_8015A6F0, *D_8016B8E8;
extern s8 D_8016B718[];
extern s8 D_80159980, D_8016B93C, D_8016B9CE, D_8016B9E0;
extern s16 D_80145758[], D_80145764[], D_80145770[], D_8014577C[];
extern u8 D_8014571C[], D_80145728[], D_80145734[], D_80145740[];
extern const f64 D_8014F178, D_8014F180, D_8014F188, D_8014F190, D_8014F198, D_8014F1A0, D_8014F1A8, D_8014F1B0, D_8014F1B8, D_8014F1C0;
void func_800FCEB4(s32);
void func_800FCFA4(u8 *);
s32 func_8012E040(s32);

void func_800F75A8(void) {
    u8 *a1, *a2;
    u32 v1;
    f64 f;
    s32 t;

    if (F(D_8015A6F0, s32, 0x48) == 0x14 && (F(D_8016B8E8, u8, 0xEE) & 2)) {
        func_800FCEB4(0x32);
        return;
    }
    if (D_8016B718[F(D_8016B8E8, s16, 0x9E)] != 0) {
        a1 = D_8015A6F0;
        v1 = F(a1, u16, 0x84);
        if (v1 & 0x2000) {
            a2 = D_80159618;
            if (!(F(a2, u8, 0xEC) & 8) && (!(v1 & 8) || (F(D_8016B8E8, u8, 0xEE) & 4))) {
                if (v1 & 0x400) {
                    func_800FCEB4(0x33);
                    return;
                }
                if (v1 & 0x100) {
                    f = F(a1, f32, 0x68);
                    if (D_8014F178 < f) {
                        func_800FCEB4(0x28);
                        return;
                    }
                    if (D_8014F180 < f) {
                        func_800FCEB4(0x30);
                        return;
                    }
                    if (((v1 & 0x10) && !(F(a2, u16, 0x8A) & 1)) || (!(v1 & 0x10) && (F(a2, u16, 0x8A) & 1))) {
                        func_800FCEB4(0x5E);
                        return;
                    }
                    if ((v1 & 0x4000) == 0) {
                        func_800FCEB4(1);
                        return;
                    }
                    func_800FCEB4(2);
                    return;
                }
            }
        } else if (!(v1 & 8) || (F(D_8016B8E8, u8, 0xEE) & 4)) {
            f = F(a1, f32, 0x68);
            if (D_8014F188 < f) {
                func_800FCEB4(0x28);
                return;
            }
            if (D_8014F190 < f) {
                func_800FCEB4(0x30);
                return;
            }
            func_800FCEB4(0x14);
            return;
        }
    }
    if ((F(D_8016B8E8, u8, 0xEF) & 1) && D_8016B9E0 == 3) {
        f = F(D_8015A6F0, f32, 0x68);
        if (D_8014F198 < f) {
            if (func_8012E040(F(D_8015A6F0, s32, 0x20)) != 0) {
                func_800FCFA4(D_80145734);
                return;
            }
            func_800FCEB4(0x27);
            return;
        }
        if (f < D_8014F1A0) {
            func_800FCFA4(D_8014571C);
            return;
        }
        func_800FCEB4(0x27);
        return;
    }
    if (F(D_8015A6F0, s32, 0x48) == 0x1E) {
        if (func_8012E040(D_80145764[D_8016B93C]) != 0) {
            func_800FCEB4(0x27);
            return;
        }
        func_800FCFA4(D_80145734);
        return;
    }
    if ((F(D_8016B8E8, u8, 0xEE) & 4) && !(F(D_80159618, u8, 0xEC) & 8)) {
        f = F(D_8015A6F0, f32, 0x68);
        if (D_8014F1A8 < f) {
            func_800FCEB4(0x28);
            return;
        }
        if (!(D_8014F1B0 < f)) {
#ifdef TARGET_PC
            /* PC: the N64 reads the 16-bit number at +0x3C and the two bytes behind it as one number. 0x600000 lies
             * in its high half, the number at +0x3C: 0x60 there. */
            if (!(F(SLOT_PTR(u8, F(D_8016B8E8, SLOT_OF(u8), 0x2E4)), u16, 0x3C) & 0x60) && func_8012E040(0x12C) != 0) {
#else
            if (!(F(SLOT_PTR(u8, F(D_8016B8E8, SLOT_OF(u8), 0x2E4)), u32, 0x3C) & 0x600000) && func_8012E040(0x12C) != 0) {
#endif
                func_800FCEB4(0x14);
                return;
            }
            func_800FCEB4(2);
            return;
        }
        func_800FCEB4(0x30);
        return;
    }
    if (F(D_8015A6F0, s16, 0x50) >= 0x5B && F(D_8015A6F0, s16, 0x4C) < 0x28 && func_8012E040(D_8014577C[D_8016B9CE]) != 0) {
        func_800FCEB4(0x31);
        return;
    }
    f = F(D_8015A6F0, f32, 0x68);
    if (D_8014F1B8 < f) {
        if (func_8012E040(F(D_8015A6F0, s32, 0x20)) != 0) func_800FCFA4(D_80145734);
        else func_800FCFA4(D_80145740);
        return;
    }
    if (D_8014F1C0 < f) {
        func_800FCEB4(0x30);
        return;
    }
    if (F(D_80159618, u8, 0xEC) & 8) {
        if (D_80145758[D_8016B93C] < F(D_8015A6F0, s16, 0x50)) {
            func_800FCEB4(9);
            return;
        }
        func_800FCFA4(D_8014571C);
        return;
    }
    t = D_80145770[D_80159980];
    if (D_80145758[D_8016B93C] < F(D_8015A6F0, s16, 0x50)) {
        if (func_8012E040(t) != 0) {
            func_800FCEB4(9);
            return;
        }
        func_800FCEB4(2);
        return;
    }
    if (func_8012E040(t) != 0) func_800FCFA4(D_8014571C);
    else func_800FCFA4(D_80145728);
}
