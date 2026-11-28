#include "common.h"

typedef struct 
{
  s32 control_flag;
  s32 channels;
  void *sched;
  s32 thread_priority;
  void *heap;
  s32 heap_length;
  void *ptr;
  void *wbk;
  void *default_fxbank;
  s32 fifo_length;
  s32 pad28[6];
  s32 unk40;
} MusConfig;
typedef struct 
{
  u8 pad0[0xC9];
  u8 unkC9;
  u8 padCA[0x13C - 0xCA];
} MusChannel;
typedef struct 
{
  u8 pad0[0x1C];
} MusVoice;
typedef struct 
{
  s16 priority;
  s16 rate;
  u8 flag;
} MusVoiceCfg;
void func_800271E8(s32, s32);
void func_80027AD8(void *, void *);
void func_80027CA0(void *);
void func_80027E54(s32);
void func_80029470(MusChannel *);
void func_8002B2D0(void *);
void func_8002B480(MusConfig *, s32, s32);
void func_8002B740(void *, s32);
void *func_8002B78C(s32);
void func_8002B7BC(void);
void func_8002DCB0(void *);
void func_8002DD00(MusVoice *, MusVoiceCfg *);
void func_80027FD0(void);
extern s32 D_80000300;
extern s32 D_8008D270;
extern s32 *D_8008D274;
extern void (*D_8008D278)(void);
extern s32 D_8008D284;
extern MusVoice *D_8008D288;
extern MusChannel *D_8008D28C;
extern void *D_8008D290;
extern volatile s32 D_8008D294;
extern s32 D_8008D298;
extern s32 D_8008D2A0;
extern s32 D_8008D2A4;
extern s32 D_8008D2A8;
extern s32 D_8008D2AC;
extern s32 D_8008D2B4;
extern s32 D_8008D2B8;
extern s32 D_8008D2BC;
extern s32 D_8008D2C0;
extern s32 D_8009FDE4;
extern s32 D_800A8954;
void func_80026F60(MusConfig *config)
{
  MusVoiceCfg vcfg;
  s32 i;
  s32 *p;
  D_8009FDE4 = config->unk40;
  D_800A8954 = config->control_flag;
  D_8008D284 = config->channels + 4;
  if (D_80000300 == 0)
    D_8008D294 = 50;
  else
    D_8008D294 = 60;
  D_8008D298 = 1000000 / D_8008D294;
  func_8002B740(config->heap, config->heap_length);
  func_8002B2D0(config->sched);
  D_8008D288 = func_8002B78C((D_8008D284 - 4) * (sizeof(MusVoice)));
  D_8008D28C = func_8002B78C(D_8008D284 * (sizeof(MusChannel)));
  D_8008D290 = D_8008D28C + 4;
  func_80027E54(config->fifo_length);
  D_8008D2A8 = 0;
  D_8008D2AC = 0;
  if ((config->ptr != NULL) && (config->wbk != NULL))
  {
    func_80027AD8(config->ptr, config->wbk);
  }
  D_8008D2BC = 0;
  D_8008D2B8 = 0;
  if (config->default_fxbank != NULL)
  {
    func_80027CA0(config->default_fxbank);
  }
  D_8008D2C0 = 0;
  D_8008D2B4 = 2;
  func_8002B480(config, D_8008D294, 2);
  func_800271E8(3, 0x7FFF);
  D_8008D2A0 = 1;
  D_8008D2A4 = 0x12345678;
  p = &D_8008D270;
  *p = 0;
  D_8008D278 = func_80027FD0;
  D_8008D274 = p;
  func_8002DCB0(p);
  for (i = 0; i < D_8008D284; i++)
  {
    D_8008D28C[i].unkC9 = 0;
    func_80029470(&D_8008D28C[i]);
    vcfg.flag = 0;
    vcfg.priority = config->thread_priority;
    vcfg.rate = 0;
    if (i >= 4)
    {
      func_8002DD00(&D_8008D288[i - 4], &vcfg);
    }
  }

  func_8002B7BC();
}
