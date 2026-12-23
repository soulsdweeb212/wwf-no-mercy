#include "common.h"

typedef struct {
    u8 flags;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x44];
} MoveRec; /* 0x50 bytes */

typedef struct { u8 c[10]; } Grades;
typedef struct { char *s[3]; } Kinds;

extern Grades D_8014CD7C; /* "-GFEDCBAS" */
extern Kinds D_8014CD98; /* "", "Pin", "Submit" */
extern char D_8014CDA4[]; /* "%c" */
extern char D_8014CDA8[]; /* "~" */

void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, void *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: func_80036AD0 (sprintf) takes variable arguments, which a call reaches only through its prototype. */
s32 func_80036AD0(char *buf, char *fmt, ...);
#endif

void func_8012743C_ovl5(MoveRec *arg0, s32 arg1, u8 arg2) {
    Grades grades = D_8014CD7C;
    Kinds kinds = D_8014CD98;
    char buf[0x20];
    s32 x = 0x5A;
    s32 y = 0xAE;
    s32 n;

    if (arg0 != NULL) {
        func_8013AB54_ovl5(1, arg1, x - 0x44, y - 6, 9, 12, arg0->name, 9, -1, -1);
        func_801409D4_ovl5(1, arg1, 0, 0x8005, -20000, 0);
        n = arg0->flags >> 4;
        if (n > 8) {
            n = 8;
        }
        if (n < 0) {
            n = 0;
        }
        func_80036AD0(buf, D_8014CDA4, grades.c[n]);
        func_8013AB54_ovl5(1, arg1 + 1, x - 0x12, y + 0x11, 18, 12, buf, 5, -1, -1);
        func_801409D4_ovl5(1, arg1 + 1, 0, 0x8005, -20000, 0);
        if (arg0->flags & 2) {
            func_8013AB54_ovl5(1, arg1 + 2, x + 0x32, y + 0x11, 14, 14, D_8014CDA8, 5, -1, -1);
            func_801409D4_ovl5(1, arg1 + 2, 0, 0x8005, -20000, 0);
        } else {
            func_801409D4_ovl5(1, arg1 + 2, 0, 0x80, 0, 0);
        }
        if (arg0->flags & 1) {
            func_8013AB54_ovl5(1, arg1 + 3, x - 0x12, y + 0x20, 14, 14, D_8014CDA8, 5, -1, -1);
            func_801409D4_ovl5(1, arg1 + 3, 0, 0x8005, -20000, 0);
        } else {
            func_801409D4_ovl5(1, arg1 + 3, 0, 0x80, 0, 0);
        }
        n = (arg0->flags & 0xC) >> 2;
        if (n == 1 || n == 2) {
            func_8013AB54_ovl5(1, arg1 + 4, x + 0x32, y + 0x20, 10, 10, kinds.s[n], 5, -1, -1);
            func_801409D4_ovl5(1, arg1 + 4, 0, 0x8005, -20000, 0);
        } else {
            func_801409D4_ovl5(1, arg1 + 4, 0, 0x80, 0, 0);
        }
    }
    if (arg2 != 0) {
        func_801409D4_ovl5(1, 8, 2, x + 0x41, y, 0);
        func_801409D4_ovl5(1, 8, 0, 0x8005, -20000, 0);
    } else {
        func_801409D4_ovl5(1, 8, 0, 0x80, 0, 0);
    }
}
