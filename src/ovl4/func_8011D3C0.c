#include "common.h"

typedef struct {
    char pad[0xEE];
    u8 fEE;
    char padEF[617];
} Ent;
extern Ent D_80159990[];
int func_8011D3C0(int a) {
    int r = D_80159990[a].fEE & 2;
    return r != 0;
}
