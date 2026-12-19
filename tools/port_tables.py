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
})
BEYOND_MATCH_DISPLAY_LISTS += []

# Overlay 1's data that the rest of its code reads (wave B2, group B)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []

# Overlay 2's data: the logos, the intro and the title (wave B2, group C)
BEYOND_MATCH_TABLES.update({
})
BEYOND_MATCH_DISPLAY_LISTS += []
