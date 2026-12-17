#include "common.h"

typedef struct Info {
    char pad0[0x4C];
    u8 unk4C;
} Info;

Info *func_8000B530();

/* func_8000BBD0 - name: costumeRecordByte4C(id, costume)
 *
 * Byte +0x4C of the costume record of wrestler id and costume (func_8000B530). func_8000B834 fills it from a
 * built-in table.
 *
 * Worth knowing:
 *   - Its C takes no parameters: id and costume reach func_8000B530 unchanged in a0 and a1.
 */
u8 func_8000BBD0(void) {
    return func_8000B530()->unk4C;
}
