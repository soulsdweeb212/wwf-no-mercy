#include "common.h"

typedef struct {
    void *parent;
    void *child;
    void *next;
    u8 padC[0x12C];
} Menu;

void func_801067B4_ovl3(void);
void func_800015B4(void *, s32, f32, f32, f32);
void *func_8011388C_ovl3(void *, void *);
void func_80108550_ovl3(void);
extern u8 D_80105900[];
extern void *D_80105904;
extern s16 D_8015563C;
extern Menu D_801583B8[];

void func_80108574_ovl3(void) {
    Menu *p;
    s32 i;

    D_8015563C = 0;
    func_801067B4_ovl3();
    func_800015B4(D_80105900, 0, 0.0f, 0.0f, 0.0f);
    D_80105904 = func_8011388C_ovl3(D_80105900, D_801583B8);
    for (i = 0, p = &D_801583B8[1]; i < 0x2B; i++) {
        D_801583B8[i].parent = D_80105900;
        if (i < 0x2A) {
            D_801583B8[i].next = p;
        }
        p++;
    }
    func_80108550_ovl3();
}
