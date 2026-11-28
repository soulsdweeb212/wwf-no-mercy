#include "common.h"

typedef struct { s32 key; s32 mask; s32 flag; } Ent;
typedef struct { u8 pad[0x38]; s32 w; u16 h; } PlE;
typedef struct { PlE *p; u8 pad[0x354]; } PlS;
extern Ent D_80145870[];
extern PlS D_80159C74[];
extern s32 D_8016B580[];
void func_800FB2A4(s32 arg0) {
    Ent *e = D_80145870;
    s32 i;
    s32 m;
    for (i = 0; i < 15; e++, i++) {
        if (e->key == D_8016B580[arg0]) {
            s32 v;
            if (e->flag == 1) { m = e->mask; v = D_80159C74[arg0].p->h & m; }
            else { m = e->mask; v = D_80159C74[arg0].p->w & m; }
            if (v == 0) D_8016B580[arg0] = 0;
            return;
        }
    }
}
