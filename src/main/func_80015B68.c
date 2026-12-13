#include "common.h"

extern s32 func_80003094();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A900 */
extern s32 func_8000A900(s16, s16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AA24 */
extern s16 func_8000AA24(s16, s16);
#endif
extern s32 func_800148F0(s16, void *, s16);
extern s32 func_80014D7C(s16, s32);
extern s32 func_8001A4A4(s16, s16, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
extern s32 func_8001AC44(s32, void *);
#endif
extern s16 D_80070D12[];
extern s16 D_80076264[];
extern u8 D_8007626C[];
extern s16 D_80076270[];
extern s8 D_80076278[];
extern s8 D_800A8970;

void func_80015B68(void) {
    s32 sp10[16];
    s32 j;

    for (j = 0; j < 4; j++) {
        if (D_80076278[j] >= 0) {
            func_80003094();
            switch (D_80076278[j]) {
            case 0:
                D_80076264[j] = D_80076270[j];
                D_8007626C[j] = D_80070D12[j];
                D_80076278[j] = (u8)D_80076278[j] + 1;
                break;
            case 1:
                if (D_80076270[j] > 0) {
                    func_8001AC44(func_8000A900(D_80076270[j], D_80070D12[j]), sp10);
                    *((u8 *)sp10 + 9) = 0;
                } else {
                    func_8001A4A4(D_80076270[j], D_80070D12[j], sp10, 0);
                    *((u8 *)sp10 + 9) = 0;
                }
                D_800A8970 = 0;
                func_800148F0(j, sp10, func_8000AA24(D_80076270[j], D_80070D12[j]));
                D_80076278[j] = (u8)D_80076278[j] + 1;
                break;
            case 2:
                func_80014D7C(j, 0);
                D_80076278[j] = (u8)D_80076278[j] + 1;
                break;
            case 3:
                func_80014D7C(j, 1);
                D_80076278[j] = (u8)D_80076278[j] + 1;
                break;
            default:
                D_80076278[j] = -1;
                break;
            }
        }
    }
}
