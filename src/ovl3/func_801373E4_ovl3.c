#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x30];
} Rec;

typedef struct {
    u8 pad0[0x68];
    Rec unk68[1];
} S800A3E48;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
extern S800A3E48 D_800A3E48;
extern S800AA050 D_800AA050;

/* func_801373E4_ovl3 - name: notInSavedPair(id)
 *
 * 0 when D_800AA050 +0x34 names a group of pair picks and id is one of its two wrestlers (func_8000AE38 of its bytes
 * +2 and +3), else 1.
 */
s32 func_801373E4_ovl3(s32 arg0) {
    Rec *r;

    if (D_800AA050.unk34 >= 0) {
        r = &D_800A3E48.unk68[D_800AA050.unk34];
        if (func_8000AE38(r->unk2) == arg0 || func_8000AE38(r->unk3) == arg0) {
            return 0;
        }
    }
    return 1;
}
