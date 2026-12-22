#include "common.h"

extern u8 D_8010555A[];
extern u8 D_80150810;
extern struct { s32 id; s32 pos; } D_801582A8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DDB8_ovl3 (it returns a u8) */
s32 func_8013DDB8_ovl3(s32);
#endif
void func_8013E500_ovl3(u8 *);

void func_8013EC58_ovl3(void) {
    s32 n = func_8013DDB8_ovl3(D_801582A8.id);
    u8 *buf = D_8010555A;
    s32 i;

    func_8013E500_ovl3(buf);
    for (i = n - 1; D_801582A8.pos < i; i--) {
        buf[i] = buf[i - 1];
    }
    buf[i] = D_80150810;
}
