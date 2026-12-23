#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    s16 unk50;
    u8 pad52[0x56 - 0x52];
    u8 unk56;
    u8 pad57[0x5A - 0x57];
    u16 unk5A;
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0x88 - 0x7C];
} Part;
#endif

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x112 - 0x108];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x128 - 0x11A];
    Slot unk128[0x32];
} Unk800A9478;

extern Unk800A9478 D_800A9478;

#ifdef TARGET_PC
/* PC: D_80106640 is a field of port_decls.h's PadRecord D_80106638 (names inside other objects). */
#define D_80106640 D_80106638.unk8
#else
extern u16 D_80106640;
#endif
extern s16 D_800457A4;
extern s32 D_8015B9E0;
void func_8010B5D4_ovl3(s32, s32);
s32 func_801326E0_ovl3(s32);

s32 func_801310C8_ovl3(Part *arg0) {
    s32 r = -1;

    if (D_80106640 & 0x202) {
        arg0->unk4C--;
        r = 0xA;
    } else if (D_80106640 & 0x101) {
        arg0->unk4C++;
        r = 0xA;
    } else if (D_80106640 & 8) {
        func_8010B5D4_ovl3(D_800457A4, 0);
        r = func_801326E0_ovl3(0x648);
    } else if (D_80106640 & 4) {
        func_8010B5D4_ovl3(D_800457A4, 0);
        r = func_801326E0_ovl3(0x649);
    }
    if (r >= 0) {
        D_8015B9E0 = 0x404;
        if (D_800A9478.unk104 & 2) {
            if (arg0->unk4C < 2) {
                arg0->unk4C = 4;
            }
            if (arg0->unk4C >= 5) {
                arg0->unk4C = 2;
            }
        } else {
            if (arg0->unk4C < 0) {
                arg0->unk4C = 1;
            }
            if (arg0->unk4C >= 2) {
                arg0->unk4C = 0;
            }
        }
    }
    return r;
}
