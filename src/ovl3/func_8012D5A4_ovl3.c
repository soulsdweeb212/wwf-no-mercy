#include "common.h"

#ifdef TARGET_PC
/* PC: the seven 0x34-byte groups of D_800A3E48 start at its +0x68 (it has 0x1D8 bytes; this file's N64 view, from
 * +0x9A, would run 0x2E bytes past them); unk9A[i].unk0 is the s16 at +0x32 of group i, at the same address. */
typedef struct {
    u8 pad0[0x32];
    s16 unk0;
} Pak;

typedef struct {
    u8 pad0[0x68];
    Pak unk9A[7];
} Joy;
#else
typedef struct {
    s16 unk0;
    u8 pad2[0x32];
} Pak;

typedef struct {
    u8 pad0[0x9A];
    Pak unk9A[7];
} Joy;
#endif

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

/* func_8012D5A4_ovl3 - name: allPairPicksFilled()
 *
 * Unpacks the 7 groups of pair picks from the save image (func_800E3664_ovl1) and answers 1 when every group's
 * first 16-bit value is set and has bit 1 clear, and the text of wrestler 0xC00 (func_8000A830(0xC00, 0)) is empty;
 * otherwise 0.
 *
 * Worth knowing:
 *   - func_8003D7C0 counts a text's characters (its definition takes s8 *).
 *   - What wrestler 0xC00's text stands for is not known.
 */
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
