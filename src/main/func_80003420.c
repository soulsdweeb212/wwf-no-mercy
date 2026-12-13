#include "common.h"

extern char D_16F32A0[], D_16F6F10[], D_1855F90[], D_1858030[], D_185EDB0[], D_1965C50[], D_1967410[], D_1969880[];
extern char D_01858030[], D_01967410[], D_016F6F10[], D_0185EDB0[], D_01969880[];
extern int D_80062BF0, D_80062BF4, D_80062BF8, D_80062BFC, D_80062C00;
extern char D_800BD960[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000620, func_8000062C and func_800007D4 */
extern int func_80000620();
extern void func_8000062C();
extern int func_800007D4();
#endif
extern void func_80003944();
extern void func_80003A38();
extern void func_80026F60();
extern void func_80027AD8();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80027CA0 and func_80027D50 */
extern void func_80027CA0();
extern void func_80027D50();
#endif

#define LOAD(dst, start, end) { char *e = end; char *s = start; int n = e - s; dst = func_800007D4(n); func_8000062C(s, dst, n); }

void func_80003420(void) {
    int sp[18];
    LOAD(D_80062BF0, D_16F32A0, D_16F6F10);
    LOAD(D_80062BF8, D_1858030, D_185EDB0);
    LOAD(D_80062BF4, D_1855F90, D_01858030);
    LOAD(D_80062C00, D_1967410, D_1969880);
    LOAD(D_80062BFC, D_1965C50, D_01967410);
    sp[0] = 0;
    sp[1] = 0x18;
    sp[2] = func_80000620();
    sp[3] = 0x50;
    sp[4] = (int)D_800BD960;
    sp[5] = 0x1C000;
    sp[8] = D_80062BF4;
    sp[6] = D_80062BF0;
    sp[7] = (int)D_016F6F10;
    sp[11] = 0x7080;
    sp[10] = 0x100;
    sp[12] = 0x800;
    sp[13] = 1;
    sp[14] = 0x3C;
    sp[15] = 0x200;
    func_80026F60(sp);
    func_80003944(0x7F);
    func_80003A38(0x7F);
    func_80027AD8(D_80062BF8, D_0185EDB0);
    func_80027D50(D_80062BF4, D_80062BF8);
    func_80027CA0(D_80062BFC);
    func_80027AD8(D_80062C00, D_01969880);
    func_80027D50(D_80062BFC, D_80062C00);
}
