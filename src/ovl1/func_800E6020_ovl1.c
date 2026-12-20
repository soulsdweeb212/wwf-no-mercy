#include "common.h"

typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Ent {
    char pad0[0x54];
    Vec3f unk54;
    char pad60[0xAC4];
} Ent;                                  /* 0xB24 */

#ifdef TARGET_PC
/* PC: D_800A11AC is +0x7C of the first of the four records at D_800A1130 (port_decls.h, WrestlerRecord), the only
 * variable there; the PC reaches the records from their start. */
extern WrestlerRecord D_800A1130[];
#else
extern Ent D_800A11AC[];
#endif

void func_800E5D74_ovl1(Vec3f *, s32);

/* func_800E6020_ovl1 - name: getWrestlerFloorSpot(who, pos, dir)
 *
 * Copies x and z of match wrestler who's position (record who of D_800A1130, +0xD0; the C reaches it as
 * D_800A11AC[who] + 0x54) into pos. For dir > 0 it then sets y by where (x, z) lies (func_800E5D74_ovl1 with 0: 90
 * when x and z are both within 300 of the centre, else 0); for dir < 0 it sets y to 90; for 0 it leaves y as it was.
 *
 * Worth knowing:
 *   - That 90 is the height of the ring's floor is inferred.
 */
#ifdef TARGET_PC
/* PC: record arg0 of D_800A1130 (N64: D_800A11AC[arg0] + 0x54, the same bytes), as above. */
void func_800E6020_ovl1(s32 arg0, Vec3f *pos, s32 dir) {
    WrestlerRecord *wrestler;

    wrestler = &D_800A1130[arg0];
    pos->x = wrestler->x;
    pos->z = wrestler->z;
    if (dir > 0) {
        func_800E5D74_ovl1(pos, 0);
        return;
    }
    if (dir < 0) {
        pos->y = 90.0f;
    }
}
#else
void func_800E6020_ovl1(s32 arg0, Vec3f *pos, s32 dir) {
    Ent *ent;

    ent = &D_800A11AC[arg0];
    pos->x = ent->unk54.x;
    pos->z = ent->unk54.z;
    if (dir > 0) {
        func_800E5D74_ovl1(pos, 0);
        return;
    }
    if (dir < 0) {
        pos->y = 90.0f;
    }
}
#endif
