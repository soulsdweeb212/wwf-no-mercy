#include "common.h"

typedef struct Info {
    char pad0[0x4C];
    u8 unk4C;
} Info;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 */
Info *func_8000B530();
#endif

/* func_8000BBD0 - name: costumeRecordByte4C(id, costume)
 *
 * Byte +0x4C of the costume record of wrestler id and costume (func_8000B530). func_8000B834 fills it from a
 * built-in table.
 *
 * Worth knowing:
 *   - Its C takes no parameters: id and costume reach func_8000B530 unchanged in a0 and a1.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameters: its caller's a0 and a1 (an id and a costume) reach func_8000B530
 * unchanged (no instruction before the jal writes them). The PC takes them and passes them on. The record is the bytes
 * that func_8000B530 returns, read through Info. */
u8 func_8000BBD0(s32 a, s32 b) {
    Info *info = (Info *)func_8000B530(a, b);

    return info->unk4C;
}
#else
u8 func_8000BBD0(void) {
    return func_8000B530()->unk4C;
}
#endif
