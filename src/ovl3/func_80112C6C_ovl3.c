#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80007F94 (with byte pointers) */
char *func_80007F94(char *, char *);
#endif
char *func_800096D0(char *, s32, s32);
char *func_800080B8(char *, s32);
u16 func_80009934(char *, s32, s32);
char *func_800DD7E8_ovl1(char *, s32);

/* func_80112C6C_ovl3 - name: writeStatLine(out, values, withAll)
 *
 * Writes four numbers of values (s16s: [3], [0], [1], [2], or with withAll also [4]) at out as a line: each drawn as
 * digits (func_800096D0), padded in front to its width (func_800080B8 by func_80009934's measure) and followed by its
 * unit, a character code 0xF1AA to 0xF1AD; with withAll, character 0xF1AE comes before the last number, which has no
 * unit. Returns the end of the line.
 *
 * Worth knowing:
 *   - func_80112DD8_ovl3 caches its lines (inferred: a record's values).
 */
char *func_80112C6C_ovl3(char *out, s16 *arg1, s32 arg2) {
    char buf[0x10];
    s32 i;
    s32 end;
    s32 id;
    s32 width;
    s32 value;
    s32 w;

    if (arg2 != 0) {
        i = 0;
        end = 5;
    } else {
        i = 1;
        end = 4;
    }
    for (; i < end; i++) {
        switch (i) {
            case 1:
                value = arg1[0];
                id = 0xF1AB;
                width = 0x14;
                break;
            case 2:
                value = arg1[1];
                id = 0xF1AC;
                width = 0x14;
                break;
            case 3:
                value = arg1[2];
                id = 0xF1AD;
                width = 0x14;
                break;
            case 4:
                out = func_800DD7E8_ovl1(out, 0xF1AE);
                value = arg1[4];
                id = 0;
                width = 0x34;
                break;
            default:
                value = arg1[3];
                id = 0xF1AA;
                width = 0x1E;
                break;
        }
        func_800096D0(buf, value, (id == 0) << 7);
        w = func_80009934(buf, 0, 0x100);
        if (w < width) {
            out = func_800080B8(out, width - w);
        }
#ifdef TARGET_PC
        /* PC: port_decls.h declares func_80007F94 with u8 pointers; this file's texts are char, the same bytes. */
        out = (char *)func_80007F94((u8 *)out, (u8 *)buf);
#else
        out = func_80007F94(out, buf);
#endif
        if (id != 0) {
            out = func_800DD7E8_ovl1(out, id);
        }
    }
    return out;
}
