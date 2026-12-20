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

#ifdef TARGET_PC
/* PC: D_800A1200 is +0xD0 of the first of the four records at D_800A1130 (port_decls.h, WrestlerRecord), the only
 * variable there; the PC reaches the records from their start. */
extern WrestlerRecord D_800A1130[];
#else
extern Unk800A1200 D_800A1200[];
#endif
extern Unk80106128 *D_80106128;

void func_800E5F64_ovl1(s32 arg0, Vec3f *arg1) {
    Vec3f *out = arg1;

    if (arg0 & 4) {
        out->y = D_80106128[arg0 & 3].unk254.y + 140.0f;
        out->x = D_80106128[arg0 & 3].unk254.x;
        out->z = D_80106128[arg0 & 3].unk254.z;
    } else {
#ifdef TARGET_PC
        /* PC: record arg0 of D_800A1130, as above. */
        out->y = D_800A1130[arg0].y + 50.0f;
        out->x = D_800A1130[arg0].x;
        out->z = D_800A1130[arg0].z;
#else
        out->y = D_800A1200[arg0].unk0.y + 50.0f;
        out->x = D_800A1200[arg0].unk0.x;
        out->z = D_800A1200[arg0].unk0.z;
#endif
    }
}
