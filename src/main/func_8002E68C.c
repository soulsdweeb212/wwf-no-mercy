#include "common.h"

typedef struct Synth {
    char pad0[4];
    char unk4[0x10];
    void *unk14;
} Synth;

extern Synth *D_80053414;

void func_80033AFC(void *, void *);
void func_80033B1C(void *);

/* moves every entry of one list to another */
void func_8002E68C(void) {
    void *node;

    node = D_80053414->unk14;
    while (node != NULL) {
        func_80033B1C(node);
        func_80033AFC(node, D_80053414->unk4);
        node = D_80053414->unk14;
    }
}
