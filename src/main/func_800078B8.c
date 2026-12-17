#include "common.h"

typedef struct Cfg {
    u8 b0;     /* 10 */
    u8 b1;     /* 11 */
    s8 b2;     /* 12 */
    s8 b3;     /* 13 */
    u8 b4;     /* 14 */
    u8 b5;     /* 15 */
    u8 b6;     /* 16 */
    u8 b7;     /* 17 */
    u8 c[12];  /* 18..23 */
    u8 b24;    /* 24 */
    u8 b25;    /* 25 */
    u8 b26;    /* 26 */
    u8 b27;    /* 27 */
    u8 b28;    /* 28 */
    u8 b29;    /* 29 */
    u8 b2A;    /* 2A */
    u8 b2B;
    u16 h2C;   /* 2C */
    u8 b2E;
    u8 b2F;
    u16 h30;   /* 30 */
    u8 d[6];   /* 32..37 */
    u16 h[4];  /* 38..3F */
    u8 e[4];   /* 40..43 */
    u32 btn;   /* 44 */
    u8 pad48[6];
    u8 b4E;    /* 4E */
    u8 pad4F;
} Cfg;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800063BC */
void func_800063BC(Cfg *, s32);
#endif

/* func_800078B8 - name: unpackCreatedSettings(packed, values)
 *
 * Turns a created wrestler's packed settings into 0x37 16-bit values, one after the other at values: clears them,
 * unpacks the record from packed (func_800063BC, which reads it as a bit stream), then sets each value from the
 * record: some from which one of a group of bits of its flag word is set (value 0 from bits 0 and 1, value 1 from bits
 * 3 to 9, value 2 from bits 10 to 12, and so on), the others from its bytes and halfwords (value 3 is a byte less 1).
 *
 * Worth knowing:
 *   - Its one caller is unpackCreated (func_80005EFC). That the values are the create-a-wrestler settings is inferred
 *     (overlay 5 calls func_80005EFC).
 */
#ifdef TARGET_PC
/* PC: arg0 is the address of the packed bytes that func_800063BC unpacks, an s32 on the N64. */
void func_800078B8(u8 *arg0, s16 *out) {
    Cfg cfg;
    s16 i;

    for (i = 0; i < 0x37; i++) out[i] = 0;
    func_800063BC(&cfg, arg0);
    for (i = 0; i < 0x37; i++) {
        switch (i) {
        case 0:
            if (cfg.btn & 1) *out = 0;
            if (cfg.btn & 2) *out = 1;
            break;
        case 1:
            if (cfg.btn & 8) *out = 0;
            if (cfg.btn & 0x20) *out = 1;
            if (cfg.btn & 0x10) *out = 2;
            if (cfg.btn & 0x80) *out = 3;
            if (cfg.btn & 0x200) *out = 4;
            break;
        case 2:
            if (cfg.btn & 0x400) *out = 0;
            if (cfg.btn & 0x800) *out = 1;
            if (cfg.btn & 0x1000) *out = 2;
            break;
        case 3: *out = (s8)cfg.b0 - 1; break;
        case 4: *out = (s8)cfg.b1; break;
        case 5:
            if (cfg.btn & 0x2000) *out = 0;
            else *out = 1;
            break;
        case 6: *out = 0; break;
        case 7: *out = (s8)cfg.b26; break;
        case 8:
            if (cfg.btn & 0xF8000) {
                if (cfg.btn & 0x8000) *out = 1;
                if (cfg.btn & 0x10000) *out = 2;
                if (cfg.btn & 0x20000) *out = 3;
                if (cfg.btn & 0x40000) *out = 4;
                if (cfg.btn & 0x80000) *out = 5;
            } else *out = 0;
            break;
        case 9:
            if (cfg.btn & 0x700000) {
                if (cfg.btn & 0x100000) *out = 0;
                if (cfg.btn & 0x200000) *out = 1;
                if (cfg.btn & 0x400000) *out = 2;
            } else *out = 3;
            break;
        case 10: *out = (s8)cfg.b27; break;
        case 11:
            switch (cfg.b3) {
            case 2: *out = 0; break;
            case 4: *out = 1; break;
            case 6: *out = 2; break;
            }
            break;
        case 12:
            switch (cfg.b2) {
            case 0: *out = 3; break;
            case 1: *out = 0; break;
            case 2: *out = 1; break;
            case 3: *out = 2; break;
            }
            break;
        case 13: *out = (s8)cfg.b5; break;
        case 14: *out = (s8)cfg.b7 - 1; break;
        case 15:
            if (cfg.btn & 0x800000) *out = 0;
            if (cfg.btn & 0x1000000) *out = 1;
            break;
        case 16:
            if (cfg.btn & 0x2000000) *out = 0;
            if (cfg.btn & 0x4000000) *out = 1;
            break;
        case 17: *out = (s8)cfg.b24; break;
        case 18: *out = (s8)cfg.b6; break;
        case 20: *out = (s8)cfg.c[0]; break;
        case 19: *out = (s8)cfg.c[1]; break;
        case 21: *out = (s8)cfg.c[2]; break;
        case 22: *out = (s8)cfg.c[3]; break;
        case 23: *out = (s8)cfg.c[4]; break;
        case 24: *out = (s8)cfg.c[5]; break;
        case 25: *out = (s8)cfg.c[6]; break;
        case 26: *out = (s8)cfg.c[7]; break;
        case 27: *out = (s8)cfg.c[8]; break;
        case 28: *out = (s8)cfg.c[9]; break;
        case 29: *out = (s8)cfg.c[10]; break;
        case 30: *out = (s8)cfg.c[11]; break;
        case 31: *out = cfg.h[0]; break;
        case 32: *out = cfg.h[1]; break;
        case 33: *out = cfg.h[2]; break;
        case 34: *out = cfg.h[3]; break;
        case 35: *out = cfg.e[0]; break;
        case 36: *out = cfg.e[1]; break;
        case 37: *out = cfg.e[2]; break;
        case 38: *out = cfg.e[3]; break;
        case 39:
            if (cfg.btn & 0x8000000) *out = 0;
            else *out = 1;
            break;
        case 40: *out = (s8)cfg.b25; break;
        case 41: *out = cfg.b4E; break;
        case 42: *out = (s8)cfg.b28; break;
        case 43: *out = (s8)cfg.b29; break;
        case 44: *out = (s8)cfg.b2A; break;
        case 45: *out = cfg.h2C; break;
        case 46: *out = (s8)cfg.b2E; break;
        case 47: *out = (s8)cfg.b2F; break;
        case 48: *out = cfg.h30; break;
        case 49: *out = (s8)cfg.d[0]; break;
        case 50: *out = (s8)cfg.d[1]; break;
        case 51: *out = (s8)cfg.d[2]; break;
        case 52: *out = (s8)cfg.d[3]; break;
        case 53: *out = (s8)cfg.d[4]; break;
        case 54: *out = (s8)cfg.d[5]; break;
        }
        out++;
    }
}
#else
void func_800078B8(s32 arg0, s16 *out) {
    Cfg cfg;
    s16 i;

    for (i = 0; i < 0x37; i++) out[i] = 0;
    func_800063BC(&cfg, arg0);
    for (i = 0; i < 0x37; i++) {
        switch (i) {
        case 0:
            if (cfg.btn & 1) *out = 0;
            if (cfg.btn & 2) *out = 1;
            break;
        case 1:
            if (cfg.btn & 8) *out = 0;
            if (cfg.btn & 0x20) *out = 1;
            if (cfg.btn & 0x10) *out = 2;
            if (cfg.btn & 0x80) *out = 3;
            if (cfg.btn & 0x200) *out = 4;
            break;
        case 2:
            if (cfg.btn & 0x400) *out = 0;
            if (cfg.btn & 0x800) *out = 1;
            if (cfg.btn & 0x1000) *out = 2;
            break;
        case 3: *out = (s8)cfg.b0 - 1; break;
        case 4: *out = (s8)cfg.b1; break;
        case 5:
            if (cfg.btn & 0x2000) *out = 0;
            else *out = 1;
            break;
        case 6: *out = 0; break;
        case 7: *out = (s8)cfg.b26; break;
        case 8:
            if (cfg.btn & 0xF8000) {
                if (cfg.btn & 0x8000) *out = 1;
                if (cfg.btn & 0x10000) *out = 2;
                if (cfg.btn & 0x20000) *out = 3;
                if (cfg.btn & 0x40000) *out = 4;
                if (cfg.btn & 0x80000) *out = 5;
            } else *out = 0;
            break;
        case 9:
            if (cfg.btn & 0x700000) {
                if (cfg.btn & 0x100000) *out = 0;
                if (cfg.btn & 0x200000) *out = 1;
                if (cfg.btn & 0x400000) *out = 2;
            } else *out = 3;
            break;
        case 10: *out = (s8)cfg.b27; break;
        case 11:
            switch (cfg.b3) {
            case 2: *out = 0; break;
            case 4: *out = 1; break;
            case 6: *out = 2; break;
            }
            break;
        case 12:
            switch (cfg.b2) {
            case 0: *out = 3; break;
            case 1: *out = 0; break;
            case 2: *out = 1; break;
            case 3: *out = 2; break;
            }
            break;
        case 13: *out = (s8)cfg.b5; break;
        case 14: *out = (s8)cfg.b7 - 1; break;
        case 15:
            if (cfg.btn & 0x800000) *out = 0;
            if (cfg.btn & 0x1000000) *out = 1;
            break;
        case 16:
            if (cfg.btn & 0x2000000) *out = 0;
            if (cfg.btn & 0x4000000) *out = 1;
            break;
        case 17: *out = (s8)cfg.b24; break;
        case 18: *out = (s8)cfg.b6; break;
        case 20: *out = (s8)cfg.c[0]; break;
        case 19: *out = (s8)cfg.c[1]; break;
        case 21: *out = (s8)cfg.c[2]; break;
        case 22: *out = (s8)cfg.c[3]; break;
        case 23: *out = (s8)cfg.c[4]; break;
        case 24: *out = (s8)cfg.c[5]; break;
        case 25: *out = (s8)cfg.c[6]; break;
        case 26: *out = (s8)cfg.c[7]; break;
        case 27: *out = (s8)cfg.c[8]; break;
        case 28: *out = (s8)cfg.c[9]; break;
        case 29: *out = (s8)cfg.c[10]; break;
        case 30: *out = (s8)cfg.c[11]; break;
        case 31: *out = cfg.h[0]; break;
        case 32: *out = cfg.h[1]; break;
        case 33: *out = cfg.h[2]; break;
        case 34: *out = cfg.h[3]; break;
        case 35: *out = cfg.e[0]; break;
        case 36: *out = cfg.e[1]; break;
        case 37: *out = cfg.e[2]; break;
        case 38: *out = cfg.e[3]; break;
        case 39:
            if (cfg.btn & 0x8000000) *out = 0;
            else *out = 1;
            break;
        case 40: *out = (s8)cfg.b25; break;
        case 41: *out = cfg.b4E; break;
        case 42: *out = (s8)cfg.b28; break;
        case 43: *out = (s8)cfg.b29; break;
        case 44: *out = (s8)cfg.b2A; break;
        case 45: *out = cfg.h2C; break;
        case 46: *out = (s8)cfg.b2E; break;
        case 47: *out = (s8)cfg.b2F; break;
        case 48: *out = cfg.h30; break;
        case 49: *out = (s8)cfg.d[0]; break;
        case 50: *out = (s8)cfg.d[1]; break;
        case 51: *out = (s8)cfg.d[2]; break;
        case 52: *out = (s8)cfg.d[3]; break;
        case 53: *out = (s8)cfg.d[4]; break;
        case 54: *out = (s8)cfg.d[5]; break;
        }
        out++;
    }
}
#endif
