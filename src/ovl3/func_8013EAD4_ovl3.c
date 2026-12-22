#include "common.h"

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

extern u16 D_8015A7FA;
extern u8 D_8010555A[];
extern Cur D_801582A0;
u8 *func_8013E47C_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DDB8_ovl3 (it returns a u8) */
s32 func_8013DDB8_ovl3(s32);
#endif
void func_8013E500_ovl3(u8 *);

void func_8013EAD4_ovl3(void) {
    u8 *c;
    s32 n;
    s32 i;
    u8 *buf;

    if (D_8015A7FA == 0) {
        c = func_8013E47C_ovl3();
        if (c != NULL) {
            n = func_8013DDB8_ovl3(D_801582A0.unk8);
            buf = D_8010555A;
            func_8013E500_ovl3(buf);
            buf[D_801582A0.pos] = *c;
            for (i = 0; i < n; i++) {
                if (buf[i] == 0) {
                    break;
                }
            }
            if (D_801582A0.pos < n - 1) {
                D_801582A0.pos++;
            }
        }
    }
}
