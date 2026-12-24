#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

#ifdef TARGET_PC
/* PC: D_8015A7FA is no variable of its own: it is +0xA of screen 30 of D_80158360. */
#define D_8015A7FA (D_80158360[30].unkA)
/* PC: D_8010555A is no variable of its own: it is the second of the text entry's two buffers of 0x22 bytes at
 * D_80105538 (func_8013DEE4_ovl3). */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
#else
extern u16 D_8015A7FA;
extern u8 D_8010555A[];
#endif
extern Cur D_801582A0;
u8 *func_8013E47C_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013DDB8_ovl3 (it returns a u8) */
s32 func_8013DDB8_ovl3(s32);
#endif
void func_8013E500_ovl3(u8 *);

/* func_8013EAD4_ovl3 - name: typeCharacter()
 *
 * On the text entry screen: when no key is held back (D_8015A7FA 0), takes the character under the cursor of the
 * keyboard (func_8013E47C_ovl3), frees the drawn text (func_8013E500_ovl3) and writes the character at the text's
 * cursor (D_801582A0 +0x0C), which moves on up to the text's length less one (func_8013DDB8_ovl3).
 */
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
