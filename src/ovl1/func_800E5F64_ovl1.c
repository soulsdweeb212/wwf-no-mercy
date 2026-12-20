#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x254];
    Vec3f unk254;
    u8 pad260[0xB8];
} Unk80106128;

typedef struct {
    Vec3f unk0;
    u8 padC[0xB18];
} Unk800A1200;

extern Unk800A1200 D_800A1200[];
extern Unk80106128 *D_80106128;

/* func_800E5F64_ovl1 - name: getWrestlerSpot(who, out)
 *
 * Writes into out a point above a wrestler: for who with bit 2 set, menu wrestler who & 3 (the 0x318-byte records
 * that D_80106128 points to, their position at +0x254) raised by 140; otherwise match wrestler who (the 0xB24-byte
 * records at D_800A1130, their position at +0xD0, which the C names D_800A1200) raised by 50.
 *
 * Worth knowing:
 *   - That the vectors are positions and the point is for a marker above the head is inferred.
 */
void func_800E5F64_ovl1(s32 arg0, Vec3f *arg1) {
    Vec3f *out = arg1;

    if (arg0 & 4) {
        out->y = D_80106128[arg0 & 3].unk254.y + 140.0f;
        out->x = D_80106128[arg0 & 3].unk254.x;
        out->z = D_80106128[arg0 & 3].unk254.z;
    } else {
        out->y = D_800A1200[arg0].unk0.y + 50.0f;
        out->x = D_800A1200[arg0].unk0.x;
        out->z = D_800A1200[arg0].unk0.z;
    }
}
