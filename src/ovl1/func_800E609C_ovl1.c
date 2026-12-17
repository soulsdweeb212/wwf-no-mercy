#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4[0xE2];
    u16 unk1C8;
    u8 pad1CA[0x138];
    s16 unk302;
} Ent;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011AC0 */
s16 func_80011AC0(s16);
#endif
extern s16 D_800F6250[];
extern s16 D_800F6260[];
extern s16 D_800F6270[];
extern s16 D_800F6280[];
extern s16 D_800F6290[];
extern s16 D_800F62A0[];
extern s16 D_800F62B0[];
extern u16 D_800F62C0[];

#ifdef TARGET_PC
/* PC: port_decls.h declares the wrestler void *, because the files of four overlays that call this function each
 * have a record type of their own for him. */
s32 func_800E609C_ovl1(void *wrestler, int arg1) {
    Ent *arg0 = wrestler;
    s32 r;

    if (arg1 == -9) {
        return D_800F62C0[func_80011AC0(arg0->unk302)];
    }
    if (arg1 == -8) {
        return arg0->unk1C8 + 1;
    }
    if (arg1 < 0) {
        r = 0x2DDE;
        arg1 = -arg1;
        if (arg1 < 7) {
        if (arg0->unk0 & 0x10) {
            return D_800F6260[arg1];
        }
        if (arg0->unk0 & 0x20) {
            return D_800F6270[arg1];
        }
        if (arg0->unk0 & 0x40) {
            return D_800F6280[arg1];
        }
        if (arg0->unk0 & 0x80) {
            return D_800F6290[arg1];
        }
        if (arg0->unk0 & 0x100) {
            return D_800F62A0[arg1];
        }
        if (arg0->unk0 & 0x200) {
            return D_800F62B0[arg1];
        }
        return D_800F6250[arg1];
        }
        return r;
    }
    if (arg1 < 0x124) {
        arg1 = arg0->unk4[arg1];
        if (arg1 != 0) {
            return arg1;
        }
        return func_800E609C_ovl1(arg0, -1);
    }
    if (arg1 >= 0x2DD9 && arg1 <= 0x4C02) {
        return arg1;
    }
    return 0x2DDE;
}
#else
s32 func_800E609C_ovl1(Ent *arg0, int arg1) {
    s32 r;

    if (arg1 == -9) {
        return D_800F62C0[func_80011AC0(arg0->unk302)];
    }
    if (arg1 == -8) {
        return arg0->unk1C8 + 1;
    }
    if (arg1 < 0) {
        r = 0x2DDE;
        arg1 = -arg1;
        if (arg1 < 7) {
        if (arg0->unk0 & 0x10) {
            return D_800F6260[arg1];
        }
        if (arg0->unk0 & 0x20) {
            return D_800F6270[arg1];
        }
        if (arg0->unk0 & 0x40) {
            return D_800F6280[arg1];
        }
        if (arg0->unk0 & 0x80) {
            return D_800F6290[arg1];
        }
        if (arg0->unk0 & 0x100) {
            return D_800F62A0[arg1];
        }
        if (arg0->unk0 & 0x200) {
            return D_800F62B0[arg1];
        }
        return D_800F6250[arg1];
        }
        return r;
    }
    if (arg1 < 0x124) {
        arg1 = arg0->unk4[arg1];
        if (arg1 != 0) {
            return arg1;
        }
        return func_800E609C_ovl1(arg0, -1);
    }
    if (arg1 >= 0x2DD9 && arg1 <= 0x4C02) {
        return arg1;
    }
    return 0x2DDE;
}
#endif
