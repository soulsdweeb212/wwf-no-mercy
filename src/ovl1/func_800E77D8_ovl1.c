#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 and func_80008350 */
void func_800082A8(u16, u8, s32, s32 *);
u16 func_80008350(u8, s32, s32 *);
#endif
#ifdef TARGET_PC
/* PC: D_800F6B6C is byte 4 of D_800F6B68's first 5-byte row, inside that table, the only variable there (docs/port.md,
 * "Names inside other objects"; func_800E76D0_ovl1 reads bytes 0 to 3 of each row). */
extern u8 D_800F6B68[];
#define D_800F6B6C (&D_800F6B68[4])
#else
extern u8 D_800F6B6C[];
#endif

/* func_800E77D8_ovl1 - name: packMoveValues(values, packed, write)
 *
 * Packs (write not 0) or unpacks the 0xB0 16-bit values at values into or from the bit stream packed: each as its low
 * bits, as many as byte 0 of its 5-byte row of D_800F6B6C says, then its top three bits (bits 13 to 15).
 *
 * Worth knowing:
 *   - The values are those of D_8010665C (func_8000ABC8 builds them: a move's number, three flags on top) (inferred).
 */
#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64 (port_decls.h). Each of the 0xB0 values is packed as its
 * low bits (as many as the first byte of its 5-byte row of D_800F6B6C says), then its top three bits. */
void func_800E77D8_ovl1(u16 *values, u8 *packed, s32 write) {
    s32 bitPos;
    u16 *value;
    u8 *row;
    u16 *end;

    value = values;
    row = D_800F6B6C;
    end = values + 0xB0;
    bitPos = 0;
    do {
        if (write != 0) {
            func_800082A8(*value, *row, packed, &bitPos);
        } else {
            *value = func_80008350(*row, packed, &bitPos);
        }
        if (write != 0) {
            func_800082A8(*value >> 13, 3, packed, &bitPos);
        } else {
            *value |= (func_80008350(3, packed, &bitPos) & 7) << 13;
        }
        value++;
        row += 5;
    } while (value < end);
}
#else
void func_800E77D8_ovl1(u16 *arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    u16 *q;
    u8 *p;

    q = arg0;
    p = D_800F6B6C;
    sp10 = 0;
    do {
        if (arg2 != 0) {
            func_800082A8(*q, *p, arg1, &sp10);
        } else {
            *q = func_80008350(*p, arg1, &sp10);
        }
        if (arg2 != 0) {
            func_800082A8(*q >> 13, 3, arg1, &sp10);
        } else {
            *q |= (func_80008350(3, arg1, &sp10) & 7) << 13;
        }
        q++;
        p += 5;
    } while ((s32) q < (s32) (arg0 + 0xB0));
}
#endif
