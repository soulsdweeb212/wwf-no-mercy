#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    void *unk4;
} Ent;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80118070_ovl3 and D_80149030, five MenuQuadLists (Ent's view) */
void func_80118070_ovl3(Gfx **, Ent *);
extern Ent D_80149030[];
#endif

void func_80118424_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *dl = *arg0;

    func_80118070_ovl3(&dl, &D_80149030[arg1]);
    *arg0 = dl;
}
