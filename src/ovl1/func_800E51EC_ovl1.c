#include "common.h"

typedef struct Obj {
    char pad0[4];
    s32 unk4;
    u16 unk8;
    char unkA[4];
    char unkE[4];
} Obj;

extern s32 D_80104B60[];
extern s32 D_80104BC8;

s32 func_8003A050(s32 *, u16, s32, void *, void *);

/* func_800E51EC_ovl1 - name: pakDeleteFile(file)
 *
 * Deletes the Controller Pak's file that the list entry file describes (osPfsDeleteFile with its company code, game
 * code, name and extension). Returns the libultra result (also in D_80104BC8).
 *
 * Worth knowing:
 *   - The N64 C is void and leaves that result in v0, which func_800E522C_ovl1 reads.
 */
#ifdef TARGET_PC
/* PC: the N64 version is void and leaves osPfsDeleteFile's (func_8003A050's) result in v0 (asm: no instruction
 * writes v0 after the jal); func_800E522C_ovl1 reads it, so the PC version returns it. port_decls.h declares the
 * file's entry void *, because its caller has no view of it. */
s32 func_800E51EC_ovl1(void *file) {
    Obj *obj = file;

    D_80104BC8 = func_8003A050(D_80104B60, obj->unk8, obj->unk4, obj->unkE, obj->unkA);
    return D_80104BC8;
}
#else
void func_800E51EC_ovl1(Obj *obj) {
    D_80104BC8 = func_8003A050(D_80104B60, obj->unk8, obj->unk4, obj->unkE, obj->unkA);
}
#endif
