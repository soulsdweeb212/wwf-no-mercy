#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_80007F94 with u8 strings; func_800096D0's definition takes a char string and an s16,
 * which the PC names u8 here so that the text stays one type. */
u8 *func_800096D0(u8 *p, s32 n, s16 flags);
#else
s8 *func_80007F94(s8 *, u8 *);
s8 *func_800096D0(s8 *, s32, s32);
#endif
extern u8 D_80103280[];

/* func_800DD994_ovl1 - name: writeDate(dst, date, pad)
 *
 * Writes the date as text at dst: the year (1950 + (date >> 9) % 100), the text D_80103280, the month (bits 5 to 8),
 * D_80103280 again, and the day (bits 0 to 4), each number in digits (func_800096D0). With pad set, a month or day
 * below 10 gets a space in front.
 *
 * Terms:
 *   date   year << 9 | month << 5 | day, the year counted from 1950.
 */
#ifdef TARGET_PC
/* PC: the text is u8, the type of func_80007F94's strings (s8 on the N64). */
void func_800DD994_ovl1(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    s32 n;

    p = func_80007F94(func_800096D0(arg0, arg1 / 512 % 100 + 0x79E, 0), D_80103280);
    n = arg1 / 32 - arg1 / 512 * 16;
    if (arg2 != 0 && n / 10 == 0) {
        *p++ = ' ';
    }
    p = func_80007F94(func_800096D0(p, n, 0), D_80103280);
    n = arg1 / 32;
    n = arg1 - n * 32;
    if (arg2 != 0 && n / 10 == 0) {
        *p++ = ' ';
    }
    func_800096D0(p, n, 0);
}
#else
void func_800DD994_ovl1(s8 *arg0, s32 arg1, s32 arg2) {
    s8 *p;
    s32 n;

    p = func_80007F94(func_800096D0(arg0, arg1 / 512 % 100 + 0x79E, 0), D_80103280);
    n = arg1 / 32 - arg1 / 512 * 16;
    if (arg2 != 0 && n / 10 == 0) {
        *p++ = ' ';
    }
    p = func_80007F94(func_800096D0(p, n, 0), D_80103280);
    n = arg1 / 32;
    n = arg1 - n * 32;
    if (arg2 != 0 && n / 10 == 0) {
        *p++ = ' ';
    }
    func_800096D0(p, n, 0);
}
#endif
