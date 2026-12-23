#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
} Part;
#endif

/* Both arms are equal; the test is gone from the code, but it took v0, so which field it read is a guess. */
void func_8012CED4_ovl3(s32 *arg0, Part *arg1) {
    s32 g;

    g = *arg0;
    if (arg1->unk4A & 1) {
        *arg0 = g;
        return;
    }
    *arg0 = g;
}
