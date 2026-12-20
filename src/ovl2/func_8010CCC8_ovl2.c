#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80125CC8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 */
void func_80003C94(s32 *, s32, void *);
#endif
extern s16 D_80106630;
#ifndef TARGET_PC /* on PC, D_80125CC8 is the resource id of row 0 of D_80125CC4 (port_decls.h's TextSheet) */
extern u16 D_80125CC8[];
#endif
extern u16 D_80133CA0[];

/* func_8010CCC8_ovl2 - name: loadTextSheet(sheet)
 *
 * Loads the resource of text sheet number sheet (its id is D_80125CC8[sheet * 3]) into D_80133CA0 and remembers the
 * sheet in D_80106630, which func_8010CC38_ovl2 checks before it hands out a text.
 */
void func_8010CCC8_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0; the PC ignores it.
     * The N64 steps three u16 from D_80125CC8, the resource id of row 0 of D_80125CC4: the PC takes row arg0's
     * resourceId (port_decls.h's TextSheet). */
    func_80003C94(D_80125CC4[arg0].resourceId, D_80133CA0);
#else
    s32 sp10[4];

    func_80003C94(sp10, D_80125CC8[arg0 * 3], D_80133CA0);
#endif
    D_80106630 = arg0;
}
