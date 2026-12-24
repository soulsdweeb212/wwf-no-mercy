#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150508 for a variable of its own; overlay 5's is D_80150508_ovl5, whose rows are
 * port_decls.h's CreateTeam. port_decls.h declares Stable, the 0x38-byte rows of D_800A9990 (Member is its
 * StableMember, e its members and n its count). */
#define D_80150508 D_80150508_ovl5
typedef StableMember Member;
#else
typedef struct { u16 id; u16 unk2; } Member;
typedef struct { Member e[9]; u16 n; char name[0x12]; } Stable;
typedef struct { s8 id; s8 unk1; s16 count; u16 ids[9]; } Team;
#endif
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x490]; /* N64 +0x000 */
    s32 unk258;     /* N64 +0x258 */
} Scene;
_Static_assert(offsetof(Scene, unk258) == OVL5_SCENE_PC_OFFSET(0x258),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0x258];
    s32 unk258;
} Scene;
#endif

extern Stable D_800A9990[];
extern s32 D_80150500;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150508 (D_80150508_ovl5) */
extern Team D_80150508[];
#endif
extern s32 D_80150614;
extern s32 D_80150618;

#ifdef TARGET_PC
/* PC: the same steps through port_decls.h's Stable, whose fields have other names. */
void func_80120A74_ovl5(Scene *arg0) {
    Member *a = NULL;
    Member *b = NULL;
    Member t = { 0, 0 };
    Stable *tab;
    Stable *tab2;
    s32 i;
    s32 idx;
    u16 n;
    s32 id = arg0->unk258;
    s8 team = D_80150508[D_80150500].id;

    if (id == -1) {
        id = 0;
    }
    id &= 0x7FFF;
    for (i = 0; i < 9; i++) {
        if ((D_800A9990[D_80150614].members + i)->id == D_80150618) {
            a = D_800A9990[D_80150614].members + i;
            break;
        }
    }
    for (i = 0; i < 9; i++) {
        if ((D_800A9990[team].members + i)->id == id) {
            b = D_800A9990[team].members + i;
            break;
        }
    }
    if (a == NULL || b == NULL) {
        return;
    }
    t = *a;
    *a = *b;
    *b = t;
    a = D_800A9990[D_80150614].members;
    b = a;
    n = 0;
    for (i = 0; i < 9; i++) {
        if (b->id != 0) {
            *a = *b;
            n++;
            a++;
        }
        b++;
    }
    tab = D_800A9990;
    tab[D_80150614].count = n;
    a = tab[D_80150614].members;
    for (i = n; i < 9; i++) {
        a[i].id = 0;
        a[i].unk2 = 0;
    }
    a = D_800A9990[team].members;
    b = a;
    n = 0;
    for (i = 0; i < 9; i++) {
        if (b->id != 0) {
            *a = *b;
            n++;
            a++;
        }
        b++;
    }
    idx = team;
    tab2 = D_800A9990;
    tab2[idx].count = n;
    a = tab2[idx].members;
    for (i = n; i < 9; i++) {
        a[i].id = 0;
        a[i].unk2 = 0;
    }
}
#else
void func_80120A74_ovl5(Scene *arg0) {
    Member *a = NULL;
    Member *b = NULL;
    Member t = { 0, 0 };
    Stable *tab;
    Stable *tab2;
    s32 i;
    s32 idx;
    u16 n;
    s32 id = arg0->unk258;
    s8 team = D_80150508[D_80150500].id;

    if (id == -1) {
        id = 0;
    }
    id &= 0x7FFF;
    for (i = 0; i < 9; i++) {
        if ((D_800A9990[D_80150614].e + i)->id == D_80150618) {
            a = D_800A9990[D_80150614].e + i;
            break;
        }
    }
    for (i = 0; i < 9; i++) {
        if ((D_800A9990[team].e + i)->id == id) {
            b = D_800A9990[team].e + i;
            break;
        }
    }
    if (a == NULL || b == NULL) {
        return;
    }
    t = *a;
    *a = *b;
    *b = t;
    a = D_800A9990[D_80150614].e;
    b = a;
    n = 0;
    for (i = 0; i < 9; i++) {
        if (b->id != 0) {
            *a = *b;
            n++;
            a++;
        }
        b++;
    }
    tab = D_800A9990;
    tab[D_80150614].n = n;
    a = tab[D_80150614].e;
    for (i = n; i < 9; i++) {
        a[i].id = 0;
        a[i].unk2 = 0;
    }
    a = D_800A9990[team].e;
    b = a;
    n = 0;
    for (i = 0; i < 9; i++) {
        if (b->id != 0) {
            *a = *b;
            n++;
            a++;
        }
        b++;
    }
    idx = team;
    tab2 = D_800A9990;
    tab2[idx].n = n;
    a = tab2[idx].e;
    for (i = n; i < 9; i++) {
        a[i].id = 0;
        a[i].unk2 = 0;
    }
}
#endif
