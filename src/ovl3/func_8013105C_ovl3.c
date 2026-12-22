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
    u8 pad0[0x30];
    s32 unk30;
} Unk800A10E4;

#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Unk800A10E4 D_800A10E4;

s32 func_8013105C_ovl3(s32 arg0) {
    s32 n;

    if (arg0 == 0) {
        return -1;
    }
    n = D_800A10E4.unk30;
    do {
        if (arg0 < 0) {
            n--;
            if (n < 0) {
                n = 9;
            }
        } else {
            n++;
            if (n >= 10) {
                n = 0;
            }
        }
#ifdef TARGET_PC
    /* PC: the rows are D_800A84F8 (see above). */
    } while (D_800A84F8[n].unk6 < 0 || D_800A84F8[n].unk7 < 0);
#else
    } while (D_800A84F0.unk8[n].unk6 < 0 || D_800A84F0.unk8[n].unk7 < 0);
#endif
    return n;
}
