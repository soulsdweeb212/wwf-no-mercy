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
    u8 pad114[0x380 - 0x114];
    s8 unk380[1];
} Unk800A9478;

#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Unk800A9478 D_800A9478;

void func_8012FCF8_ovl3(void) {
#ifdef TARGET_PC
    /* PC: the N64 uses whatever its caller left in a0 as n, and no caller of this function was found; the PC starts
     * n at 0, the row that -ftrivial-auto-var-init=zero would give it too. */
    s32 n = 0;
#else
    s32 n; /* never set: the ROM reads whatever is in a0 */
#endif
    s32 i;
    s32 j;

    for (i = 0; i < D_800A9478.unk112 - 1; i++) {
        for (j = i + 1; j < D_800A9478.unk112; j++) {
#ifdef TARGET_PC
            /* PC: the rows are D_800A84F8 (see above). */
            Res *p = &D_800A84F8[n];
#else
            Res *p = &D_800A84F0.unk8[n];
#endif

            p->unk6 = i;
            p->unk7 = j;
            p->unk2 = 0;
        }
        D_800A9478.unk380[i] = 0;
    }
}
