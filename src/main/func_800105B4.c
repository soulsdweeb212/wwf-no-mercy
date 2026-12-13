#include "common.h"

#ifdef TARGET_PC
/* PC: the records are model parts (port.h's ModelPart), 0x34 bytes each on the N64. */
typedef ModelPart E34;
#else
typedef struct E34_800105B4 { u8 p[0x34]; } E34;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CAA8 */
void func_8000CAA8(void *);
#endif
void func_80010034(void *);
void func_8000093C(void *);

#ifdef TARGET_PC
/* PC: port_decls.h declares the record parameters void *, because each file reads the records through views of its
 * own. */
void func_800105B4(void *parts, void *a1, s16 n) {
    E34 *p = parts;
#else
void func_800105B4(E34 *p, void *a1, s16 n) {
#endif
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
