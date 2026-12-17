#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
} Src;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} Dst;

#ifdef TARGET_PC
/* PC: func_8010EF5C_ovl2's PC definition returns a PathPoint * (port_decls.h), the same 8 bytes as the view Src. */
s32 func_8010EFC4_ovl2(s32 path, s32 point, Dst *arg2) {
    PathPoint *p = func_8010EF5C_ovl2(path, point);

    arg2->unk0 = p->x;
    arg2->unk8 = p->z;
    if (p->flags & 0x10) {
        arg2->unk4 = -400.0f;
    } else {
        arg2->unk4 = 0.0f;
    }
    arg2->unk10 = p->flags & 0xFC0;
    return (p->flags & 0xF) * 4;
}
#else
Src *func_8010EF5C_ovl2(s32, s32);

/* func_8010EFC4_ovl2 - name: readPathPoint(path, point, out)
 *
 * Writes the point's place into out as floats: x (+0x00) and z (+0x08) from the point's +0x00 and +0x02, y (+0x04)
 * -400 when bit 4 of its flags is set, else 0, and +0x10 the flags' bits 6 to 11. Returns the flags' low four bits
 * times 4.
 */
s32 func_8010EFC4_ovl2(s32 arg0, s32 arg1, Dst *arg2) {
    Src *p = func_8010EF5C_ovl2(arg0, arg1);

    arg2->unk0 = p->unk0;
    arg2->unk8 = p->unk2;
    if (p->unk4 & 0x10) {
        arg2->unk4 = -400.0f;
    } else {
        arg2->unk4 = 0.0f;
    }
    arg2->unk10 = p->unk4 & 0xFC0;
    return (p->unk4 & 0xF) * 4;
}
#endif
