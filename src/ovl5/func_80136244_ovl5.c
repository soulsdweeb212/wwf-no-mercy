#include "common.h"

typedef struct {
    u16 id;
    u16 unk2;
} Pair;

typedef struct {
    Pair e[9];
    u16 n;
    char name[0x12];
} Stable;

extern Stable D_800A9990[12];
extern char *D_80147A48;

char *func_80136244_ovl5(s32 id) {
    s32 i, j;

    if (id > 0xB00) {
        return D_80147A48;
    }
    for (i = 0; i < 12; i++) {
        Stable *s = &D_800A9990[i];

        for (j = 0; j < s->n; j++) {
            if (s->e[j].id == id) {
                return s->name;
            }
        }
    }
    return NULL;
}
