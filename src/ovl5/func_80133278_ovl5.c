#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 3 uses 0x801507E0 for a variable of its own; overlay 5's is D_801507E0_ovl5. */
#define D_801507E0 D_801507E0_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page List;
#else
typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x18];   /* N64 +0x000 */
    List *unk18;     /* N64 +0x018 */
    u8 pad1C[0x6E8]; /* N64 +0x01C */
    s32 unk4C4;      /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x18];
    List *unk18;
    u8 pad1C[0x4A8];
    s32 unk4C4;
} Scene;
#endif

u8 func_80138EF8_ovl5(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010783C_ovl5 and func_801409D4_ovl5 */
void func_8010783C_ovl5(s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
extern s32 D_801507E0;

void func_80133278_ovl5(Scene *arg0) {
    arg0->unk4C4 = 0x80;
    if (func_80138EF8_ovl5()) {
        func_8010783C_ovl5(0);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 100, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -100, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 4, 0, 0, -100, 0);
        func_801409D4_ovl5(0, 5, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 6, 0, 0x8000, -100, 0);
        func_801409D4_ovl5(0, 7, 0, 0x8000, -100, 0);
        D_801507E0 = 0;
        arg0->unk18 = arg0->unk18->unk4;
    }
}
