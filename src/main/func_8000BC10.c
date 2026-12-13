#include "common.h"

typedef struct N { struct N *next; void *data; u16 id; u16 cnt; } N;
extern N *D_80047EB4;
extern u16 D_80047EB0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_80003BD0, func_80003C94 and func_8000C674 */
extern void *func_800007D4(s32);
extern void func_80003BD0(void *, s32);
extern void func_80003C94(void *, s32, void *);
extern void func_8000C674(void *, s32);
#endif

void *func_8000BC10(u16 arg0) {
    s32 sp10[4];
    s32 sp20[4];
    N *n = D_80047EB4;
    N *prev = 0;
    s32 id;
    while (n) {
        if (n->id == arg0) break;
        prev = n;
        n = n->next;
    }
    if (!n) {
        n = func_800007D4(12);
        if (!prev) D_80047EB4 = n;
        else prev->next = n;
        id = arg0;
        n->next = 0;
        func_80003BD0(sp10, id);
        n->data = func_800007D4(sp10[2]);
        func_80003C94(sp20, id, n->data);
        if (D_80047EB0 == 1) {
            func_8000C674(n->data, (u16)(sp10[2] / 2));
            n->id = arg0;
        } else {
            n->id = arg0;
        }
        n->cnt = 0;
    }
    n->cnt++;
    return n->data;
}
