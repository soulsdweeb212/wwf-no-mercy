#include "common.h"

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
    Res unk8[10];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    s16 unk114;
} Unk800A9478;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
} Unk800A10E4;

#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Unk800A9478 D_800A9478;
extern Unk800A10E4 D_800A10E4;

void func_8013035C_ovl3(void) {
    s32 i;
    Res *p;

    D_800A10E4.unk1C = D_800A9478.unk112;
    D_800A10E4.unk18 = D_800A9478.unk114;
#ifdef TARGET_PC
    /* PC: the rows are D_800A84F8 (see above). */
    p = D_800A84F8;
#else
    p = D_800A84F0.unk8;
#endif
    for (i = 0; i < 10; i++, p++) {
        p->unk2 = 0;
        p->unk6 = -1;
        p->unk7 = -1;
    }
}
