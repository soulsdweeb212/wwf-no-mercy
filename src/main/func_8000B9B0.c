#include "common.h"

typedef struct N { struct N *next; } N;
extern u8 D_80069798[];
extern u8 *D_80047E90;
extern u8 *D_80047E94;
extern N *D_80047EB4;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B530 */
u8 *func_8000B530(int);
#endif
void bcopy(void *, void *, int);
void func_8000B168(void);
void func_8000B1C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38, func_8000B834 and func_8000B914 */
u8 *func_8000AE38(int);
void func_8000B834(u8 *, int, u8 *);
void func_8000B914(u8 *, u8 *);
#endif

u8 *func_8000BBF0(int i);

void func_8000BA58(void);

void func_8000B9B0(void) {
    u8 *p, *q, *r;
    int i, j;
    func_8000B168();
    p = D_80047E90;
    q = D_80047E94;
    for (i = 0; i < 0x54; i++) {
        r = func_8000AE38(i);
        for (j = 0; j < 4; j++) {
            func_8000B834(r, j, p);
            p += 0x4E;
        }
        func_8000B914(r, q);
        q += 0xD8;
    }
    func_8000B1C4();
}

