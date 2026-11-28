#include "common.h"

typedef struct {s32 flag; void *f4,*f8,*fC; s32 f10,f14,f18,f1C;} Nw2DmaState;
extern Nw2DmaState D_800537F0;
extern s32 D_8005380C;
extern u8 D_80063A50[];
extern s32 D_8008E748,D_8008F900,D_8008F918;
extern s16 D_8008F930,D_8008F948;
extern s8 D_8008F932,D_8008F94A;
extern s32 D_8008F934,D_8008F94C;
void func_80036B60(void*,void*,s32);
void func_80037520(void*,s32,void*,Nw2DmaState*,void*,s32);
void func_80036F30(s32,void*,s16*);
void func_80037610(s32,s32);
s32 func_800376E0(void*);
s32 __osDisableInt(void);
void __osRestoreInt(s32);
s32 func_800375F0(s32);
void func_80037A50(void); void func_8003E600(void); void func_80038050(void);

void func_80037EB0(s32 arg0) {
 s32 savedPriority; s16 *retraceMsg13,*retraceMsg14;
 if(D_800537F0.flag==0) {
 do {savedPriority=-1;} while(0); func_80037A50(); D_8005380C=0;
 func_80036B60(&D_8008F900,&D_8008F918,5);
 retraceMsg13=&D_8008F930; *retraceMsg13=13; D_8008F932=0; D_8008F934=0;
 retraceMsg14=&D_8008F948; *retraceMsg14=14; D_8008F94A=0; D_8008F94C=0;
 func_80036F30(7,&D_8008F900,retraceMsg13); func_80036F30(3,&D_8008F900,retraceMsg14);
 {s32 r=func_800375F0(0); if(r<arg0) {savedPriority=r; func_80037610(0,arg0);}}
 {s32 mask=__osDisableInt(); D_800537F0.flag=1;
 D_800537F0.f4=&D_8008E748; D_800537F0.f8=&D_8008F900; D_800537F0.fC=&D_8008F900;
 D_800537F0.f10=0; D_800537F0.f14=0; D_800537F0.f18=0;
 func_80037520(&D_8008E748,0,&func_80038050,&D_800537F0,D_80063A50+0x2BEB0,arg0);
 func_8003E600(); func_800376E0(&D_8008E748); __osRestoreInt(mask);}
 if(savedPriority!=-1) func_80037610(0,savedPriority);
 }
}
