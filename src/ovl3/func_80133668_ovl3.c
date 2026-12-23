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
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Row;

extern Row D_8014FB4C[];
#ifdef TARGET_PC
/* PC: D_80106640 is a field of port_decls.h's PadRecord D_80106638 (names inside other objects). */
#define D_80106640 D_80106638.unk8
#else
extern u16 D_80106640;
#endif
extern s32 D_8015B9E0;

s32 func_80133668_ovl3(Part *arg0) {
    Row *row = &D_8014FB4C[arg0->unk60 & 0xFF];

    if (arg0->unk48 == 0) {
        if (D_80106640 & 0x828) {
            arg0->unk4C--;
            if (arg0->unk4C < 0) {
                arg0->unk4C = row->unk2 - 1;
            }
        } else if (D_80106640 & 0x414) {
            arg0->unk4C++;
            if (arg0->unk4C >= row->unk2) {
                arg0->unk4C = 0;
            }
        } else if (row->unk2 >= 9) {
            if ((D_80106640 & 0x200) && arg0->unk4C >= 8) {
                arg0->unk4C -= 8;
            } else if ((D_80106640 & 0x100) && arg0->unk4C < 8) {
                arg0->unk4C += 8;
                if (arg0->unk4C >= row->unk2) {
                    arg0->unk4C = row->unk2 - 1;
                }
            }
        }
        if (arg0->unk4E != arg0->unk4C) {
            D_8015B9E0 = 0x404;
            arg0->unk4E = arg0->unk4C;
            return -1;
        }
    }
    return 0;
}
