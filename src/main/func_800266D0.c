#include "common.h"

typedef struct Bits {
    u8 *buf;
    u8 size;
    u8 bit;
    u16 pos;
} Bits;

void func_800266D0(Bits *bits, u8 *buf, u8 size) {
    bits->buf = buf;
    bits->size = size;
    bits->pos = 0;
    bits->bit = 0;
}
