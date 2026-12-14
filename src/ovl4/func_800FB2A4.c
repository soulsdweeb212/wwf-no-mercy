#include "common.h"

typedef struct { s32 key; s32 mask; s32 flag; } Ent;
typedef struct { u8 pad[0x38]; s32 w; u16 h; } PlE;
typedef struct { SLOT_OF(PlE) p; u8 pad[0x354]; } PlS;
extern Ent D_80145870[];
#ifdef TARGET_PC
/* PC: D_80159C74 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159C74 ((PlS *)(D_80159990 + 0x2E4))
#else
extern PlS D_80159C74[];
#endif
extern s32 D_8016B580[];
void func_800FB2A4(s32 arg0) {
    Ent *e = D_80145870;
    s32 i;
    s32 m;
    for (i = 0; i < 15; e++, i++) {
        if (e->key == D_8016B580[arg0]) {
            s32 v;
            if (e->flag == 1) { m = e->mask; v = SLOT_PTR(PlE, D_80159C74[arg0].p)->h & m; }
            else { m = e->mask; v = SLOT_PTR(PlE, D_80159C74[arg0].p)->w & m; }
            if (v == 0) D_8016B580[arg0] = 0;
            return;
        }
    }
}
