#include "common.h"

typedef struct 
{
  u8 p[0x68];
  f32 f68;
  u8 q[0x10];
  f32 f7C;
} A;
typedef struct 
{
  u8 p[0xEE];
  u8 bEE;
} B;
typedef struct 
{
  s16 n;
  u8 pad[10];
} E;
typedef struct 
{
  s16 v;
  s16 w;
} K;
typedef struct 
{
  K x[12];
} R;
extern A *D_8015A6F0;
extern B *D_8016B8E8;
extern E D_801594E0[];
extern R D_8016B658[];
extern char D_8014582C[];
int func_800F9C9C(void);
int func_800FAFDC(int, int *, int *, void *);
void func_800FCEB4(int);
void func_800FD0F0(int, int);
int func_8012DFF4(void);
int func_8012E040(int);
int func_800F9894(int arg0)
{
  int sp10[12];
  int sp40[12];
  int s1;
  int new_var;
  int cnt;
  int i;
  int a1;
  int code;
  if (func_800F9C9C() != 0)
  {
    return 0;
  }
  code = 0x30;
  if (!(D_8015A6F0->f68 > D_8015A6F0->f7C))
  {
    if (D_8016B8E8->bEE & 4)
    {
      s1 = D_801594E0[arg0].n;
    }
    else
    {
      s1 = 0;
      a1 = 0;
      while (a1 < D_801594E0[arg0].n)
      {
        s1 += D_8016B658[arg0].x[a1].v >= 0xEC;
        a1++;
      }

    }
    new_var = 0x17;
    cnt = func_800FAFDC(s1, sp10, sp40, &D_8016B658[arg0]);
    if ((func_8012E040(0x190) != 0) && (cnt != 0))
    {
      int r = func_8012DFF4() % cnt;
      if (s1 > 0)
      {
        a1 = sp10[r];
        i = 0;
        do
        {
          if (a1 == (*((s16 *) (D_8014582C + i))))
          {
            func_800FD0F0(0x6E, *((s16 *) ((D_8014582C + 2) + i)));
            return 1;
          }
          i += 4;
        }
        while (i < (s1 * 4));
      }
    }
    code = new_var;
  }
  func_800FCEB4(code);
  return 1;
}
