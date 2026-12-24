#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Rect;

extern Rect D_8014E224[];

#ifdef TARGET_PC
/* PC: the row comes from menu_box_row(), which also gives the rows past the table's 55 that the N64 reads. The
 * Instructions window (Z on the main menu) asks for row 0xFF: its entry +0x62 is 0xFFFF there on the N64 too (seen in
 * Project64's memory), so the N64 draws its frame from the 8 bytes 0x640 past the table's end (0x8014EA1C). */
#define MENU_BOX_ROWS 55       /* D_8014E224's rows: 0x1B8 bytes */
#define MENU_BOX_ROM_ROWS 108  /* from this row on the N64 reads rom_8014E584_ovl3 and the data behind it, read-only
                                * data that no game file names (no store reaches it), so the ROM holds its bytes */
#define MENU_BOX_N64 0x8014E224u /* D_8014E224's N64 address */
#define OVL3_VRAM 0x80106760u    /* where the N64 loads overlay 3 (splat.yaml) */
#define OVL3_ROM 0xAE390u        /* where overlay 3 starts in the ROM */

void menu_box_row(u8 row, s16 box[4]) {
    u8 bytes[8];
    s32 k;

    if (row < MENU_BOX_ROWS) {
        box[0] = D_8014E224[row].unk0;
        box[1] = D_8014E224[row].unk2;
        box[2] = D_8014E224[row].unk4;
        box[3] = D_8014E224[row].unk6;
        return;
    }
    if (row < MENU_BOX_ROM_ROWS) {
        port_fatal("menu_box_row: row %d of D_8014E224 lies in overlay 3's variables behind the table", row);
    }
    port_rom_read(bytes, OVL3_ROM + (MENU_BOX_N64 + row * 8u - OVL3_VRAM), sizeof(bytes));
    for (k = 0; k < 4; k++) {
        box[k] = (s16)READ_BE16(bytes + k * 2);
    }
}

void func_8011E804_ovl3(u8 arg0, s32 *arg1) {
    s16 box[4];

    menu_box_row(arg0, box);
    arg1[0] = box[0];
    arg1[1] = box[1];
    arg1[2] = box[2];
    arg1[3] = box[3];
}
#else
void func_8011E804_ovl3(u8 arg0, s32 *arg1) {
    Rect *r = &D_8014E224[arg0];

    arg1[0] = r->unk0;
    arg1[1] = r->unk2;
    arg1[2] = r->unk4;
    arg1[3] = r->unk6;
}
#endif
