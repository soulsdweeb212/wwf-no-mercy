#include "common.h"

typedef struct {
    u32 w0, w1;
} Gfx;

typedef struct {
    s32 unk0;
    void *unk4;
} Ent;

void func_80118070_ovl3(Gfx **, Ent *);
extern Ent D_80149030[];

void func_80118424_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *dl = *arg0;

    func_80118070_ovl3(&dl, &D_80149030[arg1]);
    *arg0 = dl;
}
