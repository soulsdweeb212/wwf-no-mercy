#include "common.h"

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
    u8 unk13;
} Ent;

#ifdef TARGET_PC
/* PC: the bracket's paths and their steps are port_decls.h's MenuBracketPath and MenuBracketStep, with the fields of
 * this file's views. */
typedef MenuBracketStep Pair;
typedef MenuBracketPath Count;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Pair *unkC;
} Count;
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Node;

/* arg2 is unused; n is not set unless arg8 is 1 or 2 */
void func_80147098_ovl3(s32 arg0, s32 arg1, s32 arg2, Ent *arg3, Ent *arg4, Count *arg5, Count *arg6, Node *arg7, s32 arg8, s32 arg9, s32 arg10) {
    s32 n;
    s32 a;
    s32 b;

    if (arg8 == 1) {
        n = arg7[arg9].unk0;
    }
    if (arg8 == 2) {
        n = arg7[arg9].unk4;
    }
    if (arg7[arg9].unkC != -1) {
        if (arg7[arg9].unk10 == 0) {
            arg7[arg7[arg9].unkC].unk0 = n;
        } else {
            arg7[arg7[arg9].unkC].unk4 = n;
        }
    }
    arg7[arg9].unk8 = n;
    if (arg1 >= arg0) {
        if (arg5[n].unk0 != arg5[n].unk8) {
            b = arg5[n].unkC[arg5[n].unk0].unk4;
            a = arg5[n].unkC[arg5[n].unk0].unk0;
            if (arg10 == 0x40) {
                arg3[b].unk12 = 2;
            }
            if (arg10 == 0x20) {
                arg3[a].unk12 = 2;
            }
        }
        if (arg10 == 0x40) {
            arg5[n].unk0++;
        }
    } else if (arg7[arg9].unkC != -1) {
        if (n < arg1) {
            if (arg5[n].unk0 < arg5[n].unk8) {
                b = arg5[n].unkC[arg5[n].unk0].unk4;
                a = arg5[n].unkC[arg5[n].unk0].unk0;
                if (arg10 == 0x40) {
                    arg3[b].unk12 = 2;
                }
                if (arg10 == 0x20) {
                    arg3[a].unk12 = 2;
                }
            }
            if (arg10 == 0x40) {
                arg5[n].unk0++;
            }
        } else {
            n -= arg1;
            if (arg6[n].unk4 < arg6[n].unk8) {
                b = arg6[n].unkC[arg6[n].unk4].unk4;
                a = arg6[n].unkC[arg6[n].unk4].unk0;
                if (arg10 == 0x40) {
                    arg4[b].unk12 = 2;
                }
                if (arg10 == 0x20) {
                    arg4[a].unk12 = 2;
                }
            }
            if (arg10 == 0x40) {
                arg6[n].unk4++;
            }
        }
    }
}
