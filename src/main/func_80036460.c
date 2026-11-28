#include "common.h"

/* identical to sinf in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern f64 D_800563B8, D_800563C0, D_800563C8, D_800563D0, D_800563D8, D_800563E0, D_800563E8, D_800563F8, D_80056400;
extern f32 D_800563F0, D_80056470;
/* f32 func_80036460(f32 x): fdlibm-style sine on the raw float bits.
 * xpt = biased exponent field (bits 22..30).
 *   < 255 : |x| finite; for tiny |x| (==230..254) return x, else polynomial.
 *   < 310 : large |x| -> Cody-Waite argument reduction by n*(pi/2).
 *   else  : NaN -> D_80056470, otherwise the pole value D_800563F0. */
f32 func_80036460(f32 x) {
 double dx, xsq, poly, dn, result;
 int n, ix, xpt;
 ix=*(int *)&x;
 xpt=ix>>22;
 xpt &=0x1ff;
 if(xpt<255) {
 dx=x;
 if(xpt>=230) {
 xsq=dx*dx;
 poly=(((D_800563D0*xsq+D_800563C8)*xsq+D_800563C0)*xsq+D_800563B8);
 result=dx+((dx*xsq)*poly);
 return result;
 }
 return x;
 }
 if(xpt<310) {
 dx=x;
 dn=dx*D_800563D8;
 if(0<=dn) n=dn+D_800563F8; else n=dn-D_80056400;
 dn=n;
 dx-=dn*D_800563E0;
 dx-=dn*D_800563E8;
 xsq=dx*dx;
 poly=(((D_800563D0*xsq+D_800563C8)*xsq+D_800563C0)*xsq+D_800563B8);
 result=dx+((dx*xsq)*poly);
 if((n&1)==0) return result; else return -(float)result;
 }
 if(x!=x) return D_80056470;
 return D_800563F0;
}
