#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    char pad0[0x20];
    s32 unk20;
} Move;                                  /* 0x24 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x48];
    s32 unk60;
    char pad64[0x1C];
    u16 unk80;
    u16 unk82;
    char pad84[2];
    u16 unk86;
    u16 unk88;
    char pad8A[0x12];
    u16 unk9C;
    s16 unk9E;
    s16 unkA0;
    char padA2[4];
    s16 unkA6;
    char padA8[0x24];
    s16 unkCC;
    char padCE[0x2E];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x1E4];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                   /* 0x358 */

extern Man D_80159990[4];
extern Vec3 D_8014D1A8[4];
extern s32 D_8014D1D8[4];
extern s32 D_8014D1F8[4];
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_80132700 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
s32 func_80132700(Vec3 *, s32, Vec3 *);
#endif

s32 func_80129B10(Man *own, Man *opp) {
    s32 taken;
    s32 best;
    s32 side;
    s32 i;
    s32 angle;

    if (SLOT_PTR(Move, own->unk310)->unk20 & 0x1000) {
        taken = 0;
        if (own->unkA6 == 0x41CF) {
            own->unk9C |= 0x40;
            own->unkCC = (own->unk60 - 1) & 3;
            opp->unkCC = own->unkCC;
            angle = func_8012EA9C(&own->unk120, &D_8014D1A8[own->unkCC]);
        } else {
            for (i = 0; i < 4; i++) {
                if (i == own->unk9E || i == opp->unk9E) {
                    continue;
                }
                if (D_80159990[i].unkA0 == -1) {
                    continue;
                }
                if (D_80159990[i].unk14 == 0x18) {
                    taken |= 1 << D_80159990[i].unkCC;
                }
                if (!(D_80159990[i].unk82 & 1)) {
                    continue;
                }
                if (D_80159990[i].unk14 == 0xC && (D_80159990[i].unk86 & 8)) {
                    taken |= 1 << D_80159990[i].unkCC;
                }
                if (!(D_80159990[i].unk80 & 0x20)) {
                    continue;
                }
                if (D_80159990[i].unk86 & 0x20) {
                    if (D_80159990[i].unk86 & 8) {
                        taken |= 1 << D_80159990[i].unkCC;
                    }
                }
            }
            best = 0x800;
            for (i = 0; i < 4; i++) {
                angle = func_8012E0DC(func_8012E294(D_8014D1F8[i], own->unk10C));
                if (best >= angle) {
                    best = angle;
                    side = i;
                }
            }
            if (SLOT_PTR(Move, own->unk310)->unk20 & 0x20000) {
                side = (side + 2) & 3;
            }
            if (((taken & 0xFF) >> side) & 1) {
                side = (side + 1) & 3;
                if (((taken & 0xFF) >> side) & 1) {
                    side = (side - 2) & 3;
                    if (((taken & 0xFF) >> side) & 1) {
                        side = (side - 1) & 3;
                    }
                }
            }
            own->unkCC = side;
            opp->unkCC = side;
            angle = func_8012EA9C(&own->unk120, &D_8014D1A8[side]);
            if (SLOT_PTR(Move, own->unk310)->unk20 & 0x20000) {
                angle = func_8012E13C(angle, 0x800);
            }
        }
        return angle;
    }
    side = func_80132700(&own->unkFC, own->unk10C, NULL);
    if (SLOT_PTR(Move, own->unk310)->unk20 & 0x20000) {
        own->unkCC = (side + 2) & 3;
    } else {
        own->unkCC = side;
    }
    return D_8014D1D8[side];
}
