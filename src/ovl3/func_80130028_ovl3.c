#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Row;

#ifdef TARGET_PC
/* PC: the rows are port_decls.h's SaveEntry (D_800A84F8). */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s8 unk4;
    u8 unk5;
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[16];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Unk800A9478;

#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Unk800A9478 D_800A9478;
Row *func_80130004_ovl3(s32, s32);

void func_80130028_ovl3(void) {
#ifdef TARGET_PC
    /* PC: the rows are D_800A84F8 (see above). */
    Res *p = D_800A84F8;
#else
    Res *p = D_800A84F0.unk8;
#endif
    s32 i;

    for (i = 0; i < D_800A9478.unk112 - 1; i++, p++) {
        p->unk2 = 0;
        p->unk6 = func_80130004_ovl3(D_800A9478.unk112, i)->unk0;
        p->unk7 = func_80130004_ovl3(D_800A9478.unk112, i)->unk1;
    }
    for (; i < 0x10; i++, p++) {
        p->unk2 = 0;
        p->unk6 = p->unk7 = -1;
    }
}
