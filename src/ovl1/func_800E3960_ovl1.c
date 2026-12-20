#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Unk6F90;

typedef struct {
    u8 pad0[0x6F90];
    Unk6F90 unk6F90;
} Unk800F6134;

extern s32 D_80091C88;
#ifdef TARGET_PC
/* PC: D_80097EC8 is the field at +0x08 of the run record D_80097EC0 (port_decls.h's RunRecord), D_800A957C and
 * D_800A958A the fields at +0x104 and +0x112 of D_800A9478 (port_decls.h's MatchRules) (docs/port.md, "Names inside
 * other objects"). */
extern RunRecord D_80097EC0;
extern MatchRules D_800A9478;
#define D_80097EC8 D_80097EC0.unk8
#define D_800A957C D_800A9478.unk104
#define D_800A958A D_800A9478.unk112
#else
extern s32 D_80097EC8;
extern s32 D_800A957C;
extern s16 D_800A958A;
#endif
extern Unk800F6134 *D_800F6134;

/* func_800E3960_ovl1 - name: loadBlock6F90Head()
 *
 * The first part of loadBlock6F90 (func_800E3DD0_ovl1): unpacks the first four bytes of the block at +0x6F90 of the
 * save image into D_800A957C (the rule flags), D_80097EC8 (-1 for 8 or more), D_80091C88 and D_800A958A (plus 1).
 * Returns the first byte.
 */
u8 func_800E3960_ovl1(void) {
    Unk800F6134 *p = D_800F6134;
    Unk6F90 *q;

    D_800A957C = p->unk6F90.unk0;
    D_80091C88 = p->unk6F90.unk2;
    D_800A958A = p->unk6F90.unk3 + 1;
    q = &p->unk6F90;
    if (p->unk6F90.unk1 >= 8) {
        D_80097EC8 = -1;
    } else {
        D_80097EC8 = p->unk6F90.unk1;
    }
    return q->unk0;
}
