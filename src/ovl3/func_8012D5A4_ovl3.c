#include "common.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x32];
} Pak;

typedef struct {
    u8 pad0[0x9A];
    Pak unk9A[7];
} Joy;

extern Joy D_800A3E48;

void func_800E3664_ovl1(void);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A830 (it returns the address of a text). func_8003D7C0 counts the characters of
 * a text, as its definition says: s8 *. */
s32 func_8003D7C0(s8 *text);
#else
s32 func_8000A830(s32, s32);
s32 func_8003D7C0(s32);
#endif

s32 func_8012D5A4_ovl3(void) {
    s32 i;

    func_800E3664_ovl1();
    for (i = 0; i < 7; i++) {
        if (D_800A3E48.unk9A[i].unk0 == 0 || (D_800A3E48.unk9A[i].unk0 & 2)) {
            return 0;
        }
    }
#ifdef TARGET_PC
    /* PC: the text's address is a pointer; its characters are bytes, which func_8003D7C0 reads as s8. */
    u8 *text = func_8000A830(0xC00, 0);
    return func_8003D7C0((s8 *)text) == 0;
#else
    return func_8003D7C0(func_8000A830(0xC00, 0)) == 0;
#endif
}
