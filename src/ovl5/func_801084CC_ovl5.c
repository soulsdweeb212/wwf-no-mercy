#include "common.h"

typedef struct { s32 a, b, c, d; } S80003BD0;

#ifdef TARGET_PC
/* PC: the record is port_decls.h's Ovl5Resource, which also declares D_8014EDD0. */
typedef Ovl5Resource Unk8014EDD0;
#else
typedef struct {
    s16 id;
    s32 unk4;
    u8 data[0x10];
} Unk8014EDD0;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0, func_80003C94 and D_8014EDD0 */
void func_80003BD0(S80003BD0 *, s32);
void func_80003C94(S80003BD0 *, s32, void *);
extern Unk8014EDD0 D_8014EDD0;
#endif

Unk8014EDD0 *func_801084CC_ovl5(s16 arg0) {
    S80003BD0 a;
#ifndef TARGET_PC /* on PC, func_80003C94 returns the descriptor that the N64 caller gives it b for */
    S80003BD0 b;
#endif

    if (D_8014EDD0.id != arg0) {
        func_80003BD0(&a, (u16)arg0);
#ifdef TARGET_PC
        /* PC: func_80003C94 returns the resource's descriptor (port_decls.h), which the N64 writes to b; it is not
         * used. */
        func_80003C94((u16)arg0, D_8014EDD0.data);
#else
        func_80003C94(&b, (u16)arg0, D_8014EDD0.data);
#endif
        D_8014EDD0.id = arg0;
#ifdef TARGET_PC
        /* PC: Ovl5Resource names the word at +4 size. */
        D_8014EDD0.size = a.c;
#else
        D_8014EDD0.unk4 = a.c;
#endif
    }
    return &D_8014EDD0;
}
