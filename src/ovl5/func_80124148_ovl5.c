#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150508 for a variable of its own; overlay 5's is D_80150508_ovl5. Team is port_decls.h's
 * CreateTeam, the rows of D_80150508_ovl5 (unk0 is its id). */
#define D_80150508 D_80150508_ovl5
typedef CreateTeam Team;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s16 count;
    u16 ids[9];
} Team; /* 0x16 bytes */
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0x720]; /* N64 +0x000 */
    s32 unk4DC;     /* N64 +0x4DC */
    s16 unk4E0[1];  /* N64 +0x4E0 */
} Scene;
_Static_assert(offsetof(Scene, unk4DC) == OVL5_SCENE_PC_OFFSET(0x4DC) &&
                   offsetof(Scene, unk4E0) == OVL5_SCENE_PC_OFFSET(0x4E0),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0x4DC];
    s32 unk4DC;
    s16 unk4E0[1];
} Scene;
#endif

s32 func_800D9DE8_ovl1(s32, s32, s16 *);
#ifdef TARGET_PC
/* PC: the definition's u8 flags (it narrows the registers itself on the N64), so that the PC narrows at the call. */
s32 func_801214C8_ovl5(Team *teams, u8 arg1, u8 arg2);
#else
s32 func_801214C8_ovl5(Team *, s32, s32);
#endif
extern s32 D_8016D9D4;
extern s32 D_80150504;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150508 (D_80150508_ovl5) */
extern Team D_80150508[];
#endif

void func_80124148_ovl5(Scene *arg0, s8 *arg1) {
    Team *p;
    s32 i;
    s32 save = D_8016D9D4;

    D_8016D9D4 = 0;
    arg0->unk4DC = func_800D9DE8_ovl1(0, 0, arg0->unk4E0);
    D_80150504 = func_801214C8_ovl5(D_80150508, 0, 0);
    for (i = 0; i < D_80150504; i++) {
        p = &D_80150508[i];
#ifdef TARGET_PC
        /* PC: the team's id, as above (the byte is stored whole either way). */
        *arg1++ = p->id;
#else
        *arg1++ = p->unk0;
#endif
    }
    for (i = D_80150504; i < 12; i++) {
        *arg1++ = -1;
    }
    D_8016D9D4 = save;
}
