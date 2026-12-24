#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 */
u8 *func_800DD740_ovl1(s32);
#endif
extern S800AA050 D_800AA050;
extern u16 D_80148B94[];
extern u16 D_80148BB8[];
extern u16 D_80148BC8[];

/* func_80113314_ovl3 - name: titleText(code)
 *
 * A character text picked by code's bits 8 to 11: 0x200 the entry of D_80148BC8, 0x400 that of D_80148BB8, both for
 * D_800AA050 +0x34; any other the entry of D_80148B94 for code itself.
 */
u8 *func_80113314_ovl3(s32 arg0) {
    switch (arg0 & 0xF00) {
    case 0x200:
        return func_800DD740_ovl1(D_80148BC8[D_800AA050.unk34]);
    case 0x400:
        return func_800DD740_ovl1(D_80148BB8[D_800AA050.unk34]);
    default:
        return func_800DD740_ovl1(D_80148B94[arg0]);
    }
}
