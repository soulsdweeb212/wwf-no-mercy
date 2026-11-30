#include "common.h"

typedef struct { u16 id; u16 unk2; } Member;
typedef struct { Member e[9]; u16 n; char name[0x12]; } Stable;
typedef struct { s8 id; s8 unk1; s16 count; u16 ids[9]; } Team;
typedef struct {
    s8 pad0[0x258];
    s32 unk258;
} Scene;

extern Stable D_800A9990[];
extern s32 D_80150500;
extern Team D_80150508[];
extern s32 D_80150614;
extern s32 D_80150618;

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
