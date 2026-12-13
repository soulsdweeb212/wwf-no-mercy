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
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0. */
    ResDesc desc;
#else
    s32 sp10[4];
    s32 sp20[4];
#endif
    N *n = D_80047EB4;
    N *prev = 0;
    s32 id;
    while (n) {
        if (n->id == arg0) break;
        prev = n;
        n = n->next;
    }
    if (!n) {
#ifdef TARGET_PC
        /* PC: 12 bytes on the N64; its two addresses take 8 bytes each here. */
        n = func_800007D4(sizeof(N));
#else
        n = func_800007D4(12);
#endif
        if (!prev) D_80047EB4 = n;
        else prev->next = n;
        id = arg0;
        n->next = 0;
#ifdef TARGET_PC
        func_80003BD0(&desc, id);
        n->data = func_800007D4(desc.size);
        func_80003C94(id, n->data);
#else
        func_80003BD0(sp10, id);
        n->data = func_800007D4(sp10[2]);
        func_80003C94(sp20, id, n->data);
#endif
        if (D_80047EB0 == 1) {
#ifdef TARGET_PC
            func_8000C674(n->data, (u16)(desc.size / 2));
#else
            func_8000C674(n->data, (u16)(sp10[2] / 2));
#endif
            n->id = arg0;
        } else {
            n->id = arg0;
        }
        n->cnt = 0;
    }
    n->cnt++;
    return n->data;
}
