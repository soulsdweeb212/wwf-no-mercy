#include "common.h"

typedef struct E34_800105B4 { u8 p[0x34]; } E34;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CAA8 */
void func_8000CAA8(void *);
#endif
void func_80010034(void *);
void func_8000093C(void *);

void func_800105B4(E34 *p, void *a1, s16 n) {
    u32 i = 0;
    s32 pad[2];
    if (n != 0) {
        u32 m = n;
        E34 *q = p;
        do {
            func_8000CAA8(q);
            func_80010034(q);
            i++;
            q++;
        } while (i < m);
    }
    func_8000093C(a1);
}
