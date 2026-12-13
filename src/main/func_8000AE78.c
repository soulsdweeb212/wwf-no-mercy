#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 */
extern void func_80007F94(s32, u8 *);
#endif
extern u8 *D_80047EA4;
extern u8 D_800477E8[];
extern u8 D_800477E4[];
typedef struct { u16 *p; s32 pad[3]; } E80047124;
extern E80047124 D_80047124[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE78 */
s32 func_8000AE78();
#endif

void func_8000AFD4(s32 a, s32 i);

s32 func_8000AF68(void);

s32 func_8000AF08(void);

s32 func_8000AE78(s32 a) {
    s32 i;
    if ((a & 0xF00) == 0xB00) {
        return a - 0xAAD;
    }
    for (i = 0; i < 0x54; i++) {
        if (*D_80047124[i].p == a) return i;
    }
    return 0;
}
