#include "common.h"

typedef struct {
    char pad0[0x26];
    u16 unk26;
    u16 unk28;
} S348;
typedef struct {
    char pad0[0x38];
    s32 unk38;
} S2E4;
typedef struct {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x3C];
    s32 unk64;
    char pad68[0x64];
    s16 unkCC;
    char padCE[0x216];
    SLOT_OF(S2E4) unk2E4;
    char pad2E8[0x20];
    s16 unk308;
    char pad30A[0x3E];
    SLOT_OF(S348) unk348;
} S0;
typedef struct {
    char pad0[0x80];
    u16 unk80;
    u16 unk82;
} S3;
typedef struct {
    char pad0[0x20];
    u16 unk20;
    u16 unk22;
    char pad24[8];
    SLOT_OF(S0) unk2C;
    SLOT_OF(S3) unk30;
} Arg0;
extern s32 D_800A9950;
extern f64 D_80151CD0;
void func_80141880(S0 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(S0 *, s32);
#endif
void func_8012EAC4(s32, f32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF14 */
f32 func_8012EF14(void *, f32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132F90 */
s32 func_80132F90(u16);
#endif
s32 func_80137D90(S0 *);
s32 func_8013B884(S0 *, S3 *);

s32 func_8013D630(Arg0 *arg0) {
    f32 sp10[4];
    S0 *s0;
    S3 *s3;
    s32 s2;

    s0 = SLOT_PTR(S0, arg0->unk2C);
    s3 = SLOT_PTR(S3, arg0->unk30);
    if (!(arg0->unk22 & 0x8000)) {
        return 0;
    }
    if (!(D_800A9950 & 0x400)) {
        if (s3->unk82 & 0x44) {
            S348 *p = SLOT_PTR(S348, s0->unk348);
            u16 flags = p->unk26;
            if (flags & 2) {
                func_80141880(s0, 0);
                func_800EB6D4(s0, 0x72);
                return 1;
            }
            if ((SLOT_PTR(S2E4, s0->unk2E4)->unk38 & 0x8000) && (flags & 4) && (p->unk28 & 4)) {
                s32 mask = arg0->unk20 & 0xF00;
                if (flags & mask) {
                    func_800EB6D4(s0, 0x75);
                    return 1;
                }
            }
        }
        if (s3->unk82 & 4) {
            S348 *p = SLOT_PTR(S348, s0->unk348);
            u16 flags = p->unk26;
            if ((flags & 0x10E0) && (p->unk28 & 4)) {
                s32 mask = arg0->unk20 & 0xF00;
                if (flags & mask) {
                    func_8012EAC4(s0->unk24, 1.0f, sp10);
                    if (func_8012EF14((char *)SLOT_PTR(S348, s0->unk348) + 0x18, sp10) < D_80151CD0) {
                        func_800EB6D4(s0, 0xC0);
                        return 1;
                    }
                }
            }
        }
    }
    s2 = func_8013B884(s0, s3);
    if (s2 != 0) {
        S348 *p = SLOT_PTR(S348, s0->unk348);
        u16 flags = p->unk26;
        if ((flags & 4) && (p->unk28 & 8)) {
            s32 mask = arg0->unk20 & 0xF00;
            if ((flags & mask) && (s3->unk82 & 1) && func_80137D90(s0) != 0) {
                s0->unk308 = s2;
                func_800EB6D4(s0, 0x77);
                return 1;
            }
        }
    }
    if (SLOT_PTR(S2E4, s0->unk2E4)->unk38 & 0x2000) {
        u16 flags = SLOT_PTR(S348, s0->unk348)->unk26;
        if (flags & 2) {
            u16 x = arg0->unk20;
            s32 mask = x & 0xF00;
            if ((flags & mask) && func_80132F90(x) == -1 && (s3->unk82 & 1)) {
                if (s3->unk80 & 8) {
                    s0->unkCC = s0->unk64;
                    func_80141880(s0, 0);
                    func_800EB6D4(s0, 0x73);
                    return 1;
                }
            }
        }
    }
    return 0;
}
