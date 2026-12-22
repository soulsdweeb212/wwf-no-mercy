#include "common.h"

typedef struct {
    void *parent;
    void *child;
    void *next;
    u8 padC[0x12C];
} Menu;

void func_801067B4_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 and func_8011388C_ovl3 */
void func_800015B4(void *, s32, f32, f32, f32);
void *func_8011388C_ovl3(void *, void *);
#endif
void func_80108550_ovl3(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80105900, overlay 1's root scene node; D_80105904 is its child */
extern u8 D_80105900[];
extern void *D_80105904;
#endif
extern s16 D_8015563C;
extern Menu D_801583B8[];

void func_80108574_ovl3(void) {
    Menu *p;
    s32 i;

    D_8015563C = 0;
    func_801067B4_ovl3();
#ifdef TARGET_PC
    /* PC: D_80105900 is port.h's SceneNode, and D_80105904 its field child. The menus' nodes at D_801583B8 are scene
     * nodes too (one in each 0x138-byte menu record of D_80158360, at +0x58); this file's view names only their first
     * three fields, so the first one is passed as the SceneNode it is (wave C2 gives the menu records their PC type). */
    func_800015B4(&D_80105900, 0, 0.0f, 0.0f, 0.0f);
    D_80105900.child = func_8011388C_ovl3(&D_80105900, (SceneNode *)&D_801583B8[0]);
#else
    func_800015B4(D_80105900, 0, 0.0f, 0.0f, 0.0f);
    D_80105904 = func_8011388C_ovl3(D_80105900, D_801583B8);
#endif
    for (i = 0, p = &D_801583B8[1]; i < 0x2B; i++) {
#ifdef TARGET_PC /* PC: the root node's address, as above */
        D_801583B8[i].parent = &D_80105900;
#else
        D_801583B8[i].parent = D_80105900;
#endif
        if (i < 0x2A) {
            D_801583B8[i].next = p;
        }
        p++;
    }
    func_80108550_ovl3();
}
