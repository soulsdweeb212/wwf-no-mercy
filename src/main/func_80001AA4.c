#include "common.h"

/* identical to func_800018C4 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_80001B10(void *);
typedef struct { f32 x, y, z; } Nw2Vec3;
extern f32 D_80062B50, D_80062B54, D_80062B58, D_80062B5C, D_80062B60;

/* Stores the face-shading parameters (diffuse scale, ambient term and light
 * direction vector) into the globals consumed by the shading pass in
 * func_80001B10, then runs that pass over the node tree. */
void func_80001AA4(void *node, f32 *lightDir, u8 scale, u8 ambient) {
    Nw2Vec3 *dir = (Nw2Vec3 *)lightDir;
    f32 x = dir->x, y = dir->y, z = dir->z;
    D_80062B50 = scale;
    D_80062B54 = ambient;
    D_80062B58 = x;
    D_80062B5C = y;
    D_80062B60 = z;
    func_80001B10(node);
}
