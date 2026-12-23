#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011C5D4_ovl3's x and y there. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x54];
    s16 unk54;
} Obj;
#endif

void func_800DABC0_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011C5D4_ovl3 and func_8011C8C0_ovl3 */
void func_8011C5D4_ovl3(s32 *, s32, s32, Range *, Range *, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx **, the box and the picture pointers (port_decls.h), where the N64 keeps all three in s32s.
 * The part comes as void *, as port_decls.h declares it. */
void func_8011C8C0_ovl3(Gfx **gfx, void *part, MenuPoint *box, MenuPicture *picture) {
    Obj *obj = part;
    Range x;
    Range y;
    Gfx *g;

    g = *gfx;
    func_800DABC0_ovl1(obj->unk54, &x, &y);
    func_8011C5D4_ovl3(&g, box, picture, &x, &y, 2, 0);
    *gfx = g;
}
#else
void func_8011C8C0_ovl3(s32 *arg0, Obj *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    s32 g;

    g = *arg0;
    func_800DABC0_ovl1(arg1->unk54, &x, &y);
    func_8011C5D4_ovl3(&g, arg2, arg3, &x, &y, 2, 0);
    *arg0 = g;
}
#endif
