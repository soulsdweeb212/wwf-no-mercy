#include "common.h"

s32 func_8000B530();

/* func_8000A8E0 - name: costumeRecordText3(id, costume)
 *
 * The address 0x20 bytes into the costume record of wrestler id and costume (func_8000B530): inferred, its third
 * text (after texts of 0x15 and 0xB bytes; func_800E28C8_ovl1 unpacks three texts of 20, 10 and 16 characters).
 *
 * Worth knowing:
 *   - Its C takes no parameters and calls func_8000B530 with none: id and costume reach it unchanged in a0 and a1.
 *     func_80107D84_ovl2 draws the result as a text.
 */
s32 func_8000A8E0(void) {
    return func_8000B530() + 0x20;
}
