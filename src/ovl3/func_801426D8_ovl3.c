#include "common.h"

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Part;
#else
typedef struct Part {
    char pad0[0x61];
    u8 unk61;
    u16 unk62;
    char pad64[0x10];
    char unk74[4];
} Part;
#endif

void func_80141D50_ovl3(s32, s32, void *);

#ifdef TARGET_PC
/* PC: the N64 reads the byte +0x61, the low byte of the u16 at +0x60; the text at +0x74 is MenuEntry's text74 */
void func_801426D8_ovl3(Part *part) {
    u8 kind = part->unk60 & 0xFF;
    func_80141D50_ovl3(kind, part->unk62, part->text74);
}
#else
void func_801426D8_ovl3(Part *part) {
    func_80141D50_ovl3(part->unk61, part->unk62, part->unk74);
}
#endif
