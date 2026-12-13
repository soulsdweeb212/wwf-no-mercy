#include "common.h"

typedef struct Bits {
    u8 *buf;
    u8 size;
    u8 bit;
    u16 pos;
} Bits;

#ifdef TARGET_PC
/* PC: port_decls.h declares the bit cursor void *, because the callers have views of their own. */
void func_800266D0(void *cursor, u8 *buf, u8 size) {
    Bits *bits = cursor;
#else
void func_800266D0(Bits *bits, u8 *buf, u8 size) {
#endif
    bits->buf = buf;
    bits->size = size;
    bits->pos = 0;
    bits->bit = 0;
}
