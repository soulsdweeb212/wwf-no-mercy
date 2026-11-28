#include "common.h"

typedef struct T { s32 p0; s32 f4; s32 f8; struct T *next; u16 f10; } T;
extern s32 __osDisableInt();
extern void __osRestoreInt(s32);
extern void func_80037800(s32, T *);
extern void func_8003CF44();
extern T *D_800537CC;
extern T *D_800537D0;

void func_8003E470(T *arg0) {
    s32 s1 = __osDisableInt();
    T *a;
    if (arg0 == 0) {
        arg0 = D_800537D0;
    } else if (arg0->f10 != 1) {
        func_80037800(arg0->f8, arg0);
    }
    if (D_800537CC == arg0) {
        D_800537CC = arg0->next;
    } else {
        for (a = D_800537CC; a->f4 != -1; a = a->next) {
            if (a->next == arg0) {
                a->next = arg0->next;
                break;
            }
        }
    }
    if (arg0 == D_800537D0) func_8003CF44();
    __osRestoreInt(s1);
}
