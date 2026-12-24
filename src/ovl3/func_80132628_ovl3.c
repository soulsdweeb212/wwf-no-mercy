#include "common.h"

typedef struct {
    u8 unk0;
    s8 unk1;
    u8 unk2;
} Out;

extern s8 D_80158298;
#ifdef TARGET_PC
/* PC: D_80158155, D_80158158 and D_80158159 are bytes 1, 4 and 5 of D_80158154 (s8 [6], port_decls.h; names inside another object); this file copies them into bytes. */
#define D_80158155 (D_80158154[1])
#define D_80158158 (D_80158154[4])
#define D_80158159 (D_80158154[5])
#else
extern u8 D_80158155;
extern u8 D_80158158;
extern u8 D_80158159;
#endif
extern Out *D_8015B928;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_80134140_ovl3(s32);
void func_800E43DC_ovl1(s32);

/* func_80132628_ovl3 - name: saveMenuChoices()
 *
 * When D_80158298 is 0 or more and the game mode is 0, 1, 3, 4, 5 or 6: stores the fields record (func_80134140_ovl3),
 * copies D_80158155, D_80158159 and D_80158158 (at least -1) into the record at D_8015B928, and saves word D_80158298
 * of D_801582C8 (saveBlock6BD0Word, func_800E43DC_ovl1).
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
void func_80132628_ovl3(void) {
    if (D_80158298 >= 0) {
        switch (func_801091F0_ovl3()) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            func_80134140_ovl3(1);
            D_8015B928->unk0 = D_80158155;
            D_8015B928->unk2 = D_80158159;
            D_8015B928->unk1 = D_80158158;
            if (D_8015B928->unk1 < -1) {
                D_8015B928->unk1 = -1;
            }
            func_800E43DC_ovl1(D_80158298);
            break;
        }
    }
}
