#include "common.h"

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    s8 n[3];
    u8 a;
} Vtxn;

typedef struct Mesh {
    u8 pad0[4];
    struct Node *owner;
    struct Mesh *next;
    f32 x, y, z;
    u8 pad18[0x2C - 0x18];
    s16 count;
    Vtxn *vtx;
} Mesh;

typedef struct Node {
    u8 pad0[4];
    struct Node *child;
    struct Node *next;
    u8 padC[0x14 - 0xC];
    Mesh *mesh;
    u8 pad18[0x1A - 0x18];
    u8 lit;
    u8 pad1B[0x5C - 0x1B];
    f32 mtx[4][4];
} Node;

void func_80038A60(f32 *, f32 *, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif
extern f64 D_80055810;
extern f32 D_80062B50;
extern f32 D_80062B54;
extern f32 D_80062B58;
extern f32 D_80062B5C;
extern f32 D_80062B60;

void func_80001B10(Node *node) {
    f32 lx, ly, lz;
    f32 ox, oy, oz;
    f32 nx, ny, nz;
    f32 dot;
    f32 c;
    u32 i;
    Mesh *m;
    Vtxn *v;

    for (; node != NULL; node = node->next) {
        m = node->mesh;
        if (m != NULL && node->lit != 0) {
            func_80038B20(node->mtx, m->x, m->y, m->z, &lx, &ly, &lz);
            lx = D_80062B58 - lx;
            ly = D_80062B5C - ly;
            lz = D_80062B60 - lz;
            func_80038A60(&lx, &ly, &lz);
            do {
                func_80038B20(m->owner->mtx, 0.0f, 0.0f, 0.0f, &ox, &oy, &oz);
                for (i = 0, v = m->vtx; i < m->count; i++, v++) {
                    func_80038B20(m->owner->mtx, v->n[0], v->n[1], v->n[2], &nx, &ny, &nz);
                    nx -= ox;
                    ny -= oy;
                    nz -= oz;
                    func_80038A60(&nx, &ny, &nz);
                    dot = lx * nx + ly * ny + lz * nz;
                    c = D_80062B54;
                    if (dot > 0.0f) {
                        c += D_80062B50 * dot;
                        if (c > D_80055810) {
                            c = 255.0f;
                        }
                    }
                    v->a = c;
                }
                m = m->next;
            } while (m != NULL);
        }
        if (node->child != NULL) {
            func_80001B10(node->child);
        }
    }
}
