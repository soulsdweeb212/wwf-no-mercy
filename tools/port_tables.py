"""What lies behind the addresses in the ROM's data, for tools/port_data.py: one entry for each variable in the main
program's and overlay 4's data that the PC's game files use and that holds addresses (TABLES, DISPLAY_LISTS), and, at the
end, the same for the data that only files beyond the developer match read (BEYOND_MATCH_TABLES, ...). The words are explained in
tools/port_shapes.py. Only shapes stand here: names, sizes and counts, never a value from the ROM.

A count is written as a number where the code's own limit or the next object gives it. AUTO: as many as fit before the
next object, where the lists behind one table have different lengths. ZERO: the list ends with an address or a word that
is 0, which the code looks for."""
from port_shapes import *   # noqa: F401,F403

# ---- The records ----------------------------------------------------------------------------------------------------
IDS = Arr(AUTO, 2)                         # 16-bit numbers
BYTES = Arr(AUTO, 1)
LOOKS = [2, 2, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2]     # func_8000B834's record, 0x14 bytes

# One of the linked records of overlay 4 (func_8012DAF0): four corners, the normal, four numbers and the next record's
# address. The record keeps the N64's layout on the PC, with a handle. The ROM's addresses there are all 0: the game
# links the records when a match starts.
WALL = [Arr(12, 2), Arr(3, 4), 2, 2, 2, 2, H(ANY)]
WALLS = Arr(ZERO, P(WALL))                 # addresses of records
PAIR = [P(WALL), P(WALL)]                  # the first and the last record of a chain
PAIRS = Arr(ZERO, P(PAIR))
AREA = [P(PAIR), Arr(4, P(PAIRS))]

TABLES = {
    # ---- The main program
    # func_8013CBAC: rows of five numbers, the last starts with -1. The counts stand here because other files have a
    # name, D_800441D8, for a place inside the second list.
    "D_800442DC": [P(Arr(158, Arr(5, 2))), P(Arr(160, Arr(5, 2)))],
    "D_80045500": Arr(138, P(IDS)),        # as many as D_800442E4 has numbers
    "D_80047124": Arr(102, Arr(4, P(LOOKS))),
    "D_80047784": Arr(12, [P(BYTES), 4]),
    # Pointers that are 0 until the game sets them.
    "D_80047E90": P(ANY),
    "D_80047E94": P(ANY),
    "D_80047E98": P(ANY),
    "D_80047E9C": P(ANY),
    "D_80047EA0": P(ANY),
    "D_80047EA4": P(ANY),
    "D_80047EB4": P(ANY),
    "D_80047FE0": Arr(2, P(Arr(5, 4))),
    "D_80048230": Arr(2, P(Arr(4, 2))),
    "D_80048418": Arr(2, P(IDS)),
    "D_80048460": Arr(2, P(Arr(2, P(IDS)))),
    "D_800484CC": Arr(4, P(BYTES)),
    "D_80048500": P(ANY),                  # starts as the address of D_8006A270
    "D_80048A78": Arr(11, P(IDS)),
    "D_80048AD4": Arr(19, P(IDS)),
    "D_8004913C": Arr(20, P(Arr(AUTO, P(Arr(2, 2))))),     # on the PC D_80049148 is entry 3 (func_80018A3C)
    "D_8004918C": Arr(32, P(IDS)),
    "D_8004955C": Arr(12, P(Arr(11, P(IDS)))),
    "D_80049598": Arr(12, P(IDS)),
    "D_800496E4": Arr(72, P(IDS)),
    "D_8004A07C": Arr(9, P(Arr(AUTO, P(Arr(AUTO, P(IDS)))))),
    "D_8004A0A0": Arr(10, P(IDS)),
    "D_8004CF64": Arr(13, P(Arr(11, P(IDS)))),
    "D_8004D018": Arr(128, P(IDS)),
    "D_8004D234": Arr(8, P(IDS)),
    "D_8004D4E8": Arr(8, P(Arr(3, P(IDS)))),
    "D_8004D508": Arr(8, P(IDS)),
    "D_8004EB60": Arr(14, P(Arr(11, P(IDS)))),
    "D_8004EC18": Arr(125, P(IDS)),
    "D_8004EE4C": Arr(16, P(IDS)),
    "D_8004EF84": Arr(32, P(IDS)),
    "D_8004F278": Arr(4, P(Arr(4, P(IDS)))),
    "D_8004F2C8": Arr(64, P(IDS)),
    "D_8004F824": Arr(14, P(Arr(11, P(IDS)))),
    "D_8004F89C": Arr(32, P(IDS)),
    "D_8004FC48": Arr(30, P(IDS)),
    "D_8004FCDC": Arr(8, P(IDS)),
    "D_80050160": Arr(10, P(IDS)),
    "D_80050188": Arr(10, P(IDS)),
    "D_800501D4": Arr(2, P(IDS)),
    "D_80050218": Arr(2, P(IDS)),
    "D_800502A4": Arr(2, P(IDS)),
    "D_80050330": Arr(2, P(IDS)),
    "D_8005078C": Arr(10, P(IDS)),
    "D_800507D4": Arr(10, P(IDS)),
    "D_800507FC": Arr(10, P(IDS)),
    "D_80050824": Arr(10, P(IDS)),
    "D_80052280": Arr(15, P(IDS)),
    "D_800522BC": Arr(15, P(IDS)),
    "D_800522F8": Arr(15, P(IDS)),
    "D_80052354": Arr(15, P(IDS)),
    "D_80052390": Arr(15, P(IDS)),
    "D_800524A0": Arr(15, P(IDS)),
    "D_800524DC": Arr(15, P(IDS)),
    "D_80052538": Arr(15, P(IDS)),
    "D_80052574": Arr(15, P(IDS)),
    "D_800526C0": Arr(15, P(IDS)),
    "D_800526FC": Arr(15, P(Arr(AUTO, P(IDS)))),
    "D_80052758": Arr(14, P(IDS)),
    "D_80052790": Arr(15, P(Arr(AUTO, P(IDS)))),
    "D_80052D24": Arr(31, P(ANY)),         # model parts in the main program's zeroed memory

    # ---- Overlay 4
    "D_80144800": Arr(6, P(RAW(0x20))),    # palettes, which the renderer reads big-endian
    "D_80144B14": Arr(8, P(Arr(ZERO, 4))),     # command words, the last one 0 (func_800DCC9C)
    "D_80144B34": Arr(8, P(Arr(ZERO, 4))),
    "D_80144CF0": Arr(211, F),             # five entries are 0
    "D_80145A10": Arr(145, F),
    "D_8014675C": Arr(10, P(WALLS)),
    "D_80146844": Arr(22, P(BYTES)),       # each list ends with -1
    "D_80146BF0": PAIRS,
    "D_80146C28": PAIRS,
    "D_80146C30": PAIRS,
    "D_801470E8": PAIRS,
    "D_801470F0": PAIRS,
    "D_80147408": PAIRS,
    "D_801475A0": Arr(26, WALL),
    "D_80147B7C": PAIRS,
    "D_80147BB4": PAIRS,
    "D_80147BC4": PAIRS,
    "D_80147BD4": PAIRS,
    "D_80147BE4": PAIRS,
    "D_80147BF4": PAIRS,
    "D_80147C04": PAIRS,
    "D_80147C14": PAIRS,
    "D_80147C24": PAIRS,
    "D_80147E20": PAIRS,
    "D_80147E28": PAIRS,
    "D_80147E30": PAIRS,
    "D_80147E38": WALL,
    "D_80147E74": PAIR,
    "D_8014B470": Arr(5, WALL),
    "D_8014B5D8": PAIR,
    "D_8014B704": PAIRS,
    "D_8014B784": PAIRS,
    "D_8014B804": PAIRS,
    "D_8014B88C": PAIR,
    "D_8014BC8C": PAIRS,
    "D_8014BD0C": PAIRS,
    "D_8014C078": Arr(13, WALL),
    "D_8014C39C": PAIR,
    "D_8014C3A4": PAIR,
    "D_8014C3AC": PAIR,
    "D_8014C500": PAIRS,
    "D_8014C588": PAIR,
    "D_8014C658": PAIRS,
    "D_8014C6D8": PAIRS,
    "D_8014CFE4": PAIRS,
    "D_8014D064": PAIRS,
    "D_8014D06C": Arr(ZERO, P(WALLS)),     # 75 lists, then 0
    "D_8014D290": Arr(16, Arr(4, P(PAIRS))),
    "D_8014D390": Arr(4, P(PAIRS)),
    "D_8014D3A0": Arr(4, P(PAIRS)),
    "D_8014D3B0": Arr(4, P(WALL)),
    "D_8014DA2C": Arr(16, P(PAIRS)),
    "D_8014DA6C": Arr(16, P(Arr(ZERO, AREA))),
    "D_8014DFEC": Arr(4, P(IDS)),
    "D_8014E04C": Arr(4, P(IDS)),
}
DISPLAY_LISTS = ["D_80050878"]             # three commands, none with an address


# ---- The tables that only files beyond the developer match read (step 16: the developer boot and the natural boot) --
# tools/port_data.py adds these to TABLES and DISPLAY_LISTS for every set but "match", whose files do not read them (it
# would count them as descriptions of no variable). A name stands in one of the two places, never in both. One section
# for each part of the game, so that the agents of wave B2 add descriptions side by side.
BEYOND_MATCH_TABLES: dict = {}
BEYOND_MATCH_DISPLAY_LISTS: list = []

# The main program's data that the boot's files read, the save data, and overlay 1's data that its code below
# 0x800E2700 and its save code read (wave B2, group A)
BEYOND_MATCH_TABLES.update({
    # ---- The main program
    # The controllers' message queue while the Transfer Pak holds the bus: 0 until func_80005034 takes the bus
    # (func_80005BE4), 0 again when func_8000512C gives it back.
    "D_8004365C": P(ANY),
    # The heap block of the flash save image, which func_800E49FC_ovl1 allocates; func_800E49B0_ovl1 and
    # func_800E4AC0_ovl1 read it. 0 until then.
    "D_800457B0": P(ANY),

    # ---- Overlay 1, its start to 0x800E2700
    # func_800DD740_ovl1: the texts of the special characters 0xF0CE to 0xF1CA, one address each (the first is 0); a
    # text is bytes up to the next one.
    "D_800F3290": Arr(0xFD, P(BYTES)),

    # ---- Overlay 1's save code
    # func_800E27A0_ovl1 packs and func_800E2838_ovl1 unpacks a small record by one of these six layouts: each a list
    # of byte pairs (which field, how many bits) that ends with a pair whose bits are 0.
    "D_800F5DEC": Arr(6, P(BYTES)),
    # The two heap blocks of func_800E4450_ovl1 (0x3FC and 0x66 bytes), which func_800E44C0_ovl1 frees. 0 until then.
    "D_800F612C": P(ANY),
    "D_800F6130": P(ANY),
    # The flash save image (0x7170 bytes in the heap block of func_800E49FC_ovl1), which the save code reads and
    # writes. 0 until then.
    "D_800F6134": P(ANY),
    # The controllers' message queue while the Controller Pak holds the bus (func_800E4BA4_ovl1 takes it from
    # func_80005BE4, func_800E4BC8_ovl1 sets it to 0 again).
    "D_800F6138": P(ANY),
    # The Controller Pak's list of files, a heap block of 0x50 bytes a file (func_800E4F80_ovl1 allocates it,
    # func_800E511C_ovl1 frees it). 0 until then.
    "D_800F613C": P(ANY),
    # func_800E76D0_ovl1: three lists of move numbers, one byte each, each ending with 0.
    "D_800F6ED8": Arr(3, P(BYTES)),
    # The wrestlers' moves, a heap block that func_800E7238_ovl1 allocates and fills; func_800E74B8_ovl1,
    # func_800E7558_ovl1 and others read it. 0 until then.
    "D_800F8808": P(ANY),
})
BEYOND_MATCH_DISPLAY_LISTS += [
    "D_80045830",      # func_8000A3B8 calls it before the texts it draws: six commands
    "D_800F37B0",      # func_800DC8B8_ovl1, func_800DCB14_ovl1 and func_800DCF74_ovl1 call it: four commands
    "D_800F5540",      # func_800E0DAC_ovl1 calls it: nine commands; its second loads the palette at 0x800F5520
]

# Overlay 1's data that the rest of its code reads (wave B2, group B)
MENU_KEY_FRAME = [2, 1, 1, 1, 1]           # func_800F04B8_ovl1's Key: x, y, two bytes, and the frames to the next key
BEYOND_MATCH_TABLES.update({
    # func_800E7F70_ovl1: 33 groups of menu wrestlers: a text id, a count and the address of the count's bytes, which
    # follow one another before the table (port_decls.h, WrestlerGroup).
    "D_800F6600": Arr(33, [2, 2, P(Arr(AUTO, 1))]),
    # The six text banks that func_800E7188_ovl1 fetches through overlay 1's cache; 0 in the ROM.
    "D_800F87EC": Arr(6, P(ANY)),
    # The two resources that func_800E7238_ovl1 fetches through overlay 1's cache; 0 in the ROM.
    "D_800F8804": P(ANY),
    "D_800F880C": P(ANY),
    # func_800E883C_ovl1: for each of 26 screens, the address of its texts: rows of five 16-bit numbers (a text id and
    # the four other arguments of func_800DD5A4_ovl1) up to a row whose text id is 0.
    "D_800F8B28": Arr(26, P(Arr(ZERO, [2, 2, 2, 2, 2]))),
    # func_800EE3EC_ovl1: two lists of wrestler codes (16 bits), as many as the bytes of D_800F8CB8 say.
    "D_800F8CB0": Arr(2, P(Arr(AUTO, 2))),
    # func_800EC268_ovl1: five lists of wrestler codes (16 bits), each up to and with a 0.
    "D_800F8D84": Arr(5, P(Arr(ZERO, 2))),
    # func_800F2028_ovl1: 13 layouts of the run's screen; each is a list of the screen's parts (a part, a byte, and a
    # 16-bit place) that ends with a part of 13 or more, or 0 for no layout.
    "D_80102BDC": Arr(13, P(Arr(AUTO, [1, 1, 2]))),
    # func_800F0748_ovl1: for each of 7 screens, its pictures: a key (a picture id), flags and the address of the
    # picture's key frames (func_800F04B8_ovl1), up to a row whose key and flags are 0.
    "D_80103148": Arr(7, P(Arr(ZERO, [2, 2, P(Arr(AUTO, MENU_KEY_FRAME))]))),
})
# The display lists of func_800F1B90_ovl1 (the first three) and func_800EF798_ovl1 (the last two), which
# port_decls.h declares.
BEYOND_MATCH_DISPLAY_LISTS += ["D_80102C90", "D_80102CF8", "D_80102D38", "D_80102E40", "D_80102ED0"]

# Overlay 2's data: the logos, the intro and the title (wave B2, group C)
# A point of a path of overlay 2 (port_decls.h's PathPoint): x, z, flags and one more number.
PATH_POINT = [2, 2, 2, 2]
# A piece of a picture of func_80108038_ovl2 (its Part): id, s0, t0, s1, t1, x, y, width, height. A list ends with id 0.
PICTURE_PIECE = [2, 2, 2, 2, 2, 2, 2, 2, 2]
# A key of overlay 1's camera moves (func_800E1DA8_ovl1's Key, func_800E17C0_ovl1's Point): two numbers; a list ends
# with 0x7FFF in the second.
CAMERA_KEY = [2, 2]
# A frame of a picture show (func_8010C998_ovl2): a picture's id and its time, with flag 0x8000 for a fade; a list
# ends with a negative id and the frame to go back to.
SHOW_FRAME = [2, 2]
# What a scene's picture shows (port_decls.h's ScenePictureInfo): eight 16-bit numbers.
PICTURE_INFO = [2, 2, 2, 2, 2, 2, 2, 2]
# A set of four pictures of a scene (the rows that D_80130360 points to): what each of the four shows (rows of
# PICTURE_INFO; func_8011ACBC_ovl2), their four depths, and two numbers, the last the scene's length in frames
# (func_8011A8A4_ovl2).
PICTURE_SET = [Arr(4, P(Arr(AUTO, PICTURE_INFO))), Arr(4, 1), 2, 2]
# A step of a wrestler's script in a scene (func_8011A980_ovl2's Src, func_80117DA8_ovl2's Key): ten 16-bit numbers.
SCRIPT_STEP = Arr(10, 2)
# The shape of a scene model (port_decls.h's SceneModelShape): its display list, its four vertices, their count, the
# first picture, three bytes of the texture's size and one more byte.
MODEL_SHAPE = [P(GFX), P(VTX(4)), 2, 2, 1, 1, 1, 1]
# Where the models of a scene stand (func_8011D05C_ovl2's Pos): x, y, z and a word that ends the list when not 0.
MODEL_PLACE = [2, 2, 2, 2]
# What a scene model shows (port_decls.h's SceneModelInfo): four bytes.
MODEL_INFO = [1, 1, 1, 1]

BEYOND_MATCH_TABLES.update({
    # func_8010C998_ovl2: 58 picture shows of overlay 1's data (port_decls.h's PictureShow): the frames, a 16-bit
    # number, a text's id and a word; row 0 has no frames. Overlay 3's D_800F5384 follows.
    "D_800F50CC": Arr(58, [P(Arr(AUTO, SHOW_FRAME)), 2, 2, 4]),
    # func_800E18E4_ovl1 and func_800E1DA8_ovl1 (overlay 1, given it by func_80106804_ovl2): the camera moves of
    # overlay 2's screens, each six lists of keys and the two camera places it goes between; the list ends with a
    # row whose address is 0.
    "D_80124148": Arr(ZERO, [P(Arr(6, P(Arr(AUTO, CAMERA_KEY)))), 2, 2]),
    # func_80108038_ovl2: the pictures of the wrestler screens, ten lists of pieces, by D_800BD5A0.
    "D_801254AC": Arr(10, P(Arr(AUTO, PICTURE_PIECE))),
    # func_8010EF5C_ovl2: the ten paths that wrestlers walk in the opening, rows of points.
    "D_8012E038": Arr(10, P(Arr(AUTO, PATH_POINT))),
    # func_801111C0_ovl2 and func_80116F40_ovl2: the addresses of texts (port_decls.h: 7 and 15 of them).
    "D_8012E450": Arr(7, P(BYTES)),
    "D_8012ED20": Arr(15, P(BYTES)),
    # func_8011ACBC_ovl2 and func_8011A8A4_ovl2: the picture sets of the scenes, by a scene's +0x08.
    "D_80130360": Arr(44, P(PICTURE_SET)),
    # The scenes of the opening (func_8011ACBC_ovl2; D_8016CDB8 points at the current one): two bytes, five 16-bit
    # numbers, and one word for each of the four wrestlers: 0, a number below 0x80000000, or the address of the
    # wrestler's script (port_decls.h, scene_word_is_address; func_8011A918_ovl2, func_8011A980_ovl2).
    "D_8013046C": Arr(116, [1, 1, 2, 2, 2, 2, 2, Arr(4, N(Arr(AUTO, SCRIPT_STEP)))]),
    # func_8011C274_ovl2 and func_8011D05C_ovl2: the shapes of the scene models; row 0 is empty, and the N64 code names
    # rows 3, 4, 5, 9, 10 and 11 by their own addresses as well.
    "D_801318A0": Arr(12, MODEL_SHAPE),
    # func_8011D2F8_ovl2 and func_8011D05C_ovl2: the lists of a scene's models: where they stand, and lists of what
    # they show, one list for each choice.
    "D_80132CC0": Arr(30, [P(Arr(AUTO, MODEL_PLACE)), P(Arr(AUTO, P(Arr(AUTO, MODEL_INFO))))]),
})
BEYOND_MATCH_DISPLAY_LISTS += [
    # Overlay 1's lists that overlay 2's drawing calls (port_decls.h, "Overlay 1: drawing").
    "D_800F36C8", "D_800F3748", "D_800F3780", "D_800F37D0", "D_800F3840", "D_800F3DA0",
    # Overlay 2's own lists (port_decls.h, "Overlay 2, from 0x80110398 to its end").
    "D_8012E248", "D_8012E2A8", "D_8012E300", "D_8012E360", "D_8012E3A0",
    "D_80131218", "D_801312F0", "D_80131360", "D_80131398",
]

# Overlay 3's data and the menus' other tables (wave C2, group A)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []

# Overlay 3's data and the menus' other tables (wave C2, group B)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []

# Overlay 3's data and the menus' other tables (wave C2, group C)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []

# Overlay 3's data and the menus' other tables (wave C2, group D)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []

# Overlay 3's data and the menus' other tables (wave C2, group E)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []
