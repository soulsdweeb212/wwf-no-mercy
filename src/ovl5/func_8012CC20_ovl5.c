#include "common.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x254];
    Vec unk254;
    s32 unk260;
    u8 pad264[0x92];
    s16 unk2F6;
    u8 pad2F8[6];
    s16 unk2FE;
    u8 pad300[0x18];
} Man;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x65A];  /* N64 +0x000 */
    /* N64 +0x423: the N64 view's byte there is the low byte of the s16 at +0x422, which func_801244B0_ovl5 writes
     * (sh) and this file reads at +0x423 (lbu) to pass it on as a u8. The PC view takes the whole s16 at +0x422: the
     * u8 parameters it goes to take its low byte from the number, as the N64 reads it. */
    s16 unk423;
    u8 pad424[0x9C]; /* N64 +0x424 */
    Man *unk4BC;     /* N64 +0x4BC */
} Scene;
_Static_assert(offsetof(Scene, unk423) == OVL5_SCENE_PC_OFFSET(0x422) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x423];
    u8 unk423;
    u8 pad424[0x98];
    Man *unk4BC;
} Scene;
#endif
typedef struct { s32 ofs; u8 b[0x17]; } Out;
typedef struct { s32 unk0, unk4, unk8, unkC; } Ent10;
void func_80011BD8(Out *, s16);
#ifdef TARGET_PC
/* PC: func_8012E5AC_ovl5's definition returns an s16. D_80150774 is +4 of the places D_80150770 (16 bytes each: x, y,
 * z and an angle, func_8012ADBC_ovl5); the N64 writes the word 0 there, the float y 0.0. */
s16 func_8012E5AC_ovl5(u8 index);
typedef struct {
    f32 x;      /* N64 +0x0 */
    f32 y;      /* +0x4 */
    f32 z;      /* +0x8 */
    s32 angle;  /* +0xC */
} Place;
extern Place D_80150770[3];
#else
s32 func_8012E5AC_ovl5(u8);
extern Ent10 D_80150774[];
#endif
extern s16 D_801507A0[];
extern s16 D_80150762[];
#ifdef TARGET_PC
/* PC: the N64 reads D_801479BC + 2 * n for n from 0x14 to 0x2F (lhu), the 28 ids at 0x801479E4; D_801479BC itself is
 * entry 3 of the text table D_801479B0. */
extern u16 D_801479E4[28];
#else
extern u16 D_801479BC[];   /* the 28 entries are at 0x801479E4, first index 0x14 */
#endif

u8 func_8012CC20_ovl5(Scene *arg0, s32 arg1) {
    Out o;
    s32 ret;
    s32 id;

    func_80011BD8(&o, arg0->unk4BC[arg1].unk2FE);
    if (o.b[2] == 2) {
#ifdef TARGET_PC
        /* PC: the place's y, as above. */
        D_80150770[arg1].y = 0.0f;
#else
        D_80150774[arg1].unk0 = 0;
#endif
        D_801507A0[arg1] = 2;
    }
    ret = 1;
    switch (o.b[3]) {
    case 0:
    case 1:
    case 0xD:
    case 0x31:
        if (arg0->unk4BC[arg1].unk254.x >= 260.0f && arg0->unk4BC[arg1].unk254.x <= 270.0f) {
            id = 0x2DE1;
            break;
        }
        id = 0x31C9;
        if (o.b[3] == 1) {
            id = 0x30E7;
        }
        ret = 0;
        break;
    case 2:
        id = 0x2F8B;
        break;
    case 3:
        id = 0x3112;
        break;
    case 4:
        if (arg0->unk4BC[arg1].unk254.x >= 260.0f && arg0->unk4BC[arg1].unk254.x <= 270.0f) {
            id = 0x310E;
            break;
        }
        id = 0x31C9;
        if (o.b[3] == 1) {
            id = 0x30E7;
        }
        ret = 0;
        break;
    case 7:
        id = 0x2F18;
        break;
    case 6:
        id = arg1 + 0x2E85;
        break;
    case 9:
        id = 0x2F3C;
        break;
    case 0xC:
        id = func_8012E5AC_ovl5(arg0->unk423);
        break;
    default:
        if (o.b[3] >= 0x14 && o.b[3] < 0x30) {
#ifdef TARGET_PC
            /* PC: the ids at 0x801479E4, as above. */
            id = D_801479E4[o.b[3] - 0x14];
#else
            id = D_801479BC[o.b[3]];
#endif
        } else {
            id = 0x30E7;
        }
        break;
    }
    arg0->unk4BC[arg1].unk2FE = id;
    D_80150762[arg1] = o.ofs;
    return ret;
}
