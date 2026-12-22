#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    u8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x5A - 0x52];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;
#endif

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Entry;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x128 - 0x108];
    Entry unk128[0x32];
} Unk800A9478;

#ifdef TARGET_PC
/* PC: D_80158FA4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158FA4 (D_80158360[10].unk14)
#else
extern Part *D_80158FA4;
#endif
extern Unk800A9478 D_800A9478;

void func_80132430_ovl3(s32 arg0, s32 arg1) {
    Part *p = D_80158FA4;
    s32 i;
    s32 n;

    if (arg0 != 0) {
        arg1 = 1;
    }
    p++;
    for (i = 0; i < 16; i++, p++) {
        if (p->unk60 != 0) {
            n = p->unk60 & 0xF;
            if (arg0 == 0) {
                arg1 = p->unk4C;
                if (arg1 >= 2) {
                    arg1 -= 2;
                }
            }
            if (D_800A9478.unk104 & 2) {
                D_800A9478.unk128[n * 2].unk3 = arg1;
                D_800A9478.unk128[n * 2 + 1].unk3 = arg1;
            } else {
                D_800A9478.unk128[n].unk3 = arg1;
            }
        }
    }
}
