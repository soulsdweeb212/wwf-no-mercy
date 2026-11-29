#include "common.h"

typedef struct { u8 p[0xC0]; s16 c0; u8 q[0x2C]; u8 ee; } T;
void func_8011CCF0(T *a, s32 b) {
    switch (b) {
    case 0:
        a->c0 = 0;
        break;
    case 1:
        a->ee &= 0xDF;
        if (--a->c0 < 0) {
            a->c0 = 0;
        } else {
            a->ee |= 0x20;
        }
        break;
    }
}
