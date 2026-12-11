#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the loader's functions */
extern void func_8000062C(void *, void *, int);
extern u32 *func_800007D4(int);
extern void func_8000093C(void *);
#endif
extern char D_16C31D8[];
extern char D_1BD150[];
extern u32 *D_80062C10;
extern u32 *D_80062C14;
/* Builds the resource tables, once at start. The game's data (models, textures, palettes, pictures and more) is
 * 0x4C02 resources, with ids 1 to 0x4C02, stored in the ROM from D_1BD150 on.
 * - D_80062C10 gets the resource table, read from the ROM at D_16C31D8 (0x1300C bytes): one u32 per resource plus one
 *   at the end, each the offset of its resource's data from D_1BD150. Bit 0 set marks a resource that is compressed
 *   (LZSS, func_80003D64); a resource ends where the next one starts.
 * - D_80062C14 gets each resource's size in RAM, one u32 per resource: for a compressed one the unpacked size, the
 *   first word of its data, read from the ROM; for the others the distance to the next resource. */
#ifdef TARGET_PC
/* PC: the same tables and the same heap traffic, with the ROM addresses as numbers (ROM_RES_TABLE and ROM_RES_BASE in
 * port.h). D_80062C10 keeps the table as the ROM has it, big-endian, so its words are read with READ_BE32; the sizes
 * in D_80062C14 are in the PC's byte order. A packed resource starts with its unpacked size, a big-endian word. */
void func_80003AB0(void) {
    u32 *tmp;
    u32 i;
    u32 a;
    u32 b;
    RomAddr start;
    RomAddr end;

    D_80062C10 = func_800007D4(ROM_RES_TABLE_SZ);
    func_8000062C(ROM_RES_TABLE, D_80062C10, ROM_RES_TABLE_SZ);
    D_80062C14 = func_800007D4(RES_COUNT * 4);
    tmp = func_800007D4(4);
    for (i = 0; i < RES_COUNT; i++) {
        a = READ_BE32(&D_80062C10[i]);
        b = READ_BE32(&D_80062C10[i + 1]);
        start = (a & ~1u) + ROM_RES_BASE;
        end = (b & ~1u) + ROM_RES_BASE;
        if (a & 1) {
            func_8000062C(start, tmp, 4);
            D_80062C14[i] = READ_BE32(tmp);
        } else {
            D_80062C14[i] = end - start;
        }
    }
    func_8000093C(tmp);
}
#else
void func_80003AB0(void)
{
  u32 *tmp;
  u32 *p;
  u32 i;
  u32 a;
  u32 b;
  u32 f;
  D_80062C10 = func_800007D4(0x1300C);
  func_8000062C(D_16C31D8, D_80062C10, 0x1300C);
  D_80062C14 = func_800007D4(0x13008);
  tmp = func_800007D4(4);
  p = D_80062C10;
  for (i = 0; i < 0x4C02; i++)
  {
    a = *(p++);
    b = *p;
    f = a;
    a = a & (~1);
    b = b & (~1);
    a = a + ((u32) D_1BD150);
    b = b + ((u32) D_1BD150);
    if (f & 1)
    {
      func_8000062C((void *) a, tmp, 4);
      D_80062C14[i] = *tmp;
    }
    else
    {
      D_80062C14[i] = b - a;
    }
  }
  func_8000093C(tmp);
}
#endif
