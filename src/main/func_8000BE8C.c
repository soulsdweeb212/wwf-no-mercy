#include "common.h"

typedef struct N { struct N *next; } N;
extern u8 D_80069798[];
extern u8 *D_80047E90;
extern u8 *D_80047E94;
extern N *D_80047EB4;
u8 *func_8000B530(int);
void bcopy(void *, void *, int);
void func_8000B168(void);
void func_8000B1C4(void);
u8 *func_8000AE38(int);
void func_8000B834(u8 *, int, u8 *);
void func_8000B914(u8 *, u8 *);

u8 *func_8000BBF0(int i);

void func_8000BA58(void);

void func_8000B9B0(void);

int func_8000BE8C(void) {
    int n = 0;
    N *p = D_80047EB4;
    if (p != 0) {
        do {
            p = p->next;
            n++;
        } while (p != 0);
    }
    return n;
}
