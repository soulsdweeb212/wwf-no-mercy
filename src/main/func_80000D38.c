#include "common.h"

extern u16 D_8005D8D4;
s32 func_8002E980(s32);
void func_80036E00(s32, void *, s32);
typedef struct N { struct N *next; s32 v; } N;
typedef struct { char pad[0x260]; N *head; } H;
void func_80000D38(H *arg0, N *arg1, s32 arg2) {
    s32 prev = func_8002E980(1);
    arg1->v = arg2;
    arg1->next = arg0->head;
    arg0->head = arg1;
    if (D_8005D8D4 != 0) {
        func_80036E00(arg2, (char *)arg0 + 0x20, 0);
    }
    func_8002E980(prev);
}
