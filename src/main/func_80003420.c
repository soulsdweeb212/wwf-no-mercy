#include "common.h"

#ifndef TARGET_PC /* on PC, the code uses these ROM addresses as numbers */
extern char D_16F32A0[], D_16F6F10[], D_1855F90[], D_1858030[], D_185EDB0[], D_1965C50[], D_1967410[], D_1969880[];
extern char D_01858030[], D_01967410[], D_016F6F10[], D_0185EDB0[], D_01969880[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares these five as pointers */
extern int D_80062BF0, D_80062BF4, D_80062BF8, D_80062BFC, D_80062C00;
#endif
extern char D_800BD960[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80000620, func_8000062C and func_800007D4 */
extern int func_80000620();
extern void func_8000062C();
extern int func_800007D4();
#endif
extern void func_80003944();
extern void func_80003A38();
#ifndef TARGET_PC /* on PC, declared below, with the types of their definitions */
extern void func_80026F60();
extern void func_80027AD8();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80027CA0 and func_80027D50 */
extern void func_80027CA0();
extern void func_80027D50();
#endif

#ifdef TARGET_PC
/* PC: the same five loads and calls. The ROM addresses are numbers, where the N64 build has linker symbols (port.h).
 * The configuration is a record of its own, because four of its words are addresses: its fields follow MusConfig in
 * src/main/func_80026F60.c, the function that reads it. */
typedef struct {
    s32 control_flag;
    s32 channels;
    void *sched;
    s32 thread_priority;
    void *heap;
    s32 heap_length;
    void *ptr;
    void *wbk;
    void *default_fxbank;
    s32 fifo_length;
    s32 unk28[8]; /* the N64 words 10 to 17 */
} MusConfig;

void func_80026F60(MusConfig *);
void func_80027AD8(void *, void *);

#define LOAD(dst, start, end) { u32 n = (end) - (start); dst = func_800007D4(n); func_8000062C(start, dst, n); }
#define ROM_PTR(address) ((void *)(uptr)(address))

void func_80003420(void) {
    MusConfig config = {0};

    LOAD(D_80062BF0, 0x016F32A0, 0x016F6F10);
    LOAD(D_80062BF8, 0x01858030, 0x0185EDB0);
    LOAD(D_80062BF4, 0x01855F90, 0x01858030);
    LOAD(D_80062C00, 0x01967410, 0x01969880);
    LOAD(D_80062BFC, 0x01965C50, 0x01967410);
    config.control_flag = 0;
    config.channels = 0x18;
    config.sched = func_80000620();
    config.thread_priority = 0x50;
    config.heap = D_800BD960;
    config.heap_length = 0x1C000;
    config.default_fxbank = D_80062BF4;
    config.ptr = D_80062BF0;
    config.wbk = ROM_PTR(0x016F6F10);
    config.unk28[1] = 0x7080;
    config.unk28[0] = 0x100;
    config.unk28[2] = 0x800;
    config.unk28[3] = 1;
    config.unk28[4] = 0x3C;
    config.unk28[5] = 0x200;
    func_80026F60(&config);
    func_80003944(0x7F);
    func_80003A38(0x7F);
    func_80027AD8(D_80062BF8, ROM_PTR(0x0185EDB0));
    func_80027D50(D_80062BF4, D_80062BF8);
    func_80027CA0(D_80062BFC);
    func_80027AD8(D_80062C00, ROM_PTR(0x01969880));
    func_80027D50(D_80062BFC, D_80062C00);
}
#else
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
#endif
