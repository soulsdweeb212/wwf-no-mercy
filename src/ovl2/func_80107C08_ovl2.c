#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x30];
} Title;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(u8);
#endif
extern s8 D_80091CB5[];
extern u8 D_80097EB8[];
extern Title D_800A3EB2[];
extern s8 D_800A9578;
extern u16 D_800A9984[];
extern s32 D_800AA084;

/* func_80107C08_ovl2 - name: findTitleHolder(id, costume)
 *
 * Returns which of the four slots (D_80091CB5) holds the wrestler id with costume, or D_800AA084 when the record
 * D_800A3EB2[D_800AA084] names that wrestler in either of its two places; -1 when none does or D_800AA084 is
 * negative (inferred: the holder of the title that the screen shows).
 */
s32 func_80107C08_ovl2(s32 arg0, s32 arg1) {
    s32 found;
    s32 i;

    if (D_800AA084 >= 0) {
        found = 0;
        if (D_800A9578 == 8) {
            for (i = 0; i < 4; i++) {
                if (D_80091CB5[i] >= 0) {
                    found = 1;
                    if (D_800A9984[i] == arg0 && D_80097EB8[i] == arg1) {
                        return D_80091CB5[i];
                    }
                }
            }
        }
        if (found == 0) {
            if ((func_8000AE38(D_800A3EB2[D_800AA084].unk0) == arg0 && D_800A3EB2[D_800AA084].unk2 == arg1) ||
                (func_8000AE38(D_800A3EB2[D_800AA084].unk1) == arg0 && D_800A3EB2[D_800AA084].unk3 == arg1)) {
                return D_800AA084;
            }
        }
    }
    return -1;
}
