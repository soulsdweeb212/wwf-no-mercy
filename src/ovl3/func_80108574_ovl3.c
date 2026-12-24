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

/* func_80108574_ovl3 - name: buildMenuScene()
 *
 * Builds the menus' scene: sets the menus' records up (func_801067B4_ovl3), makes overlay 1's root node D_80105900 a
 * plain node at (0, 0, 0) (func_800015B4), hangs the backdrop's three nodes under it with the first screen's node
 * after them (func_8011388C_ovl3, which returns the first; it becomes the root's child), and links the 0x2B screens'
 * nodes as siblings under the root, in order. Then clears every screen's +0x6 (func_80108550_ovl3).
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *
 * Worth knowing:
 *   - D_801583B8 is the scene node of screen 0 (+0x58 of D_80158360), so the C steps through the screens' nodes by
 *     the screen's 0x138 bytes. D_80105904 is the root's child (+4 of D_80105900).
 *   - The backdrop is inferred: func_8011388C_ovl3's three nodes draw one quad each.
 */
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
