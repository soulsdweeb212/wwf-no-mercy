#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x5A - 0x52];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x74 - 0x64];
    u16 unk74;
    u16 unk76;
    u8 pad78[0x88 - 0x78];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
} Menu;
#endif

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
} Unk800A9478;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Unk800A10E4;

#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
extern Unk800A9478 D_800A9478;
extern Unk800A10E4 D_800A10E4;

s32 func_801311F4_ovl3(s32 arg0) {
    Menu *m = &D_80158F90;
    s32 lo;
    s32 hi;
    s32 c;

    switch (D_800A10E4.unk14) {
    case 2:
        if (arg0 >= 6) {
            lo = 6;
            hi = D_800A9478.unk114 + 6;
            break;
        }
        /* fallthrough */
    case 1:
        lo = 1;
        hi = D_800A9478.unk112 + 1;
        break;
    default:
        hi = D_800A10E4.unk18;
        if (arg0 >= hi + 1) {
            lo = hi + 1;
            c = D_800A10E4.unk1C + 1;
            hi += c;
        } else {
            lo = 1;
            hi++;
        }
        break;
    }
    do {
        arg0++;
        if (arg0 >= hi) {
            arg0 = lo;
        }
    } while (m->unk14[arg0].unk4A & 0xF);
    return arg0;
}
