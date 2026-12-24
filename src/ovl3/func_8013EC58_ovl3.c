#include "common.h"

#ifdef TARGET_PC
/* PC: D_8010555A and D_801582A8 are no variables of their own: D_8010555A is the second of the text entry's two
 * buffers of 0x22 bytes at D_80105538 (func_8013DEE4_ovl3), and D_801582A8 the menus' cursor D_801582A0 from +0x8,
 * whose fields id and pos this file reads. */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
extern u8 D_80150810;
extern struct {
    s32 col; /* N64 +0x0 */
    s32 row; /* +0x4 */
    s32 id;  /* +0x8 */
    s32 pos; /* +0xC */
} D_801582A0;
#define D_801582A8 D_801582A0
/* PC: port_decls.h declares func_8013DDB8_ovl3 (it returns a u8). */
#else
extern u8 D_8010555A[];
extern u8 D_80150810;
extern struct { s32 id; s32 pos; } D_801582A8;
s32 func_8013DDB8_ovl3(s32);
#endif
void func_8013E500_ovl3(u8 *);

/* func_8013EC58_ovl3 - name: insertSpace()
 *
 * On the text entry screen: moves the characters from the cursor (D_801582A8 +4) one place on, within the text's
 * length (func_8013DDB8_ovl3 of the id at D_801582A8), and writes D_80150810 at the cursor (inferred: a space).
 */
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
