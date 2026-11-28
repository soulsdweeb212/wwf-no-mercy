#include "common.h"

/* identical to buildScaledRotationTranslationMatrixFixed in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Build a 4x4 row-major fixed-point-friendly transform: rotate by the Euler
 * angles x/y/z (degrees scaled by D_80053770), scale, then translate; the
 * result is converted through func_80038880 (float -> fixed) into out. */
f32 func_80034EF0(f32); f32 func_80036460(f32); extern f32 D_80053770; void func_80038880(void *,void *);
void func_80035F28(void *out, f32 x, f32 y, f32 z, f32 scale, f32 tx, f32 ty, f32 tz) {
 f32 sx,cx,sy,cy,sz,cz;
 f32 mat[4][4];
 f32 rx=x*D_80053770, ry=y*D_80053770, rz=z*D_80053770;
 sx=func_80036460(rx); cx=func_80034EF0(rx); sy=func_80036460(ry); cy=func_80034EF0(ry); sz=func_80036460(rz); cz=func_80034EF0(rz);
 mat[0][0]=cy*cz*scale; mat[0][1]=cy*sz*scale; mat[0][2]=-sy*scale; mat[0][3]=0.0f;
 mat[1][0]=(sx*sy*cz-cx*sz)*scale; mat[1][1]=(sx*sy*sz+cx*cz)*scale; mat[1][2]=sx*cy*scale; mat[1][3]=0.0f;
 mat[2][0]=(cx*sy*cz+sx*sz)*scale; mat[2][1]=(cx*sy*sz-sx*cz)*scale; mat[2][2]=cx*cy*scale; mat[2][3]=0.0f;
 mat[3][0]=tx; mat[3][1]=ty; mat[3][2]=tz; mat[3][3]=1.0f; func_80038880(mat,out);
}
