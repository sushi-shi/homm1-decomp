#include <H1/Ints.h>

#include <PLATFORM/File.h>
#include <PLATFORM/Records.h>

#include <BASE/bitmap.h>
#include <BASE/bmap2.h>
#include <BASE/display.h>
#include <BASE/executive.h>
#include <BASE/font.h>
#include <BASE/heroWindow.h>
#include <BASE/heroWindowManager.h>
#include <BASE/icon.h>
#include <BASE/Icon2b.h>
#include <BASE/iconWidget.h>
#include <BASE/inputManager.h>
#include <BASE/message.h>
#include <BASE/Misc.h>
#include <BASE/miscwin.h>
#include <BASE/mouseManager.h>
#include <BASE/resourceManager.h>
#include <BASE/TILE.h>
#include <BASE/tileset.h>
#include <EDITOR/clearManager.h>
#include <EDITOR/editManager.h>
#include <EDITOR/EDITOR.h>
#include <EDITOR/eventsManager.h>
#include <EDITOR/overlayManager.h>
#include <EDITOR/terrainManager.h>
#include <SOURCE/advManager.h>
#include <SOURCE/dialogTypes.h>
#include <SOURCE/EVENTS.h>
#include <SOURCE/fileRequester.h>
#include <SOURCE/game.h>
#include <SOURCE/gameTypes.h>
#include <SOURCE/KB.h>
#include <SOURCE/saveRecords.h>
#include <SOURCE/kbwin.h>
#include <SOURCE/mapCell.h>
#include <SOURCE/mapObjectTypes.h>
#include <SOURCE/resourceTypes.h>
#include <SOURCE/terrainTypes.h>

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define EDITMGR_CPP_PATH "U:\\HMM\\VSS\\HMM1\\Source\\Editor\\EDITMGR.CPP"

u8 gMonoColorMap[PALETTE_COLOR_COUNT] = {
    10,  11,  12,  12,  13,  14,  14,  15,  16,  16,  17,  18,  18,  19,  20,  20,  21,  22,  22,
    23,  24,  24,  25,  26,  26,  27,  28,  28,  29,  30,  30,  31,  32,  33,  34,  34,  35,  36,
    36,  37,  38,  38,  39,  40,  40,  41,  42,  42,  43,  44,  44,  45,  46,  46,  47,  48,  48,
    49,  50,  50,  51,  52,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,
    66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,  80,  81,  82,  83,  84,
    85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,  96,  97,  98,  99,  100, 101, 102, 103,
    104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,
    123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141,
    142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160,
    161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179,
    180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198,
    199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217,
    218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236,
    237, 238, 239, 240, 241, 242, 243, 244, 245,
};
overlayType gOverlayTypes[OVERLAY_TYPE_COUNT] = {
    {"neutmtn0",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     RANDOM_MAP_ANY_TERRAIN,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS),
     {5,
      6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      2,
      3,
      4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      0,
      1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"neutmtn1",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     RANDOM_MAP_ANY_TERRAIN,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_2),
     {9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      7,
      8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"neutmtn2",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     RANDOM_MAP_ANY_TERRAIN,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_3),
     {MAP_CELL_NO_FRAME,
      16,
      17,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      13,
      14,
      15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"neutmtn3",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     RANDOM_MAP_ANY_TERRAIN,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_4),
     {MAP_CELL_NO_FRAME,
      20,
      21,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      18,
      19,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bluemtn0",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     0x08,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS),
     {93,
      94,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      90,
      91,
      92,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      88,
      89,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bluemtn1",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     0x08,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_2),
     {97,
      98,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      95,
      96,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bluemtn2",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     0x08,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_3),
     {MAP_CELL_NO_FRAME,
      104,
      105,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      101,
      102,
      103,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      99,
      100,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bluemtn3",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     0x08,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_4),
     {MAP_CELL_NO_FRAME,
      108,
      109,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      106,
      107,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrtmtn0",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     0x20,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS),
     {71,
      72,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      68,
      69,
      70,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      66,
      67,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrtmtn1",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     0x20,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_2),
     {75,
      76,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      73,
      74,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrtmtn2",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     0x20,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_3),
     {MAP_CELL_NO_FRAME,
      82,
      83,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      79,
      80,
      81,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      77,
      78,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrtmtn3",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_4),
     {MAP_CELL_NO_FRAME,
      86,
      87,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      84,
      85,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grasmtn0",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     0x02,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS),
     {49,
      50,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      46,
      47,
      48,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      44,
      45,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grasmtn1",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     0x02,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_2),
     {53,
      54,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      51,
      52,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grasmtn2",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     0x02,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_3),
     {MAP_CELL_NO_FRAME,
      60,
      61,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      57,
      58,
      59,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      55,
      56,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grasmtn3",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_4),
     {MAP_CELL_NO_FRAME,
      64,
      65,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      62,
      63,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"redmtn00",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     0x40,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS),
     {27,
      28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      24,
      25,
      26,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      22,
      23,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"redmtn01",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     0x40,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_2),
     {31,
      32,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      29,
      30,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"redmtn02",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     0x40,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_3),
     {MAP_CELL_NO_FRAME,
      38,
      39,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      35,
      36,
      37,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      33,
      34,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"redmtn03",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_4),
     {MAP_CELL_NO_FRAME,
      42,
      43,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      40,
      41,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snowmtn0",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     0x04,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS),
     {115,
      116,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      112,
      113,
      114,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      110,
      111,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snowmtn1",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     0x04,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_2),
     {119,
      120,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      117,
      118,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snowmtn2",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     0x04,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_3),
     {MAP_CELL_NO_FRAME,
      126,
      127,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      123,
      124,
      125,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      121,
      122,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snowmtn3",
     TILESET_MTN32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MOUNTAINS_4),
     {MAP_CELL_NO_FRAME,
      130,
      131,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      128,
      129,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"atmn-02 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     RANDOM_MAP_ANY_TERRAIN,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES),
     {90,
      91,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      87,
      88,
      89,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      85,
      86,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"atmn-03 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     RANDOM_MAP_ANY_TERRAIN,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_2),
     {94,
      95,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      92,
      93,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"atmn-00 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     RANDOM_MAP_ANY_TERRAIN,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_3),
     {MAP_CELL_NO_FRAME,
      79,
      80,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      76,
      77,
      78,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      74,
      75,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"atmn-01 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     RANDOM_MAP_ANY_TERRAIN,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_4),
     {MAP_CELL_NO_FRAME,
      83,
      84,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      81,
      82,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"atmn-04 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     RANDOM_MAP_ANY_TERRAIN,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {96,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"atmn-05 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     RANDOM_MAP_ANY_TERRAIN,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {97,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"pine-02 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     RANDOM_MAP_ANY_TERRAIN,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES),
     {16,
      17,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      13,
      14,
      15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"pine-03 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     RANDOM_MAP_ANY_TERRAIN,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_2),
     {20,
      21,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      18,
      19,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"pine-00 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     RANDOM_MAP_ANY_TERRAIN,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_3),
     {MAP_CELL_NO_FRAME,
      5,
      6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      2,
      3,
      4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      0,
      1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"pine-01 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     RANDOM_MAP_ANY_TERRAIN,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_4),
     {MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      7,
      8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"pine-04 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     RANDOM_MAP_ANY_TERRAIN,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"pine-05 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     RANDOM_MAP_ANY_TERRAIN,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {23,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrt-00 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {98,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrt-01 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {99,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dsrt-02 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {100,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-02 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     0x04,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES),
     {40,
      41,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      37,
      38,
      39,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      35,
      36,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-03 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     0x04,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_2),
     {44,
      45,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      42,
      43,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-00 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     0x04,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_3),
     {MAP_CELL_NO_FRAME,
      29,
      30,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      26,
      27,
      28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      24,
      25,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-01 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_4),
     {MAP_CELL_NO_FRAME,
      33,
      34,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      31,
      32,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-04 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {46,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-05 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {47,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-06 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {48,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"snow-07 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {49,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tree-02 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x18e3,
     RANDOM_MAP_ANY_TERRAIN,
     0x1820,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES),
     {66,
      67,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      63,
      64,
      65,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      61,
      62,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tree-03 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00c3,
     RANDOM_MAP_ANY_TERRAIN,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_2),
     {70,
      71,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      68,
      69,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tree-00 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0ce6,
     RANDOM_MAP_ANY_TERRAIN,
     0x0c80,
     0x0040,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_3),
     {MAP_CELL_NO_FRAME,
      55,
      56,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      52,
      53,
      54,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      50,
      51,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tree-01 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0066,
     RANDOM_MAP_ANY_TERRAIN,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_4),
     {MAP_CELL_NO_FRAME,
      59,
      60,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      57,
      58,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tree-04 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     RANDOM_MAP_ANY_TERRAIN,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {72,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tree-05 ",
     TILESET_TREE32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     RANDOM_MAP_ANY_TERRAIN,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREES_5),
     {73,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_00 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {8,
      9,
      10,
      11,
      MAP_CELL_NO_FRAME,
      4,
      5,
      6,
      7,
      MAP_CELL_NO_FRAME,
      0,
      1,
      2,
      3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_01 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {20,
      21,
      22,
      23,
      MAP_CELL_NO_FRAME,
      16,
      17,
      18,
      19,
      MAP_CELL_NO_FRAME,
      12,
      13,
      14,
      15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_02 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {32,
      33,
      34,
      35,
      MAP_CELL_NO_FRAME,
      28,
      29,
      30,
      31,
      MAP_CELL_NO_FRAME,
      24,
      25,
      26,
      27,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_03 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {44,
      45,
      46,
      47,
      MAP_CELL_NO_FRAME,
      40,
      41,
      42,
      43,
      MAP_CELL_NO_FRAME,
      36,
      37,
      38,
      39,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_04 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {56,
      57,
      58,
      59,
      MAP_CELL_NO_FRAME,
      52,
      53,
      54,
      55,
      MAP_CELL_NO_FRAME,
      48,
      49,
      50,
      51,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_05 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {68,
      69,
      70,
      71,
      MAP_CELL_NO_FRAME,
      64,
      65,
      66,
      67,
      MAP_CELL_NO_FRAME,
      60,
      61,
      62,
      63,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_06 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {80,
      81,
      82,
      83,
      MAP_CELL_NO_FRAME,
      76,
      77,
      78,
      79,
      MAP_CELL_NO_FRAME,
      72,
      73,
      74,
      75,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"town_07 ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TOWN),
     {92,
      93,
      94,
      95,
      MAP_CELL_NO_FRAME,
      88,
      89,
      90,
      91,
      MAP_CELL_NO_FRAME,
      84,
      85,
      86,
      87,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"xcast   ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_CASTLE),
     {116,
      117,
      118,
      119,
      MAP_CELL_NO_FRAME,
      112,
      113,
      114,
      115,
      MAP_CELL_NO_FRAME,
      108,
      109,
      110,
      111,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"xtown   ",
     TILESET_TOWN32,
     OVERLAY_KIND_TOWN,
     0,
     0x3def,
     RANDOM_MAP_ANY_TERRAIN,
     0x3c00,
     0x01e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_TOWN),
     {104,
      105,
      106,
      107,
      MAP_CELL_NO_FRAME,
      100,
      101,
      102,
      103,
      MAP_CELL_NO_FRAME,
      96,
      97,
      98,
      99,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"alch-00 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x0e,
     0x0060,
     0x0000,
     0x0002,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ALCHEMIST_LAB),
     {43,
      44,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      25,
      26,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"alch-01 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x50,
     0x0060,
     0x0000,
     0x0002,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ALCHEMIST_LAB),
     {35,
      36,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      25,
      26,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"alch-02 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0002,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ALCHEMIST_LAB),
     {27,
      28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      25,
      26,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bigkeep ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0xb9ce,
     0x6a,
     0xb800,
     0x01c0,
     0x0000,
     0x0000,
     0,
     0,
     0x0008,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_DRAGON_CITY),
     {MAP_CELL_NO_FRAME,
      58,
      59,
      60,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      55,
      56,
      57,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      52,
      53,
      54,
      MAP_CELL_NO_FRAME,
      51}},
    {"litehous",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0047,
     0x4a,
     0x0040,
     0x0000,
     0x0044,
     0x0000,
     0,
     0,
     0x0004,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_LIGHTHOUSE),
     {68,
      69,
      70,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      77,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mine-00 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mine-01 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mine-02 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x18,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mine-03 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mine-04 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine0d0",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine0d1",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     1,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine0d2",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     2,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine0d3",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     3,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine0d4",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x02,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     4,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine1d0",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine1d1",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     1,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine1d2",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     2,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine1d3",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     3,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine1d4",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x04,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     4,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine2d0",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x18,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine2d1",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x18,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     1,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine2d2",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x18,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     2,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine2d3",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x18,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     3,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine2d4",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x18,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     4,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine3d0",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine3d1",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     1,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine3d2",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     2,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine3d3",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     3,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine3d4",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     4,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine4d0",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     0,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine4d1",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     1,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine4d2",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     2,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine4d3",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     3,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"nmine4d4",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x40,
     0x0060,
     0x0000,
     0x0000,
     0x0002,
     4,
     OVERLAY_TYPE_SHOWS_RESOURCE,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MINE),
     {11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rovr-02 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     OVERLAY_TYPE_RESOURCE_MARKER,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE_SHADOW),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rovr-03 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     OVERLAY_TYPE_RESOURCE_MARKER,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE_SHADOW),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rovr-04 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     OVERLAY_TYPE_RESOURCE_MARKER,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE_SHADOW),
     {2,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rovr-05 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     OVERLAY_TYPE_RESOURCE_MARKER,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE_SHADOW),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rovr-06 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     OVERLAY_TYPE_RESOURCE_MARKER,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE_SHADOW),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-00 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {61,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-01 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {62,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-02 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {63,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-03 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {64,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-04 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {65,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-05 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {66,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rsrc-06 ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RESOURCE),
     {67,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"sawmill ",
     TILESET_RSRC32,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0063,
     0x7e,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SAWMILL),
     {7,
      8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      5,
      6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"xrsrc   ",
     TILESET_RSRC32,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_RESOURCE),
     {84,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-00  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-01  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-02  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {2,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-03  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-04  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-05  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-06  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-07  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-08  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-09  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-10  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-11  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-12  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-13  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {13,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-14  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-15  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-16  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-17  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {17,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-18  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-19  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {19,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-20  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-21  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {21,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-22  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-23  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {23,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-24  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-25  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {25,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-26  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {26,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-27  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_MONSTER),
     {27,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-28  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MONSTER),
     {28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-29  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MONSTER_WEAK),
     {29,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-30  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MONSTER_MEDIUM),
     {30,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-31  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MONSTER_STRONG),
     {31,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-32  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MONSTER_VERY_STRONG),
     {32,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mon-33  ",
     TILESET_MONS32,
     OVERLAY_KIND_MONSTER,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_HERO),
     {33,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-04  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-05  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-06  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-07  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-08  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-09  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-10  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-11  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-12  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-13  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {13,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-14  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-15  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-16  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-17  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {17,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-18  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-19  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {19,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-20  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-21  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {21,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-22  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-23  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {23,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-24  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-25  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {25,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-26  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {26,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-27  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {27,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-28  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-29  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {29,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-30  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {30,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-31  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {31,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-32  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {32,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-33  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {33,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-34  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {34,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-35  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {35,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"art-36  ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ARTIFACT),
     {36,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"xart    ",
     TILESET_ART32,
     OVERLAY_KIND_ARTIFACT,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_ARTIFACT),
     {37,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"buoy    ",
     TILESET_OBJ32_00,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0001,
     0x01,
     0x0000,
     0x0000,
     0x0001,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_BUOY),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rock-00 ",
     TILESET_OBJ32_00,
     OVERLAY_KIND_TERRAIN,
     15,
     0x00e7,
     0x01,
     0x00e0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {2,
      3,
      72,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      4,
      5,
      73,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rock-01 ",
     TILESET_OBJ32_00,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0003,
     0x01,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {0,
      70,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rock-02 ",
     TILESET_OBJ32_00,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0003,
     0x01,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {1,
      71,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"shipwrek",
     TILESET_OBJ32_00,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0023,
     0x01,
     0x0020,
     0x0000,
     0x0021,
     0x0000,
     0,
     0,
     0x0003,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHIPWRECK),
     {14,
      6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      21,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"whrlpool",
     TILESET_OBJ32_00,
     OVERLAY_KIND_TERRAIN,
     0,
     0x00e7,
     0x01,
     0x0000,
     0x0000,
     0x00e7,
     0x0000,
     0,
     0,
     0x00e0,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_WHIRLPOOL),
     {28,
      35,
      42,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      49,
      56,
      63,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bsign   ",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SIGNPOST),
     {10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"crack-00",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"crack-01",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"faeriemd",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0003,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0003,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_FAERIE_RING),
     {122,
      123,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"flowr-00",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {2,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"flowr-01",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"gazebo  ",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_GAZEBO),
     {11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"house-00",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     5,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_STRAW_HUT),
     {12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"house-01",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     5,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_HOUSE),
     {13,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"house-02",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     5,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_CABIN),
     {14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-00 ",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     20,
     0x03ff,
     0x02,
     0x0000,
     0x03e0,
     0x03ff,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {52,
      59,
      66,
      73,
      80,
      87,
      94,
      101,
      108,
      115,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-01 ",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     20,
     0x000f,
     0x02,
     0x0000,
     0x0000,
     0x000e,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {30,
      31,
      38,
      45,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lgshrine",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     2,
     0x00e7,
     0x02,
     0x00e0,
     0x0000,
     0x0002,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RANKING_SHRINE),
     {21,
      23,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      18,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mound-00",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mound-01",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"obelisk1",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OBELISK),
     {15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"outcrop ",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-00",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-01",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-02",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rosebush",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     20,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ROSEBUSH),
     {16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"smshrine",
     TILESET_OBJ32_01,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0001,
     0x02,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SPELL_SHRINE),
     {17,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bsign   ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SIGNPOST),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"fire    ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0001,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_CAMPFIRE),
     {15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"house-00",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_DWARF_LOG_CABIN),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"house-01",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0021,
     0x04,
     0x0020,
     0x0000,
     0x0021,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_PEASANT_LOG_CABIN),
     {22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      29,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-00 ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     20,
     0x0003,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {8,
      9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-01 ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     20,
     0x0003,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {10,
      11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-02 ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     20,
     0x000f,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {12,
      13,
      14,
      36,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"obelisk2",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OBELISK),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"outcrop ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-00",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-01",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {2,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stgate  ",
     TILESET_OBJ32_02,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x04,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_STONE_LITHS),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bramble ",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"cavehead",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0063,
     0x08,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_DAEMON_CAVE),
     {9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      11,
      12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"faeriemd",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0003,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0003,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_FAERIE_RING),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grasclmp",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grndplnt",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-00 ",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     20,
     0x3fff,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {15,
      16,
      17,
      18,
      19,
      20,
      21,
      22,
      23,
      24,
      25,
      26,
      27,
      28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-01 ",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     20,
     0x00e7,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {29,
      30,
      31,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      32,
      33,
      34,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-02 ",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     20,
     0x0001,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"obelisk3",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OBELISK),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"smshrine",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0001,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SPELL_SHRINE),
     {8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"swmpgras",
     TILESET_OBJ32_03,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0003,
     0x08,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {2,
      3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"cavehead",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0063,
     0x10,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_DAEMON_CAVE),
     {13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"crack-00",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x10,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"fissure1",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     50,
     0x00e7,
     0x10,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {1,
      2,
      3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      4,
      5,
      6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"fissure2",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0063,
     0x10,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {7,
      8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      9,
      10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-00 ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     30,
     0x00e7,
     0x10,
     0x0000,
     0x00e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {17,
      18,
      19,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      20,
      21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-01 ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0003,
     0x10,
     0x0000,
     0x0060,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {23,
      24,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-02 ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0001,
     0x10,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"obelisk4",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x10,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OBELISK),
     {12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"vent    ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     30,
     0x0021,
     0x10,
     0x0020,
     0x0000,
     0x0021,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {39,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      46,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"vflow   ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     30,
     0x00e7,
     0x10,
     0x00e0,
     0x0000,
     0x0046,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {27,
      53,
      67,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      28,
      60,
      29,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"vglow   ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     40,
     0x0ce6,
     0x10,
     0x0000,
     0x0cc0,
     0x0800,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {MAP_CELL_NO_FRAME,
      30,
      31,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      32,
      33,
      34,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      35,
      74,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"vsmoke  ",
     TILESET_OBJ32_04,
     OVERLAY_KIND_TERRAIN,
     40,
     0x00e6,
     0x10,
     0x0080,
     0x0060,
     0x0084,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {MAP_CELL_NO_FRAME,
      36,
      81,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      37,
      38,
      88,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bsign   ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SIGNPOST),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"cavehead",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0063,
     0x20,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_DAEMON_CAVE),
     {8,
      9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      10,
      11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"deadguy ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0003,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SKELETON),
     {5,
      30,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dune-00 ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0003,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {0,
      1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dune-01 ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {2,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"oasis   ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     10,
     0x00cf,
     0x20,
     0x00c0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0006,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OASIS),
     {12,
      13,
      14,
      15,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      31,
      32,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"obelisk5",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OBELISK),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"sandpit ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0007,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST),
     {16,
      17,
      33,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"tent    ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     8,
     0x00e7,
     0x20,
     0x00e0,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_DESERT_TENT),
     {18,
      19,
      20,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      34,
      21,
      22,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"dtgate  ",
     TILESET_OBJ32_05,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x20,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_STONE_LITHS),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"crack-00",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"crack-01",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"faeriemd",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0003,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0003,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_FAERIE_RING),
     {15,
      16,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"flowr-00",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {2,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"flowr-01",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"flowr-02",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"gazebo  ",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_GAZEBO),
     {11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-00 ",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     20,
     0x03ff,
     0x40,
     0x0000,
     0x03e0,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {19,
      20,
      21,
      22,
      23,
      24,
      25,
      26,
      27,
      28,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lake-01 ",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     20,
     0x0003,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {17,
      18,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lgshrine",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     4,
     0x00e7,
     0x40,
     0x00e0,
     0x0000,
     0x0002,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_RANKING_SHRINE),
     {32,
      34,
      33,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      29,
      30,
      31,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mound-00",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mound-01",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"obelisk6",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OBELISK),
     {12,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"outcrop ",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {7,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-00",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {8,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-01",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rocks-02",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {10,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"rosebush",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     50,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ROSEBUSH),
     {13,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"smshrine",
     TILESET_OBJ32_06,
     OVERLAY_KIND_TERRAIN,
     4,
     0x0001,
     0x40,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SPELL_SHRINE),
     {14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bigoak  ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     15,
     0x0063,
     0x0a,
     0x0060,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_OAK_TREE),
     {8,
      9,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      10,
      11,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"bsign   ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x48,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SIGNPOST),
     {0,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"chest   ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREASURE_CHEST),
     {3,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"firemult",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0001,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_CAMPFIRE),
     {42,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"fountain",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0001,
     0x4e,
     0x0000,
     0x0000,
     0x0001,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_FOUNTAIN),
     {49,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"grave   ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     8,
     0x0007,
     0x4a,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_GRAVEYARD),
     {12,
      13,
      14,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"hole    ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x4a,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_NOTHING_HERE),
     {1,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"lamp    ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TREASURE,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_ANCIENT_LAMP),
     {4,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"mill    ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     1,
     0x18e7,
     0x42,
     0x1800,
     0x0060,
     0x0063,
     0x0000,
     0,
     0,
     0x0080,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_WATERWHEEL),
     {63,
      70,
      33,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      77,
      84,
      34,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      35,
      36,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"statue  ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     2,
     0x0021,
     0x4a,
     0x0020,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_STATUE),
     {31,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      32,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-0",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {147,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-1",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {148,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-2",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {149,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-3",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {150,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-4",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {151,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-5",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {152,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-6",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x7e,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {153,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-7",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x1ce2,
     0x7f,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {MAP_CELL_NO_FRAME,
      154,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      155,
      156,
      157,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      158,
      159,
      160,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stream-8",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x08e7,
     0x7f,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW),
     {161,
      162,
      163,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      164,
      165,
      166,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      167,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"stump   ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     20,
     0x0001,
     0x4a,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0000,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_TREE_STUMP),
     {5,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"xtgate  ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     0,
     0x0001,
     0x5a,
     0x0000,
     0x0000,
     0x0000,
     0x0000,
     0,
     0,
     0x0001,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_STONE_LITHS),
     {6,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"wagon   ",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     2,
     0x00e7,
     0x7e,
     0x0020,
     0x00c0,
     0x0002,
     0x0000,
     0,
     0,
     0x0007,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_WAGON_CAMP),
     {37,
      56,
      38,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      39,
      40,
      41,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}},
    {"windmill",
     TILESET_OBJ32_07,
     OVERLAY_KIND_TERRAIN,
     1,
     0x0063,
     0x42,
     0x0060,
     0x0000,
     0x0063,
     0x0000,
     0,
     0,
     0x0002,
     MAP_OBJECT_TRIGGER(MAP_OBJECT_WINDMILL),
     {91,
      98,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      105,
      112,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME,
      MAP_CELL_NO_FRAME}}
};
char* gMapCodeLetters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
i32 gSelectionColor;
char gEditMapHeader[EDIT_MAP_HEADER_BUFFER_SIZE];
char* gEditErrors[EDIT_MANAGER_ERROR_CAPACITY] = {NULL};
i32 gEditErrorCount = 0;
b32 gVaryTiles = false;

editManager::editManager(void) {
    m_viewX = 0;
    m_viewY = 0;
    m_cursorX = 0;
    m_cursorY = 0;
    m_lastHoverId = WIDGET_ID_NONE;
    m_dispatchMask = EDIT_MANAGER_DISPATCH_MASK;
    gNextObjectId = 1;
    m_zoomedOut = EDIT_ZOOM_OUT;
    ResetArea(0, 0, MAP_CELL_GRID_SIZE, MAP_CELL_GRID_SIZE);
    SaveUndo();
    gMapHeader = EDIT_MAP_HEADER();
    m_animationFrame = 0;
    m_tool = EDIT_TOOL_NONE;
    m_toolManager = NULL;
    m_mapChanged = 0;
    m_placedX = m_placedY = EDIT_NO_CELL;
    m_extraCount = MAP_EXTRA_FIRST_RECORD;
    m_placedState = -1;
}

void editManager::LoadObjectIcons(
    i16 tileset,
    char* largeName,
    char* smallName
) {
    m_objectIcons[tileset][EDIT_ZOOM_NORMAL] = gResourceManager->GetIcon(largeName);
    m_objectIcons[tileset][EDIT_ZOOM_OUT] = gResourceManager->GetIcon(smallName);
}

i16 editManager::Open(i16 priority) {
    bitmap* borderImage;
    i32 i;

    NewMap(false);
    borderImage = gResourceManager->GetBitmap("bordedit.bmp");
    BlitBitmapToScreen(borderImage, 0, 0, LOGICAL_SCREEN_WIDTH, LOGICAL_SCREEN_HEIGHT, 0, 0);
    gResourceManager->Dispose(borderImage);
    m_statusFont = gResourceManager->GetFont("smalfont.fnt");
    m_window = new heroWindow(0, 0, "editwind.bin");
    m_horizontalTrack = new iconWidget(
        32,
        464,
        416,
        16,
        "escroll.icn",
        EDIT_SCROLL_HORIZONTAL_TRACK,
        ICON_DRAW_NORMAL,
        EDIT_CONTROL_HORIZONTAL_TRACK,
        ICON_WIDGET_DRAW,
        1
    );
    m_verticalTrack = new iconWidget(
        464,
        32,
        16,
        416,
        "escroll.icn",
        EDIT_SCROLL_VERTICAL_TRACK,
        ICON_DRAW_NORMAL,
        EDIT_CONTROL_VERTICAL_TRACK,
        ICON_WIDGET_DRAW,
        1
    );
    m_horizontalKnob = new iconWidget(
        EDIT_KNOB_FIRST,
        468,
        17,
        8,
        "escroll.icn",
        EDIT_SCROLL_HORIZONTAL_KNOB,
        ICON_DRAW_NORMAL,
        EDIT_CONTROL_HORIZONTAL_KNOB,
        ICON_WIDGET_DRAW,
        1
    );
    m_verticalKnob = new iconWidget(
        468,
        EDIT_KNOB_FIRST,
        8,
        17,
        "escroll.icn",
        EDIT_SCROLL_VERTICAL_KNOB,
        ICON_DRAW_NORMAL,
        EDIT_CONTROL_VERTICAL_KNOB,
        ICON_WIDGET_DRAW,
        1
    );
    m_window->AddWidget(m_horizontalTrack, WINDOW_Z_ORDER_APPEND);
    m_window->AddWidget(m_verticalTrack, WINDOW_Z_ORDER_APPEND);
    m_window->AddWidget(m_horizontalKnob, WINDOW_Z_ORDER_APPEND);
    m_window->AddWidget(m_verticalKnob, WINDOW_Z_ORDER_APPEND);
    gWindowManager->AddWindow(m_window, WINDOW_Z_ORDER_APPEND, true);
    m_groundTiles[EDIT_ZOOM_NORMAL] = gResourceManager->GetTileset("ground32.til");
    m_groundTiles[EDIT_ZOOM_OUT] = gResourceManager->GetTileset("ground16.til");
    m_cloudTiles[EDIT_ZOOM_NORMAL] = gResourceManager->GetTileset("clof32.til");
    m_cloudTiles[EDIT_ZOOM_OUT] = gResourceManager->GetTileset("clof16.til");
    for (i = 0; i < EDIT_MANAGER_TILESET_COUNT; i++)
        m_objectIcons[i][EDIT_ZOOM_NORMAL] =
            m_objectIcons[i][EDIT_ZOOM_OUT] = NULL;
    LoadObjectIcons(TILESET_OBJ32_00, "obj32-00.icn", "obj16-00.icn");
    LoadObjectIcons(TILESET_OBJ32_01, "obj32-01.icn", "obj16-01.icn");
    LoadObjectIcons(TILESET_OBJ32_02, "obj32-02.icn", "obj16-02.icn");
    LoadObjectIcons(TILESET_OBJ32_03, "obj32-03.icn", "obj16-03.icn");
    LoadObjectIcons(TILESET_OBJ32_04, "obj32-04.icn", "obj16-04.icn");
    LoadObjectIcons(TILESET_OBJ32_05, "obj32-05.icn", "obj16-05.icn");
    LoadObjectIcons(TILESET_OBJ32_06, "obj32-06.icn", "obj16-06.icn");
    LoadObjectIcons(TILESET_OBJ32_07, "obj32-07.icn", "obj16-07.icn");
    LoadObjectIcons(TILESET_MTN32, "mtn32.icn", "mtn16.icn");
    LoadObjectIcons(TILESET_TREE32, "tree32.icn", "tree16.icn");
    LoadObjectIcons(TILESET_TOWN32, "town32.icn", "town16.icn");
    LoadObjectIcons(TILESET_RSRC32, "rsrc32.icn", "rsrc16.icn");
    LoadObjectIcons(TILESET_MONS32, "mons32.icn", "mons16.icn");
    LoadObjectIcons(TILESET_ART32, "art32.icn", "art16.icn");
    m_buttons = gResourceManager->GetIcon("buttons.icn");
    m_window->DrawWindow(0);
    DrawRadar(true);
    DrawView(m_viewX, m_viewY);
    UpdateMapView();
    gMouseManager->SetPointer("editor.mse", EDIT_POINTER_DEFAULT);
    gMouseManager->WarpPointer(LOGICAL_SCREEN_WIDTH / 2, 200);
    gMouseManager->ReallyShowPointer();
    gMouseManager->NewUpdate(true);
    m_messageMask = BASE_MANAGER_ACCEPT_EXECUTIVE;
    m_priority = priority;
    m_active = 1;
    strcpy(m_name, "editManager");
    SelectTool(EDIT_TOOL_TERRAIN);
    return BASE_MANAGER_SUCCESS;
}

void editManager::Close(void) {
    i32 i;

    NewMap(false);
    ClearErrors();
    SelectTool(EDIT_TOOL_NONE);
    gWindowManager->RemoveWindow(m_window);
    delete m_window;
    gResourceManager->Dispose(m_groundTiles[EDIT_ZOOM_NORMAL]);
    gResourceManager->Dispose(m_groundTiles[EDIT_ZOOM_OUT]);
    gResourceManager->Dispose(m_cloudTiles[EDIT_ZOOM_NORMAL]);
    gResourceManager->Dispose(m_cloudTiles[EDIT_ZOOM_OUT]);
    for (i = 0; i < EDIT_MANAGER_TILESET_COUNT; i++) {
        gResourceManager->Dispose(m_objectIcons[i][EDIT_ZOOM_NORMAL]);
        gResourceManager->Dispose(m_objectIcons[i][EDIT_ZOOM_OUT]);
    }
    gResourceManager->Dispose(m_buttons);
    gResourceManager->Dispose(m_statusFont);
    gMouseManager->SetPointer(MOUSE_INVALID_CURSOR_FRAME);
    m_active = 0;
}

i16 editManager::Main(tag_message& message) {
    i32 spare1;
    i32 spare2;
    i32 helpIndex;
    editMap* swap;

    if (!(message.type & m_dispatchMask)) {
        if (message.type) {
            message.type = MESSAGE_NONE;
            return MESSAGE_DISPATCH_FORWARD;
        }
        return MESSAGE_DISPATCH_CONTINUE;
    }
    helpIndex = EDIT_BUTTON_HELP_NONE;
    switch (message.type) {
        case MESSAGE_WIDGET:
            switch (message.command) {
                case WIDGET_NOTIFY_DESELECT:
                    if (message.modifiers & MESSAGE_MODIFIER_RIGHT_BUTTON)
                        break;
                    switch (message.id) {
                        case EDIT_CONTROL_TERRAIN:
                            SelectTool(EDIT_TOOL_TERRAIN);
                            break;
                        case EDIT_CONTROL_OBJECTS:
                            SelectTool(EDIT_TOOL_OBJECTS);
                            break;
                        case EDIT_CONTROL_DETAILS:
                            SelectTool(EDIT_TOOL_DETAILS);
                            break;
                        case EDIT_CONTROL_ERASER:
                            SelectTool(EDIT_TOOL_ERASER);
                            break;
                        case EDIT_CONTROL_LOAD:
                            if (!PickMap("", "map", FILE_REQUESTER_LOAD))
                                break;
                            if (LoadMap(m_mapFileName) == BASE_MANAGER_SUCCESS) {
                                m_mapChanged = 0;
                                m_placedX = m_placedY = EDIT_NO_CELL;
                            }
                            m_viewX = m_viewY = 0;
                            m_window->DrawWindow(0);
                            DrawRadar(true);
                            DrawMap();
                            UpdateMapView();
                            break;
                        case EDIT_CONTROL_SAVE:
                            if (!(SaveMap(m_mapFileName))) {
                                sprintf(
                                    gText,
                                    localization::Tr("editor.map.saved"),
                                    gMapHeader->name[0]
                                );
                                NormalDialog(gText, NORMAL_DIALOG_TYPE_OK);
                                m_mapChanged = 0;
                                m_placedX = m_placedY = EDIT_NO_CELL;
                            }
                            break;
                        case EDIT_CONTROL_ZOOM:
                            ToggleZoom();
                            break;
                        case EDIT_CONTROL_QUIT:
                            if (Confirm(localization::Tr("editor.quit.confirm")) == 1)
                                ShutDown(NULL);
                            else
                                return MESSAGE_DISPATCH_CONSUME;
                            break;
                        case EDIT_CONTROL_MAP_INFO:
                            MapDetailsDialog(false);
                            break;
                        case EDIT_CONTROL_RANDOM_MAP:
                            GenerateRandomMap();
                            break;
                        case EDIT_CONTROL_NEW:
                            if (Confirm(localization::Tr("editor.map.new.confirm"))) {
                                ResetArea(0, 0, MAP_CELL_GRID_SIZE, MAP_CELL_GRID_SIZE);
                                NewMap(false);
                                // NewMap frees the extra records the undo copy
                                // still names; the original's Undo brought back
                                // cells pointing at them. The empty map is the
                                // undo state now.
                                SaveUndo();
                                DrawMap();
                                UpdateMapView();
                                DrawRadar(true);
                            }
                            break;
                        case EDIT_CONTROL_UNDO:
                            swap = static_cast<editMap*>(malloc(sizeof(editMap)));
                            memcpy(swap, &m_map, sizeof(editMap));
                            memcpy(&m_map, &m_undoMap, sizeof(editMap));
                            memcpy(&m_undoMap, swap, sizeof(editMap));
                            free(swap);
                            DrawView(m_viewX, m_viewY);
                            UpdateMapView();
                            DrawRadar(true);
                            break;
                        case EDIT_CONTROL_SCROLL_UP:
                            Scroll(0, -1);
                            break;
                        case EDIT_CONTROL_SCROLL_DOWN:
                            Scroll(0, 1);
                            break;
                        case EDIT_CONTROL_SCROLL_RIGHT:
                            Scroll(1, 0);
                            break;
                        case EDIT_CONTROL_SCROLL_LEFT:
                            Scroll(-1, 0);
                            break;
                        case EDIT_CONTROL_SCROLL_UP_LEFT:
                            Scroll(-1, -1);
                            break;
                        case EDIT_CONTROL_SCROLL_UP_RIGHT:
                            Scroll(1, -1);
                            break;
                        case EDIT_CONTROL_SCROLL_DOWN_LEFT:
                            Scroll(-1, 1);
                            break;
                        case EDIT_CONTROL_SCROLL_DOWN_RIGHT:
                            Scroll(1, 1);
                            break;
                    }
                    break;
                case WIDGET_NOTIFY_RIGHT_CLICK:
                    switch (message.id) {
                        case EDIT_CONTROL_SCROLL_UP:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_DOWN:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_RIGHT:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_LEFT:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_UP_LEFT:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_UP_RIGHT:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_DOWN_LEFT:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_SCROLL_DOWN_RIGHT:
                            helpIndex = EDIT_BUTTON_HELP_SCROLL;
                            break;
                        case EDIT_CONTROL_ZOOM:
                            helpIndex = EDIT_BUTTON_HELP_ZOOM;
                            break;
                        case EDIT_CONTROL_UNDO:
                            helpIndex = EDIT_BUTTON_HELP_UNDO;
                            break;
                        case EDIT_CONTROL_MAP_INFO:
                            helpIndex = EDIT_BUTTON_HELP_MAP_INFO;
                            break;
                        case EDIT_CONTROL_NEW:
                            helpIndex = EDIT_BUTTON_HELP_NEW;
                            break;
                        case EDIT_CONTROL_LOAD:
                            helpIndex = EDIT_BUTTON_HELP_LOAD;
                            break;
                        case EDIT_CONTROL_SAVE:
                            helpIndex = EDIT_BUTTON_HELP_SAVE;
                            break;
                        case EDIT_CONTROL_QUIT:
                            helpIndex = EDIT_BUTTON_HELP_QUIT;
                            break;
                        case EDIT_CONTROL_RANDOM_MAP:
                            helpIndex = EDIT_BUTTON_HELP_RANDOM_MAP;
                            break;
                    }
                    if (helpIndex >= 0)
                        NormalDialog(gEditButtonHelp[helpIndex], NORMAL_DIALOG_TYPE_QUICK_VIEW);
                    break;
                case WIDGET_NOTIFY_SELECT:
                    if (message.modifiers & MESSAGE_MODIFIER_RIGHT_BUTTON) {
                        switch (message.id) {
                            case EDIT_CONTROL_RADAR:
                                helpIndex = EDIT_AREA_HELP_RADAR;
                                break;
                            case EDIT_CONTROL_HORIZONTAL_TRACK:
                                helpIndex = EDIT_AREA_HELP_SCROLLING;
                                break;
                            case EDIT_CONTROL_HORIZONTAL_KNOB:
                                helpIndex = EDIT_AREA_HELP_SCROLLING;
                                break;
                            case EDIT_CONTROL_VERTICAL_TRACK:
                                helpIndex = EDIT_AREA_HELP_SCROLLING;
                                break;
                            case EDIT_CONTROL_VERTICAL_KNOB:
                                helpIndex = EDIT_AREA_HELP_SCROLLING;
                                break;
                            case EDIT_CONTROL_TERRAIN:
                                helpIndex = EDIT_AREA_HELP_TERRAIN;
                                break;
                            case EDIT_CONTROL_OBJECTS:
                                helpIndex = EDIT_AREA_HELP_OBJECTS;
                                break;
                            case EDIT_CONTROL_DETAILS:
                                helpIndex = EDIT_AREA_HELP_DETAILS;
                                break;
                            case EDIT_CONTROL_ERASER:
                                helpIndex = EDIT_AREA_HELP_ERASER;
                                break;
                            case EDIT_CONTROL_MAP:
                                helpIndex = EDIT_AREA_HELP_MAP;
                                break;
                        }
                        if (helpIndex >= 0)
                            NormalDialog(gEditAreaHelp[helpIndex], NORMAL_DIALOG_TYPE_QUICK_VIEW);
                    } else {
                        switch (message.id) {
                            case EDIT_CONTROL_RADAR:
                                DoRadar();
                                break;
                            case EDIT_CONTROL_HORIZONTAL_TRACK:
                            case EDIT_CONTROL_HORIZONTAL_KNOB:
                                DoHorizontalKnob();
                                break;
                            case EDIT_CONTROL_VERTICAL_TRACK:
                            case EDIT_CONTROL_VERTICAL_KNOB:
                                DoVerticalKnob();
                                break;
                        }
                    }
                    break;
            }
            return MESSAGE_DISPATCH_CONTINUE;
        case MESSAGE_KEY_DOWN:
            switch (message.keyCode) {
                case INPUT_SCAN_F3:
                    ScatterDetails();
                    DrawMap();
                    UpdateMapView();
                    break;
                case INPUT_SCAN_TAB:
                    SelectTool(((m_tool + 1) % EDIT_TOOL_COUNT));
                    break;
                case INPUT_SCAN_ESCAPE:
                    if (Confirm(localization::Tr("editor.quit.confirm")) == 1)
                        ShutDown(NULL);
                    else
                        return MESSAGE_DISPATCH_CONSUME;
                    break;
            }
            break;
    }
    return MESSAGE_DISPATCH_CONTINUE;
}

void editManager::SaveUndo(void) {
    memcpy(&m_undoMap, &m_map, sizeof(m_undoMap));
}

void editManager::UpdateMapView(void) {
    gWindowManager
        ->UpdateScreenRegion(EDIT_VIEW_LEFT, EDIT_VIEW_TOP, EDIT_VIEW_PIXELS, EDIT_VIEW_PIXELS);
}

void editManager::UpdateCursor(void) {
    DrawRulers(m_viewX, m_viewY, m_cursorX, m_cursorY);
}

void editManager::DrawRulers(i16 viewX, i16 viewY, i16 cursorX, i16 cursorY) {
    i16 mouseX;
    i16 mouseY;
    u8 color;
    char text[8];
    i16 i;

    gMouseManager->MouseCoords(mouseX, mouseY);
    if (mouseX < EDIT_VIEW_LEFT || mouseX >= EDIT_VIEW_LEFT + EDIT_VIEW_PIXELS
        || mouseY < EDIT_VIEW_TOP || mouseY > EDIT_VIEW_TOP + EDIT_VIEW_PIXELS) {
        cursorX = EDIT_NO_CELL;
        cursorY = EDIT_NO_CELL;
    }
    for (i = 0; i < EDIT_RULER_SLOTS; i++) {
        if (!m_zoomedOut && (i & 1))
            continue;
        if (!m_zoomedOut)
            m_buttons->DrawToBuffer(
                i * EDIT_RULER_SLOT_PIXELS + EDIT_VIEW_LEFT,
                0,
                EDIT_FRAME_TOP_RULER_CELL,
                ICON_DRAW_NORMAL,
                ICON_DRAW_OFFSET_FULL
            );
        else
            m_buttons->DrawToBuffer(
                i * EDIT_RULER_SLOT_PIXELS + EDIT_VIEW_LEFT,
                0,
                EDIT_FRAME_ZOOMED_RULER_CELL,
                ICON_DRAW_NORMAL,
                ICON_DRAW_OFFSET_FULL
            );
        sprintf(
            text,
            "%02d",
            viewX + i / (m_zoomedOut ? 1 : EDIT_RULER_SLOTS_PER_CELL)
        );
        if (i / (m_zoomedOut ? 1 : EDIT_RULER_SLOTS_PER_CELL) == cursorX)
            color = EDIT_RULER_CURSOR_COLOR;
        else
            color = EDIT_RULER_TEXT_COLOR;
        m_statusFont->DrawString(
            text,
            i * EDIT_RULER_SLOT_PIXELS
                + (m_zoomedOut ? 0 : EDIT_RULER_CELL_TEXT_OFFSET)
                + EDIT_TOP_RULER_TEXT_X,
            EDIT_TOP_RULER_TEXT_Y,
            color
        );
        if (!m_zoomedOut)
            m_buttons->DrawToBuffer(
                0,
                i * EDIT_RULER_SLOT_PIXELS + EDIT_VIEW_TOP,
                EDIT_FRAME_LEFT_RULER_CELL,
                ICON_DRAW_NORMAL,
                ICON_DRAW_OFFSET_FULL
            );
        else
            m_buttons->DrawToBuffer(
                0,
                i * EDIT_RULER_SLOT_PIXELS + EDIT_VIEW_TOP,
                EDIT_FRAME_ZOOMED_RULER_CELL,
                ICON_DRAW_NORMAL,
                ICON_DRAW_OFFSET_FULL
            );
        sprintf(
            text,
            "%02d",
            viewY + i / (m_zoomedOut ? 1 : EDIT_RULER_SLOTS_PER_CELL)
        );
        if (i / (m_zoomedOut ? 1 : EDIT_RULER_SLOTS_PER_CELL) == cursorY)
            color = EDIT_RULER_CURSOR_COLOR;
        else
            color = EDIT_RULER_TEXT_COLOR;
        m_statusFont->DrawString(
            text,
            EDIT_LEFT_RULER_TEXT_X,
            i * EDIT_RULER_SLOT_PIXELS
                + (m_zoomedOut ? 0 : EDIT_RULER_CELL_TEXT_OFFSET)
                + EDIT_LEFT_RULER_TEXT_Y,
            color
        );
    }
    gWindowManager->UpdateScreenRegion(EDIT_VIEW_LEFT, 0, EDIT_VIEW_PIXELS, EDIT_VIEW_TOP);
    gWindowManager->UpdateScreenRegion(0, EDIT_VIEW_TOP, EDIT_VIEW_LEFT, EDIT_VIEW_PIXELS);
}

void editManager::ScreenToCell(i16& x, i16& y) {
    x -= EDIT_VIEW_LEFT;
    y -= EDIT_VIEW_TOP;
    switch (m_zoomedOut) {
        case EDIT_ZOOM_NORMAL:
            x /= EDIT_VIEW_CELL_PIXELS;
            y /= EDIT_VIEW_CELL_PIXELS;
            if (x > EDIT_VIEW_CELLS - 1)
                x = EDIT_VIEW_CELLS - 1;
            if (x < 0)
                x = 0;
            if (y > EDIT_VIEW_CELLS - 1)
                y = EDIT_VIEW_CELLS - 1;
            if (y < 0)
                y = 0;
            break;
        case EDIT_ZOOM_OUT:
            x /= EDIT_VIEW_ZOOMED_CELL_PIXELS;
            y /= EDIT_VIEW_ZOOMED_CELL_PIXELS;
            if (x > EDIT_VIEW_ZOOMED_CELLS - 1)
                x = EDIT_VIEW_ZOOMED_CELLS - 1;
            if (x < 0)
                x = 0;
            if (y > EDIT_VIEW_ZOOMED_CELLS - 1)
                y = EDIT_VIEW_ZOOMED_CELLS - 1;
            if (y < 0)
                y = 0;
            break;
    }
}

void editManager::DrawMap(void) {
    DrawView(m_viewX, m_viewY);
}

void editManager::DrawView(i16 viewX, i16 viewY) {
    i32 lineWidth;
    i32 cx;
    i32 cy;
    i32 cellPixels;
    i32 numCells;
    i32 savedZoom;

    savedZoom = m_zoomedOut;
    if (gGeneratingUnseen)
        m_zoomedOut = EDIT_ZOOM_NORMAL;
    numCells = m_zoomedOut ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS;
    for (cy = 0; cy < numCells; cy++)
        for (cx = 0; cx < numCells; cx++)
            DrawCell(viewX + cx, viewY + cy, cx, cy, EDIT_DRAW_ALL);
    m_animationFrame++;
    m_animationFrame %= UPDATE_FRAME_CYCLE;
    cellPixels = m_zoomedOut ? EDIT_VIEW_ZOOMED_CELL_PIXELS
                                                       : EDIT_VIEW_CELL_PIXELS;
    lineWidth = m_zoomedOut ? 1 : EDIT_SELECTION_LINE_WIDTH;
    if (gSelectionX >= 0) {
        gSelectionColor = gMonoColorMap[EDIT_SELECTION_COLOR];
        FillBitmapArea(
            gWindowManager->m_screen,
            (gSelectionX - viewX) * cellPixels + EDIT_VIEW_LEFT,
            (gSelectionY - viewY) * cellPixels + EDIT_VIEW_TOP,
            lineWidth,
            gSelectionHeight * cellPixels - 1,
            gSelectionColor
        );
        FillBitmapArea(
            gWindowManager->m_screen,
            (gSelectionX - viewX) * cellPixels + EDIT_VIEW_LEFT,
            (gSelectionY - viewY) * cellPixels + EDIT_VIEW_TOP,
            gSelectionWidth * cellPixels - 1,
            lineWidth,
            gSelectionColor
        );
        FillBitmapArea(
            gWindowManager->m_screen,
            (gSelectionX - viewX + gSelectionWidth) * cellPixels + EDIT_VIEW_LEFT - lineWidth,
            (gSelectionY - viewY) * cellPixels + EDIT_VIEW_TOP,
            lineWidth,
            gSelectionHeight * cellPixels - 1,
            gSelectionColor
        );
        FillBitmapArea(
            gWindowManager->m_screen,
            (gSelectionX - viewX) * cellPixels + EDIT_VIEW_LEFT,
            (gSelectionY - viewY + gSelectionHeight) * cellPixels + EDIT_VIEW_TOP - lineWidth,
            gSelectionWidth * cellPixels - 1,
            lineWidth,
            gSelectionColor
        );
    }
    m_zoomedOut = savedZoom;
}

void editManager::DrawRadar(b32) {
    u8 color;
    i16 x;
    i16 y;
    icon* buttonsIcon;

    buttonsIcon = gResourceManager->GetIcon("buttons.icn");
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            if (m_map.cells[x][y].m_objectIndex != MAP_CELL_NO_FRAME) {
                switch ((m_map.cells[x][y].m_objectTileset & MAP_CELL_TILESET_MASK)) {
                    case TILESET_MTN32:
                    case TILESET_TREE32:
                        color = gRadarTerrainColor[(m_map.cells[x][y].m_tileIndex / MAP_CELL_TILES_PER_TERRAIN)]
                                + RADAR_TERRAIN_SHADE;
                        break;
                    case TILESET_TOWN32:
                        color = EDIT_RADAR_TOWN_COLOR;
                        break;
                    case TILESET_RSRC32:
                        color = EDIT_RADAR_RESOURCE_COLOR;
                        break;
                    default:
                        color = gRadarTerrainColor[(m_map.cells[x][y].m_tileIndex / MAP_CELL_TILES_PER_TERRAIN)];
                        break;
                }
            } else {
                color = gRadarTerrainColor[(m_map.cells[x][y].m_tileIndex / MAP_CELL_TILES_PER_TERRAIN)];
            }
            if (gGeneratingUnseen)
                color = EDIT_RADAR_UNSEEN_COLOR;
            buttonsIcon->FillToBuffer(
                x * RADAR_CELL_PIXELS + RADAR_LEFT,
                y * RADAR_CELL_PIXELS + RADAR_TOP,
                EDIT_FRAME_RADAR_CELL,
                color,
                ICON_DRAW_NORMAL,
                ICON_DRAW_OFFSET_FULL
            );
        }
    }
    buttonsIcon->FillToBuffer(
        m_viewX * RADAR_CELL_PIXELS + RADAR_LEFT,
        m_viewY * RADAR_CELL_PIXELS + RADAR_TOP,
        m_zoomedOut ? EDIT_FRAME_RADAR_ZOOMED_VIEW
                                              : EDIT_FRAME_RADAR_VIEW,
        RADAR_VIEWPORT_COLOR,
        ICON_DRAW_NORMAL,
        ICON_DRAW_OFFSET_FULL
    );
    gResourceManager->Dispose(buttonsIcon);
    gWindowManager->UpdateScreenRegion(RADAR_LEFT, RADAR_TOP, RADAR_SIZE, RADAR_SIZE);
    UpdateKnobs(1);
    UpdateCursor();
}

void editManager::DrawCell(i16 x, i16 y, i16 column, i16 row, u8 layers) {
    u8 tileset;
    u16 groundFrame;
    i16 screenX;
    i16 screenY;
    mapCell* cell;

    cell = &m_map.cells[x][y];
    screenX = column
                  * (m_zoomedOut ? EDIT_VIEW_ZOOMED_CELL_PIXELS
                                                           : EDIT_VIEW_CELL_PIXELS)
              + EDIT_VIEW_LEFT;
    screenY = row
                  * (m_zoomedOut ? EDIT_VIEW_ZOOMED_CELL_PIXELS
                                                           : EDIT_VIEW_CELL_PIXELS)
              + EDIT_VIEW_TOP;
    if (gGeneratingUnseen) {
        if (layers & EDIT_DRAW_OVERLAY)
            TileToBitmap(
                m_cloudTiles[m_zoomedOut],
                (x + y) & EDIT_CLOUD_TILE_MASK,
                gWindowManager->m_screen,
                screenX,
                screenY
            );
        return;
    }
    if (layers & EDIT_DRAW_GROUND) {
        groundFrame = cell->m_flags;
        groundFrame <<= MAP_CELL_GROUND_FLIP_SHIFT;
        groundFrame |= cell->m_tileIndex & 0xff;
        TileToBitmap(
            m_groundTiles[m_zoomedOut],
            groundFrame,
            gWindowManager->m_screen,
            screenX,
            screenY
        );
    }
    if (layers & EDIT_DRAW_OBJECT) {
        if (cell->m_objectIndex != MAP_CELL_NO_FRAME) {
            tileset = (cell->m_objectTileset & MAP_CELL_TILESET_MASK);
            IconToBitmap(
                m_objectIcons[tileset][m_zoomedOut],
                gWindowManager->m_screen,
                screenX,
                screenY,
                cell->m_objectIndex,
                ICON_DRAW_OFFSET_FULL
            );
            if (cell->m_flags & MAP_CELL_OBJECT_ANIMATED)
                IconToBitmap(
                    m_objectIcons[tileset][m_zoomedOut],
                    gWindowManager->m_screen,
                    screenX,
                    screenY,
                    cell->m_objectIndex + m_animationFrame + 1,
                    ICON_DRAW_OFFSET_FULL
                );
        }
        if (cell->m_flags & MAP_CELL_OBJECT_EXTRA)
            IconToBitmap(
                m_objectIcons[TILESET_RSRC32][m_zoomedOut],
                gWindowManager->m_screen,
                screenX,
                screenY,
                cell->m_extraFrame,
                ICON_DRAW_OFFSET_FULL
            );
    }
    if (layers & EDIT_DRAW_OVERLAY) {
        if (cell->m_overlayIndex != MAP_CELL_NO_FRAME) {
            tileset = (cell->m_overlayTileset & MAP_CELL_TILESET_MASK);
            IconToBitmap(
                m_objectIcons[tileset][m_zoomedOut],
                gWindowManager->m_screen,
                screenX,
                screenY,
                cell->m_overlayIndex,
                ICON_DRAW_OFFSET_FULL
            );
            if (cell->m_flags & MAP_CELL_OVERLAY_ANIMATED)
                IconToBitmap(
                    m_objectIcons[tileset][m_zoomedOut],
                    gWindowManager->m_screen,
                    screenX,
                    screenY,
                    cell->m_overlayIndex + m_animationFrame + 1,
                    ICON_DRAW_OFFSET_FULL
                );
        }
    }
}

void editManager::ToggleZoom(void) {
    if (!m_zoomedOut) {
        m_zoomedOut = EDIT_ZOOM_OUT;
        Scroll(-10, -10);
    } else {
        m_zoomedOut = EDIT_ZOOM_NORMAL;
        Scroll(10, 10);
    }
    DrawView(m_viewX, m_viewY);
    DrawRadar(true);
    UpdateMapView();
}

void editManager::SelectTool(i16 tool) {
    i32 i;
    tag_message msg;

    if (m_tool == tool)
        return;
    if (m_toolManager) {
        gExec->RemoveManager(m_toolManager);
        // baseManager has no virtual destructor; the original deleted the
        // tool through it. Each tool is deleted as what it was created as.
        switch (m_tool) {
            case EDIT_TOOL_TERRAIN:
                delete static_cast<terrainManager*>(m_toolManager);
                break;
            case EDIT_TOOL_OBJECTS:
                delete static_cast<overlayManager*>(m_toolManager);
                break;
            case EDIT_TOOL_DETAILS:
                delete static_cast<eventsManager*>(m_toolManager);
                break;
            case EDIT_TOOL_ERASER:
                delete static_cast<clearManager*>(m_toolManager);
                break;
        }
        m_toolManager = NULL;
    }
    for (i = EDIT_TOOL_TERRAIN; i < EDIT_TOOL_COUNT; i++) {
        msg.type = MESSAGE_WIDGET;
        msg.id = i + EDIT_CONTROL_TERRAIN;
        msg.command = WIDGET_COMMAND_SET_FRAME;
        msg.value = (i == tool) + i * EDIT_FRAMES_PER_TOOL_BUTTON
                    + EDIT_FRAME_TOOL_BUTTONS;
        m_window->BroadcastMessage(msg);
    }
    switch (tool) {
        case EDIT_TOOL_TERRAIN:
            m_toolManager = new terrainManager;
            break;
        case EDIT_TOOL_OBJECTS:
            m_toolManager = new overlayManager;
            break;
        case EDIT_TOOL_DETAILS:
            m_toolManager = new eventsManager;
            break;
        case EDIT_TOOL_ERASER:
            m_toolManager = new clearManager;
            break;
    }
    if (m_toolManager) {
        if (!(gExec->AddManager(m_toolManager, BASE_MANAGER_PRIORITY_UNASSIGNED))) {
            m_tool = tool;
        } else {
            m_toolManager = NULL;
            m_tool = EDIT_TOOL_NONE;
        }
    } else {
        m_tool = EDIT_TOOL_NONE;
    }
    m_window->DrawWindow();
}

void editManager::Scroll(i16 dx, i16 dy) {
    m_viewX += dx;
    if (m_viewX < 0)
        m_viewX = 0;
    if (m_viewX
        > MAP_CELL_GRID_SIZE
              - (m_zoomedOut ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS))
        m_viewX =
            MAP_CELL_GRID_SIZE
            - (m_zoomedOut ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS);
    m_viewY += dy;
    if (m_viewY < 0)
        m_viewY = 0;
    if (m_viewY
        > MAP_CELL_GRID_SIZE
              - (m_zoomedOut ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS))
        m_viewY =
            MAP_CELL_GRID_SIZE
            - (m_zoomedOut ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS);
    DrawView(m_viewX, m_viewY);
    UpdateMapView();
    DrawRadar(true);
}

// The knobs' tracks span EDIT_KNOB_FIRST to EDIT_KNOB_LAST, the first view
// origin to the last.
void editManager::UpdateKnobs(i16 update) {
    double scaleX;
    double scaleY;
    i16 xPos;
    i16 yPos;

    scaleX =
        static_cast<double>(EDIT_KNOB_LAST - EDIT_KNOB_FIRST)
        / ((m_zoomedOut ? EDIT_VIEW_ZOOMED_ORIGINS : EDIT_VIEW_ORIGINS) - 1);
    scaleY =
        static_cast<double>(EDIT_KNOB_LAST - EDIT_KNOB_FIRST)
        / ((m_zoomedOut ? EDIT_VIEW_ZOOMED_ORIGINS : EDIT_VIEW_ORIGINS) - 1);
    xPos = m_viewX * scaleX;
    yPos = m_viewY * scaleY;
    m_horizontalKnob->m_x = xPos + EDIT_KNOB_FIRST;
    m_verticalKnob->m_y = yPos + EDIT_KNOB_FIRST;
    m_window->DrawWindow(update, EDIT_CONTROL_HORIZONTAL_TRACK, EDIT_CONTROL_SCROLL_DOWN_RIGHT);
}

void editManager::PaintGround(i16 column, i16 row, i16 width, i16 height, i16 terrain) {
    i16 startY;
    i16 startX;
    i32 redrawHeight;
    i32 j;
    i32 cellPixels;
    i32 redrawTop;
    i32 i;
    i32 redrawLeft;
    i32 redrawWidth;

    startX = m_viewX + column;
    startY = m_viewY + row;
    cellPixels =
        m_zoomedOut == EDIT_ZOOM_OUT ? EDIT_VIEW_ZOOMED_CELL_PIXELS : EDIT_VIEW_CELL_PIXELS;
    gEditManager->ClearArea(startX, startY, width, height, EDIT_CLEAR_ALL, false);
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            m_map.cells[startX + i][startY + j].m_tileIndex = terrain * MAP_CELL_TILES_PER_TERRAIN;
            if (column + i
                    < (m_zoomedOut == EDIT_ZOOM_OUT ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS)
                && row + j
                       < (m_zoomedOut == EDIT_ZOOM_OUT ? EDIT_VIEW_ZOOMED_CELLS : EDIT_VIEW_CELLS))
                DrawCell(startX + i, startY + j, column + i, row + j, EDIT_DRAW_ALL);
        }
    }
    redrawLeft = column * cellPixels + EDIT_VIEW_LEFT;
    redrawWidth = width * cellPixels;
    if (redrawLeft + redrawWidth > LOGICAL_SCREEN_WIDTH - 1)
        redrawWidth = LOGICAL_SCREEN_WIDTH - 1 - redrawLeft;
    redrawTop = row * cellPixels + EDIT_VIEW_TOP;
    redrawHeight = height * cellPixels;
    if (redrawTop + redrawHeight > LOGICAL_SCREEN_HEIGHT - 1)
        redrawHeight = LOGICAL_SCREEN_HEIGHT - 1 - redrawTop;
    gWindowManager->UpdateScreenRegion(redrawLeft, redrawTop, redrawWidth, redrawHeight);
    DrawRadar(true);
}

void editManager::FillGround(i16 x, i16 y, i16 width, i16 height, i16 terrain) {
    i32 i;
    i32 j;

    gEditManager->ClearArea(x, y, width, height, EDIT_CLEAR_ALL, false);
    for (i = x; i < x + width; i++) {
        for (j = y; j < y + height; j++) {
            m_map.cells[i][j].m_tileIndex =
                terrain * MAP_CELL_TILES_PER_TERRAIN + Random(0, TERRAIN_TILE_VARIANT_COUNT - 1);
            m_map.cells[i][j].m_flags &= ~(MAP_CELL_OVERLAY_EXTRA | MAP_CELL_HERO_CURSOR);
        }
    }
}

void SetTileVariant(mapCell* cell, i32 firstTile) {
    if (cell->m_objectTileset
        && cell->m_tileIndex / MAP_CELL_TILES_PER_TERRAIN != firstTile / MAP_CELL_TILES_PER_TERRAIN)
        return;
    if (cell->m_tileIndex < firstTile || cell->m_tileIndex >= firstTile + TERRAIN_TILE_VARIANT_COUNT
        || gVaryTiles)
        cell->m_tileIndex = firstTile + Random(0, TERRAIN_TILE_VARIANT_COUNT - 1);
}

// The terrain of a cell beside another. Beyond the edges of the map that is
// `outside`.
static i32 TerrainBeside(const editMap& map, i32 x, i32 y, i32 outside) {
#if HOMM1_FIX_BUGS
    if (x >= MAP_CELL_GRID_SIZE || y >= MAP_CELL_GRID_SIZE)
        return outside;
#else
    // The original looked one cell past the edges. Below a column that is the
    // top of the next one. Past the last column it is the table of the objects'
    // numbers, where a cell without an object reads as water.
    static_cast<void>(outside);
    if (x * MAP_CELL_GRID_SIZE + y >= MAP_CELL_GRID_SIZE * MAP_CELL_GRID_SIZE)
        return TERRAIN_WATER;
#endif
    return CELL_TERRAIN(&map.cells[0][0] + x * MAP_CELL_GRID_SIZE + y);
}

void editManager::BlendTerrain(
    i16 terrain,
    u8,
    u8 fromUndo,
    u8 skipBorders,
    u8 skipFill
) {
    u8 east;
    u8 ne;
    i32 terrainBase;
    i32 surrounding;
    u8 nw;
    i16 x;
    u8 se;
    i16 y;
    u8 south;
    u8 north;
    u8 sw;
    u8 west;
    mapCell* cell;
    i32 thisTerrain;

    surrounding = TERRAIN_WATER;
    if (skipFill)
        goto borders;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            if ((m_map.cells[x][y].m_tileIndex / MAP_CELL_TILES_PER_TERRAIN)
                == terrain) {
                north = south = east = west = nw = ne = sw = se = 0;
                if (y == 0 || CELL_TERRAIN(&m_map.cells[x][y - 1]) == terrain)
                    north = 1;
                else
                    surrounding = CELL_TERRAIN(&m_map.cells[x][y - 1]);
                if (TerrainBeside(m_map, x, y + 1, terrain) == terrain)
                    south = 1;
                else
                    surrounding = TerrainBeside(m_map, x, y + 1, terrain);
                if (TerrainBeside(m_map, x + 1, y, terrain) == terrain)
                    east = 1;
                else
                    surrounding = TerrainBeside(m_map, x + 1, y, terrain);
                if (x == 0 || CELL_TERRAIN(&m_map.cells[x - 1][y]) == terrain)
                    west = 1;
                else
                    surrounding = CELL_TERRAIN(&m_map.cells[x - 1][y]);
                if (!((north && west) || (north && east) || (south && west) || (south && east))) {
                    if (fromUndo)
                        m_map.cells[x][y].m_tileIndex =
                            (CELL_TERRAIN(&m_undoMap.cells[x][y]))
                            * MAP_CELL_TILES_PER_TERRAIN;
                    else
                        m_map.cells[x][y].m_tileIndex =
                            surrounding * MAP_CELL_TILES_PER_TERRAIN;
                }
                if (x == 0 || y == 0 || CELL_TERRAIN(&m_map.cells[x - 1][y - 1]) == terrain)
                    nw = 1;
                else
                    surrounding = CELL_TERRAIN(&m_map.cells[x - 1][y - 1]);
                if (x == 0 || TerrainBeside(m_map, x - 1, y + 1, terrain) == terrain)
                    sw = 1;
                else
                    surrounding = TerrainBeside(m_map, x - 1, y + 1, terrain);
                if (TerrainBeside(m_map, x + 1, y + 1, terrain) == terrain)
                    se = 1;
                else
                    surrounding = TerrainBeside(m_map, x + 1, y + 1, terrain);
                if (y == 0 || TerrainBeside(m_map, x + 1, y - 1, terrain) == terrain)
                    ne = 1;
                else
                    // The original takes the south-east cell here.
                    surrounding = TerrainBeside(m_map, x + 1, y + 1, surrounding);
                if (!((north && ne && east) || (north && nw && west) || (south && se && east)
                      || (south && sw && west))
                    && !m_map.cells[x][y].m_objectTileset) {
                    if (fromUndo)
                        m_map.cells[x][y].m_tileIndex =
                            (CELL_TERRAIN(&m_undoMap.cells[x][y]))
                            * MAP_CELL_TILES_PER_TERRAIN;
                    else
                        m_map.cells[x][y].m_tileIndex =
                            surrounding * MAP_CELL_TILES_PER_TERRAIN;
                }
            }
        }
    }
borders:
    if (skipBorders)
        return;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            thisTerrain =
                (cell->m_tileIndex / MAP_CELL_TILES_PER_TERRAIN);
            terrainBase = thisTerrain * MAP_CELL_TILES_PER_TERRAIN;
            north = south = east = west = 0;
            if (thisTerrain != TERRAIN_DIRT) {
                if (y > 0 && CELL_TERRAIN(&m_map.cells[x][y - 1]) != thisTerrain)
                    north = 1;
                if (y < MAP_CELL_GRID_SIZE - 1
                    && CELL_TERRAIN(&m_map.cells[x][y + 1]) != thisTerrain)
                    south = 1;
                if (x < MAP_CELL_GRID_SIZE - 1
                    && CELL_TERRAIN(&m_map.cells[x + 1][y]) != thisTerrain)
                    east = 1;
                if (x > 0 && CELL_TERRAIN(&m_map.cells[x - 1][y]) != thisTerrain)
                    west = 1;
                cell->m_flags &= ~(MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL);
                if (north) {
                    if (west) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_CORNER)
                        );
                        cell->m_flags |= MAP_CELL_GROUND_FLIP_HORIZONTAL;
                    } else if (east) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_CORNER)
                        );
                    } else {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EDGE)
                        );
                    }
                } else if (south) {
                    if (west) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_CORNER)
                        );
                        cell->m_flags |=
                            MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL;
                    } else if (east) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_CORNER)
                        );
                        cell->m_flags |= MAP_CELL_GROUND_FLIP_VERTICAL;
                    } else {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EDGE)
                        );
                        cell->m_flags |= MAP_CELL_GROUND_FLIP_VERTICAL;
                    }
                } else if (west) {
                    SetTileVariant(cell, terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_EAST_EDGE));
                    cell->m_flags |= MAP_CELL_GROUND_FLIP_HORIZONTAL;
                } else if (east) {
                    SetTileVariant(cell, terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_EAST_EDGE));
                }
                if (!(north | south | east | west)) {
                    if (x > 0 && y > 0 && CELL_TERRAIN(&m_map.cells[x - 1][y - 1]) != thisTerrain)
                        north = 1;
                    if (x < MAP_CELL_GRID_SIZE - 1 && y < MAP_CELL_GRID_SIZE - 1
                        && CELL_TERRAIN(&m_map.cells[x + 1][y + 1]) != thisTerrain)
                        south = 1;
                    if (x < MAP_CELL_GRID_SIZE - 1 && y > 0
                        && CELL_TERRAIN(&m_map.cells[x + 1][y - 1]) != thisTerrain)
                        east = 1;
                    if (x > 0 && y < MAP_CELL_GRID_SIZE - 1
                        && CELL_TERRAIN(&m_map.cells[x - 1][y + 1]) != thisTerrain)
                        west = 1;
                    if (north) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_INNER_CORNER)
                        );
                        cell->m_flags |= MAP_CELL_GROUND_FLIP_HORIZONTAL;
                    } else if (south) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_INNER_CORNER)
                        );
                        cell->m_flags |= MAP_CELL_GROUND_FLIP_VERTICAL;
                    } else if (east) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_INNER_CORNER)
                        );
                    } else if (west) {
                        SetTileVariant(
                            cell,
                            terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_NORTH_EAST_INNER_CORNER)
                        );
                        cell->m_flags |=
                            MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL;
                    } else {
                        SetTileVariant(cell, terrainBase + EDIT_TILE_RUN_FIRST(EDIT_TILE_PLAIN));
                    }
                }
            }
        }
    }
}

void editManager::DoRadar(void) {
    tag_message input;
    i16 x;
    tag_message mouseMove;
    i16 y;

    gMouseManager->MouseCoords(x, y);
    if (x < RADAR_LEFT || x > RADAR_RIGHT || y < RADAR_TOP || y > RADAR_BOTTOM)
        return;
    x = (x - RADAR_LEFT) / RADAR_CELL_PIXELS;
    y = (y - RADAR_TOP) / RADAR_CELL_PIXELS;
    switch (m_zoomedOut) {
        case EDIT_ZOOM_OUT:
            m_viewX = x - EDIT_VIEW_ZOOMED_CENTER;
            if (m_viewX + EDIT_VIEW_ZOOMED_CELLS > MAP_CELL_GRID_SIZE)
                m_viewX = MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS;
            m_viewY = y - EDIT_VIEW_ZOOMED_CENTER;
            if (m_viewY + EDIT_VIEW_ZOOMED_CELLS > MAP_CELL_GRID_SIZE)
                m_viewY = MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS;
            break;
        case EDIT_ZOOM_NORMAL:
            m_viewX = x - EDIT_VIEW_CENTER;
            if (m_viewX + EDIT_VIEW_CELLS > MAP_CELL_GRID_SIZE)
                m_viewX = MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS;
            m_viewY = y - EDIT_VIEW_CENTER;
            if (m_viewY + EDIT_VIEW_CELLS > MAP_CELL_GRID_SIZE)
                m_viewY = MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS;
            break;
    }
    if (m_viewX < 0)
        m_viewX = 0;
    if (m_viewY < 0)
        m_viewY = 0;
    DrawMap();
    DrawRadar(true);
    UpdateMapView();
    input = gInputManager->GetEvent();
    while (!IS_BUTTON_RELEASE_MESSAGE(input.type)) {
        Process1WindowsMessage();
        if (input.type == MESSAGE_MOUSE_MOVE) {
            while (input.type == MESSAGE_MOUSE_MOVE) {
                mouseMove = input;
                input = gInputManager->GetEvent();
            }
            gMouseManager->Main(mouseMove);
            x = (mouseMove.x - RADAR_LEFT) / RADAR_CELL_PIXELS;
            y = (mouseMove.y - RADAR_TOP) / RADAR_CELL_PIXELS;
            switch (m_zoomedOut) {
                case EDIT_ZOOM_OUT:
                    m_viewX = x - EDIT_VIEW_ZOOMED_CENTER;
                    if (m_viewX + EDIT_VIEW_ZOOMED_CELLS > MAP_CELL_GRID_SIZE)
                        m_viewX = MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS;
                    m_viewY = y - EDIT_VIEW_ZOOMED_CENTER;
                    if (m_viewY + EDIT_VIEW_ZOOMED_CELLS > MAP_CELL_GRID_SIZE)
                        m_viewY = MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS;
                    break;
                case EDIT_ZOOM_NORMAL:
                    m_viewX = x - EDIT_VIEW_CENTER;
                    if (m_viewX + EDIT_VIEW_CELLS > MAP_CELL_GRID_SIZE)
                        m_viewX = MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS;
                    m_viewY = y - EDIT_VIEW_CENTER;
                    if (m_viewY + EDIT_VIEW_CELLS > MAP_CELL_GRID_SIZE)
                        m_viewY = MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS;
                    break;
            }
            if (m_viewX < 0)
                m_viewX = 0;
            if (m_viewY < 0)
                m_viewY = 0;
            DrawMap();
            DrawRadar(true);
            UpdateMapView();
        } else {
            input = gInputManager->GetEvent();
        }
    }
}

void editManager::DoHorizontalKnob(void) {
    double scale;
    tag_message latest;
    i16 x;
    tag_message message;
    i16 y;
    i16 newX;

    gMouseManager->SetCursorShape(EDIT_CURSOR_HORIZONTAL_DRAG);
    scale =
        static_cast<double>(EDIT_KNOB_LAST - EDIT_KNOB_FIRST)
        / ((m_zoomedOut ? EDIT_VIEW_ZOOMED_ORIGINS : EDIT_VIEW_ORIGINS) - 1);
    gMouseManager->MouseCoords(x, y);
    gInputManager->Flush();
    message.type = MESSAGE_MOUSE_MOVE;
    message.x = x;
    message.y = y;
    while (!IS_BUTTON_RELEASE_MESSAGE(message.type)) {
        Process1WindowsMessage();
        if (message.type == MESSAGE_MOUSE_MOVE) {
            latest = message;
            while (message.type == MESSAGE_MOUSE_MOVE) {
                latest = message;
                message = gInputManager->GetEvent();
            }
            if (latest.x < EDIT_KNOB_FIRST)
                latest.x = EDIT_KNOB_FIRST;
            if (latest.x > EDIT_KNOB_LAST)
                latest.x = EDIT_KNOB_LAST;
            gMouseManager->Main(latest);
            m_horizontalKnob->m_x = latest.x;
            newX = latest.x;
            newX = (newX - EDIT_KNOB_FIRST) / scale;
            if (m_viewX != newX) {
                if (newX
                    > (m_zoomedOut
                           ? MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS
                           : MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS))
                    newX = m_zoomedOut
                               ? MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS
                               : MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS;
                if (newX < 0)
                    newX = 0;
                m_viewX = newX;
                DrawMap();
                UpdateMapView();
                DrawRadar(true);
            }
        } else {
            message = gInputManager->GetEvent();
        }
    }
    gMouseManager->SetCursorShape(EDIT_CURSOR_NORMAL);
    m_horizontalKnob->m_flags &= ~WIDGET_FLAG_SELECTED;
    m_horizontalTrack->m_flags &= ~WIDGET_FLAG_SELECTED;
}

void editManager::DoVerticalKnob(void) {
    double scale;
    tag_message latest;
    i16 x;
    tag_message message;
    i16 y;
    i16 newY;

    gMouseManager->SetCursorShape(EDIT_CURSOR_VERTICAL_DRAG);
    scale =
        static_cast<double>(EDIT_KNOB_LAST - EDIT_KNOB_FIRST)
        / ((m_zoomedOut ? EDIT_VIEW_ZOOMED_ORIGINS : EDIT_VIEW_ORIGINS) - 1);
    gMouseManager->MouseCoords(x, y);
    gInputManager->Flush();
    message.type = MESSAGE_MOUSE_MOVE;
    message.x = x;
    message.y = y;
    while (!IS_BUTTON_RELEASE_MESSAGE(message.type)) {
        Process1WindowsMessage();
        if (message.type == MESSAGE_MOUSE_MOVE) {
            latest = message;
            while (message.type == MESSAGE_MOUSE_MOVE) {
                latest = message;
                message = gInputManager->GetEvent();
            }
            if (latest.y < EDIT_KNOB_FIRST)
                latest.y = EDIT_KNOB_FIRST;
            if (latest.y > EDIT_KNOB_LAST)
                latest.y = EDIT_KNOB_LAST;
            gMouseManager->Main(latest);
            m_verticalKnob->m_y = latest.y;
            newY = latest.y;
            newY = (newY - EDIT_KNOB_FIRST) / scale;
            if (m_viewY != newY) {
                if (newY
                    > (m_zoomedOut
                           ? MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS
                           : MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS))
                    newY = m_zoomedOut
                               ? MAP_CELL_GRID_SIZE - EDIT_VIEW_ZOOMED_CELLS
                               : MAP_CELL_GRID_SIZE - EDIT_VIEW_CELLS;
                if (newY < 0)
                    newY = 0;
                m_viewY = newY;
                DrawMap();
                UpdateMapView();
                DrawRadar(true);
            }
        } else {
            message = gInputManager->GetEvent();
        }
    }
    gMouseManager->SetCursorShape(EDIT_CURSOR_NORMAL);
    m_verticalKnob->m_flags &= ~WIDGET_FLAG_SELECTED;
    m_verticalTrack->m_flags &= ~WIDGET_FLAG_SELECTED;
}

void editManager::SetCellSound(i16 x, i16 y) {
    mapCell* cell;

    cell = &m_map.cells[x][y];
    m_mapSounds[x][y] = EDIT_MAP_SOUND_NONE;
    if (cell->m_tileIndex < MAP_CELL_TILES_PER_TERRAIN
        && cell->m_tileIndex > TERRAIN_TILE_VARIANT_COUNT - 1)
        m_mapSounds[x][y] = MAP_SOUND_COAST;
    switch (MAP_TRIGGER_OBJECT(cell->m_triggerType)) {
        case MAP_OBJECT_BUOY:
            m_mapSounds[x][y] = MAP_SOUND_BUOY;
            break;
        case MAP_OBJECT_SHIPWRECK:
            m_mapSounds[x][y] = MAP_SOUND_SHIPWRECK;
            break;
        case MAP_OBJECT_WHIRLPOOL:
            m_mapSounds[x][y] = MAP_SOUND_WHIRLPOOL;
            break;
        case MAP_OBJECT_RANKING_SHRINE:
            if (cell->m_triggerType & MAP_TRIGGER_EVENT)
                m_mapSounds[x][y] = MAP_SOUND_RANKING_SHRINE;
            break;
        case MAP_OBJECT_STONE_LITHS:
            m_mapSounds[x][y] = MAP_SOUND_STONE_LITHS;
            break;
        case MAP_OBJECT_ALCHEMIST_LAB:
            if (cell->m_objectIndex == EDIT_SOUND_ALCHEMIST_FRAME_A
                || cell->m_objectIndex == EDIT_SOUND_ALCHEMIST_FRAME_B
                || cell->m_objectIndex == EDIT_SOUND_ALCHEMIST_FRAME_C)
                m_mapSounds[x][y] = MAP_SOUND_ALCHEMIST_LAB;
            break;
        case MAP_OBJECT_WATERWHEEL:
            if (cell->m_objectIndex == EDIT_SOUND_WATERWHEEL_FRAME_A
                || cell->m_objectIndex == EDIT_SOUND_WATERWHEEL_FRAME_B)
                m_mapSounds[x][y] = MAP_SOUND_WATERWHEEL;
            else if (cell->m_objectIndex == EDIT_SOUND_WATERWHEEL_LOOP_14_FRAME)
                m_mapSounds[x][y] = MAP_SOUND_LOOP_14;
            break;
        case MAP_OBJECT_CAMPFIRE:
            m_mapSounds[x][y] = MAP_SOUND_CAMPFIRE;
            break;
        case MAP_OBJECT_WINDMILL:
            m_mapSounds[x][y] = MAP_SOUND_WINDMILL;
            break;
        case MAP_OBJECT_FOUNTAIN:
            m_mapSounds[x][y] = MAP_SOUND_FOUNTAIN;
            break;
        case MAP_OBJECT_MINE:
            if (cell->m_triggerType & MAP_TRIGGER_EVENT)
                m_mapSounds[x][y] = MAP_SOUND_MINE;
            break;
        case MAP_OBJECT_SAWMILL:
            if (cell->m_objectIndex != MAP_CELL_NO_FRAME)
                m_mapSounds[x][y] = MAP_SOUND_SAWMILL;
            break;
        case MAP_OBJECT_DAEMON_CAVE:
            if (cell->m_triggerType & MAP_TRIGGER_EVENT)
                m_mapSounds[x][y] = MAP_SOUND_DAEMON_CAVE;
            break;
        case MAP_OBJECT_SPELL_SHRINE:
            m_mapSounds[x][y] = MAP_SOUND_SPELL_SHRINE;
            break;
        default:
            switch ((cell->m_objectTileset & MAP_CELL_TILESET_MASK)) {
                case TILESET_OBJ32_04:
                    if (cell->m_objectIndex == EDIT_SOUND_LAVA_LOOP_5_FRAME)
                        m_mapSounds[x][y] = MAP_SOUND_LOOP_5;
                    else if (cell->m_objectIndex == EDIT_SOUND_LAVA_LOOP_7_FRAME
                             || (cell->m_objectIndex >= EDIT_SOUND_LAVA_LOOP_7_FIRST
                                 && cell->m_objectIndex <= EDIT_SOUND_LAVA_LOOP_7_LAST))
                        m_mapSounds[x][y] = MAP_SOUND_LOOP_7;
                    else if (cell->m_objectIndex >= EDIT_SOUND_LAVA_LOOP_6_FIRST
                             && cell->m_objectIndex <= EDIT_SOUND_LAVA_LOOP_6_LAST)
                        m_mapSounds[x][y] = MAP_SOUND_LOOP_6;
                    break;
                case TILESET_OBJ32_01:
                    if (cell->m_objectIndex >= EDIT_SOUND_GRASS_LOOP_13_FIRST
                        && cell->m_objectIndex <= EDIT_SOUND_GRASS_LOOP_13_LAST)
                        m_mapSounds[x][y] = MAP_SOUND_LOOP_13;
                    break;
                case TILESET_OBJ32_07:
                    if (cell->m_objectIndex >= EDIT_SOUND_LOOP_14_FIRST
                        && cell->m_objectIndex <= EDIT_SOUND_LOOP_14_LAST)
                        m_mapSounds[x][y] = MAP_SOUND_LOOP_14;
                    break;
                case TILESET_OBJ32_00:
                    if ((cell->m_objectIndex >= EDIT_SOUND_WATER_LOOP_19_FIRST
                         && cell->m_objectIndex <= EDIT_SOUND_WATER_LOOP_19_LAST)
                        || cell->m_objectIndex == EDIT_SOUND_WATER_LOOP_19_FRAME_A
                        || cell->m_objectIndex == EDIT_SOUND_WATER_LOOP_19_FRAME_B)
                        m_mapSounds[x][y] = MAP_SOUND_LOOP_19;
                    break;
            }
            break;
    }
}

void editManager::SetCoast(i16 x, i16 y) {
    mapCell* cell;

    cell = &m_map.cells[x][y];
    if (cell->m_tileIndex > MAP_CELL_TILES_PER_TERRAIN - 1)
        return;
    switch ((cell->m_tileIndex / TERRAIN_TILE_VARIANT_COUNT)) {
        case EDIT_TILE_PLAIN:
            return;
        case EDIT_TILE_NORTH_EDGE:
            if (cell->m_flags & MAP_CELL_GROUND_FLIP_VERTICAL) {
                if (y < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x][y + 1].m_triggerType)
                    m_map.cells[x][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else {
                if (y > 0 && !m_map.cells[x][y - 1].m_triggerType)
                    m_map.cells[x][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            }
            break;
        case EDIT_TILE_NORTH_EAST_CORNER:
            if ((cell->m_flags & (MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL))
                == (MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL)) {
                if (y < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x][y + 1].m_triggerType)
                    m_map.cells[x][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (x > 0 && !m_map.cells[x - 1][y].m_triggerType)
                    m_map.cells[x - 1][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (y < MAP_CELL_GRID_SIZE - 1 && x > 0 && !m_map.cells[x - 1][y + 1].m_triggerType)
                    m_map.cells[x - 1][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else if (cell->m_flags & MAP_CELL_GROUND_FLIP_HORIZONTAL) {
                if (y > 0 && !m_map.cells[x][y - 1].m_triggerType)
                    m_map.cells[x][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (x > 0 && !m_map.cells[x - 1][y].m_triggerType)
                    m_map.cells[x - 1][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (y > 0 && x > 0 && !m_map.cells[x - 1][y - 1].m_triggerType)
                    m_map.cells[x - 1][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else if (cell->m_flags & MAP_CELL_GROUND_FLIP_VERTICAL) {
                if (y < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x][y + 1].m_triggerType)
                    m_map.cells[x][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (x < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x + 1][y].m_triggerType)
                    m_map.cells[x + 1][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (y < MAP_CELL_GRID_SIZE - 1 && x < MAP_CELL_GRID_SIZE - 1
                    && !m_map.cells[x + 1][y + 1].m_triggerType)
                    m_map.cells[x + 1][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else {
                if (y > 0 && !m_map.cells[x][y - 1].m_triggerType)
                    m_map.cells[x][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (x < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x + 1][y].m_triggerType)
                    m_map.cells[x + 1][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
                if (y > 0 && x < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x + 1][y - 1].m_triggerType)
                    m_map.cells[x + 1][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            }
            break;
        case EDIT_TILE_EAST_EDGE:
            if (cell->m_flags & MAP_CELL_GROUND_FLIP_HORIZONTAL) {
                if (x > 0 && !m_map.cells[x - 1][y].m_triggerType)
                    m_map.cells[x - 1][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else {
                if (x < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x + 1][y].m_triggerType)
                    m_map.cells[x + 1][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            }
            break;
        case EDIT_TILE_NORTH_EAST_INNER_CORNER:
            if ((cell->m_flags & (MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL))
                == (MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL)) {
                if (y < MAP_CELL_GRID_SIZE - 1 && x > 0 && !m_map.cells[x - 1][y + 1].m_triggerType)
                    m_map.cells[x - 1][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else if (cell->m_flags & MAP_CELL_GROUND_FLIP_HORIZONTAL) {
                if (y > 0 && x > 0 && !m_map.cells[x - 1][y - 1].m_triggerType)
                    m_map.cells[x - 1][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else if (cell->m_flags & MAP_CELL_GROUND_FLIP_VERTICAL) {
                if (y < MAP_CELL_GRID_SIZE - 1 && x < MAP_CELL_GRID_SIZE - 1
                    && !m_map.cells[x + 1][y + 1].m_triggerType)
                    m_map.cells[x + 1][y + 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            } else {
                if (y > 0 && x < MAP_CELL_GRID_SIZE - 1 && !m_map.cells[x + 1][y - 1].m_triggerType)
                    m_map.cells[x + 1][y - 1].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST);
            }
            break;
    }
}

void editManager::CheckObjects(void) {
    i32 whirlpools;
    i32 y;
    i32 notUsed;
    i32 x;
    mapHeroExtra* heroRecord;
    u8 heroIdUsed[GAME_HERO_COUNT];
    i32 lithsSeen;
    i32 placedHeroes;

    lithsSeen = 0;
    whirlpools = 0;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            if (MAP_TRIGGER_OBJECT(m_map.cells[x][y].m_triggerType) == MAP_OBJECT_STONE_LITHS)
                lithsSeen++;
            if (x < MAP_CELL_GRID_SIZE - EDIT_WHIRLPOOL_SECOND_CELL_X
                && y < MAP_CELL_GRID_SIZE - EDIT_WHIRLPOOL_SECOND_CELL_Y
                && MAP_TRIGGER_OBJECT(m_map.cells[x][y].m_triggerType) == MAP_OBJECT_WHIRLPOOL
                && MAP_TRIGGER_OBJECT(m_map
                                          .cells[x + EDIT_WHIRLPOOL_SECOND_CELL_X]
                                                [y + EDIT_WHIRLPOOL_SECOND_CELL_Y]
                                          .m_triggerType)
                       == MAP_OBJECT_WHIRLPOOL)
                whirlpools++;
        }
    }
    if (lithsSeen == 1)
        AddError(localization::Tr("editor.check.stone_liths.single"));
    if (whirlpools == 1)
        AddError(localization::Tr("editor.check.whirlpool.single"));
    placedHeroes = 0;
    memset(heroIdUsed, 0, sizeof(heroIdUsed));
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            if ((m_map.cells[x][y].m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_TOWN)
                 || m_map.cells[x][y].m_triggerType
                        == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_CASTLE))
                && x > TOWN_FOOTPRINT_LEFT - 1 && y > TOWN_FOOTPRINT_TOP - 1)
                ClearArea(
                    x - TOWN_FOOTPRINT_LEFT,
                    y - TOWN_FOOTPRINT_TOP,
                    TOWN_FOOTPRINT_WIDTH,
                    1,
                    EDIT_CLEAR_ALL,
                    false
                );
            if ((m_map.cells[x][y].m_triggerType & MAP_TRIGGER_TYPE_MASK)
                == MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_HERO)) {
                heroRecord =
                    static_cast<mapHeroExtra*>(m_extras[m_map.cells[x][y].m_objectMetadata]);
                if (++placedHeroes > GAME_HERO_COUNT)
                    continue;
                while (heroIdUsed[heroRecord->heroId])
                    heroRecord->heroId = (heroRecord->heroId + 1) % GAME_HERO_COUNT;
                heroIdUsed[heroRecord->heroId] = 1;
            }
        }
    }
}

void editManager::UpdateTriggers(void) {
    i32 unused;
    i16 x;
    i16 y;
    mapCell* cell;

    cell = NULL;
    unused = 0;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++)
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++)
            if (m_map.cells[x][y].m_triggerType == MAP_OBJECT_TRIGGER(MAP_OBJECT_COAST))
                m_map.cells[x][y].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_NONE);
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            SetCoast(x, y);
            SetCellSound(x, y);
        }
    }
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if ((cell->m_overlayTileset == TILESET_MTN32
                 || cell->m_overlayTileset == TILESET_TREE32)
                && !cell->m_triggerType) {
                if (cell->m_secondaryTrigger & MAP_TRIGGER_TYPE_MASK) {
                    cell->m_triggerType = cell->m_secondaryTrigger & MAP_TRIGGER_TYPE_MASK;
                    cell->m_secondaryTrigger -= cell->m_triggerType;
                } else {
                    sprintf(
                        gText,
                        "Data corrupt at    X:%d   Y:%d.  Try clearing the affected area and "
                        "relaying anything you have there.",
                        x,
                        y
                    );
                    AddError(gText);
                }
            }
        }
    }
}

u8 editManager::Confirm(char* question) {
    NormalDialog(question, NORMAL_DIALOG_TYPE_YES_NO);
    if (gWindowManager->m_dialogResult == NORMAL_DIALOG_CONFIRM)
        return 1;
    return 0;
}

i32 editManager::HasObject(i32 trigger) {
    i32 x;
    i32 y;

    for (y = 0; y < MAP_CELL_GRID_SIZE; y++)
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++)
            if (m_map.cells[x][y].m_triggerType == trigger)
                return 1;
    return 0;
}

i32 editManager::CountArtifacts(void) {
    i32 count;
    i32 x;
    i32 y;

    count = 0;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++)
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++)
            if (MAP_TRIGGER_OBJECT(m_map.cells[x][y].m_triggerType) == MAP_OBJECT_ARTIFACT
                || (m_map.cells[x][y].m_triggerType & MAP_TRIGGER_TYPE_MASK)
                       == MAP_OBJECT_TRIGGER(MAP_FILE_OBJECT_RANDOM_ARTIFACT))
                count++;
    return count;
}

i32 editManager::CountTowns(void) {
    i16 count;
    i32 x;
    i32 y;
    mapCell* cell;

    count = 0;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_TOWN)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_CASTLE)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_TOWN))
                count++;
        }
    }
    return count;
}

i32 editManager::CountMines(void) {
    i32 y;
    i32 x;
    i16 mineTotal;
    mapCell* cell;

    mineTotal = 0;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_MINE)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_SAWMILL)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_ALCHEMIST_LAB)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MINE))
                mineTotal++;
        }
    }
    return mineTotal;
}

static void WriteEditMapRecord(RecordWriter& file, const editMapRecord& record) {
    file.Put(record.x);
    file.Put(record.y);
    file.Put(record.type);
}

void editManager::WriteTowns(RecordWriter& file) {
    i16 count;
    i32 setTowns;
    i32 type;
    i32 setCastles;
    i32 x;
    mapCell* cell;
    i32 y;
    i32 notUsed;
    editTownExtra* townExtra;
    editMapRecord empty;
    i16 castleCount;

    count = 0;
    castleCount = 0;
    setCastles = 0;
    setTowns = 0;
    cell = NULL;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_CASTLE)
                || (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_TOWN)
                    && (cell->m_objectIndex == EDIT_CASTLE_FRAME(TOWN_TYPE_KNIGHT)
                        || cell->m_objectIndex == EDIT_CASTLE_FRAME(TOWN_TYPE_SORCERESS)
                        || cell->m_objectIndex == EDIT_CASTLE_FRAME(TOWN_TYPE_BARBARIAN)
                        || cell->m_objectIndex == EDIT_CASTLE_FRAME(TOWN_TYPE_WARLOCK)))) {
                file.Put(static_cast<u8>(x));
                file.Put(static_cast<u8>(y));
                type = (cell->m_objectIndex / TOWN_RACE_FRAME_STRIDE) | MAP_TOWN_CASTLE_FLAG;
                file.Put(static_cast<u8>(type));
                count++;
                if (cell->m_objectMetadata) {
                    townExtra =
                        static_cast<editTownExtra*>(gEditManager->m_extras[cell->m_objectMetadata]);
                    if (townExtra->record.customized)
                        setCastles++;
                }
            }
        }
    }
    castleCount = count;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_TOWN)
                || (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_TOWN)
                    && (cell->m_objectIndex == EDIT_TOWN_FRAME(TOWN_TYPE_KNIGHT)
                        || cell->m_objectIndex == EDIT_TOWN_FRAME(TOWN_TYPE_SORCERESS)
                        || cell->m_objectIndex == EDIT_TOWN_FRAME(TOWN_TYPE_BARBARIAN)
                        || cell->m_objectIndex == EDIT_TOWN_FRAME(TOWN_TYPE_WARLOCK)))) {
                file.Put(static_cast<u8>(x));
                file.Put(static_cast<u8>(y));
                type = cell->m_objectIndex / TOWN_RACE_FRAME_STRIDE;
                file.Put(static_cast<u8>(type));
                sprintf(gText, "Town %02d: (%02d,%02d) type: %02d\n", count, x, y, type);
                count++;
                if (cell->m_objectMetadata) {
                    townExtra =
                        static_cast<editTownExtra*>(gEditManager->m_extras[cell->m_objectMetadata]);
                    if (townExtra->record.customized)
                        setTowns++;
                }
            }
        }
    }
    if (castleCount < EDIT_MAP_MIN_CASTLES)
        AddError(localization::Tr("editor.check.castles.few"));
    else if (setCastles >= 1 && setCastles < castleCount)
        AddError(localization::Tr("editor.check.castles.unset"));
    else if (setTowns > 0 && setCastles < castleCount)
        AddError(localization::Tr("editor.check.castles.mixed"));
    empty.x = EDIT_MAP_NO_RECORD;
    empty.y = EDIT_MAP_NO_RECORD;
    empty.type = 0;
    for (x = 0; x < GAME_TOWN_COUNT - count; x++)
        WriteEditMapRecord(file, empty);
}

void editManager::WriteMines(RecordWriter& file) {
    u8 type;
    i32 lighthouseCount;
    u8 cityX;
    u8 cityY;
    u8 x;
    mapCell* cell;
    u8 y;
    editMapRecord empty;
    u8 lighthouseX;
    i16 mineSlot;
    u8 lighthouseY;
    i32 cityCount;
    mapCell* markerCell;

    cityX = EDIT_MAP_NO_RECORD;
    cityY = EDIT_MAP_NO_RECORD;
    lighthouseX = EDIT_MAP_NO_RECORD;
    lighthouseY = EDIT_MAP_NO_RECORD;
    lighthouseCount = 0;
    cityCount = 0;
    cell = NULL;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_DRAGON_CITY)) {
                cityCount++;
                cityX = x;
                cityY = y;
            }
        }
    }
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_LIGHTHOUSE)) {
                lighthouseCount++;
                lighthouseX = x;
                lighthouseY = y;
            }
        }
    }
    empty.x = EDIT_MAP_NO_RECORD;
    empty.y = EDIT_MAP_NO_RECORD;
    empty.type = EDIT_MAP_NO_RECORD;
    if (cityX != EDIT_MAP_NO_RECORD) {
        type = MAP_OBJECT_TRIGGER(MAP_OBJECT_DRAGON_CITY);
        file.Put(static_cast<u8>(cityX));
        file.Put(static_cast<u8>(cityY));
        file.Put(static_cast<u8>(type));
    } else {
        WriteEditMapRecord(file, empty);
    }
    if (lighthouseX != EDIT_MAP_NO_RECORD) {
        type = MAP_OBJECT_TRIGGER(MAP_OBJECT_LIGHTHOUSE);
        file.Put(static_cast<u8>(lighthouseX));
        file.Put(static_cast<u8>(lighthouseY));
        file.Put(static_cast<u8>(type));
    } else {
        WriteEditMapRecord(file, empty);
    }
    if (lighthouseCount > 1)
        AddError(localization::Tr("editor.check.lighthouse.multiple"));
    if (cityCount > 1)
        AddError(localization::Tr("editor.check.dragon_city.multiple"));
    mineSlot = MINE_SLOT_STANDARD_FIRST;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_MINE)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_SAWMILL)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_ALCHEMIST_LAB)
                || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MINE)) {
                if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_MINE)) {
                    type = EDIT_MAP_RANDOM_MINE_TYPE;
                } else {
                    // The resource marker is the cell east of the entrance;
                    // a site in the last column has none.
                    markerCell = x + 1 < MAP_CELL_GRID_SIZE ? &m_map.cells[x + 1][y] : NULL;
                    if (markerCell && (markerCell->m_flags & MAP_CELL_OBJECT_EXTRA))
                        type =
                            markerCell->m_extraFrame + RESOURCE_ORE;
                    else if (cell->m_objectIndex == EDIT_SAWMILL_FRAME)
                        type = RESOURCE_WOOD;
                    else
                        type = RESOURCE_MERCURY;
                }
                file.Put(static_cast<u8>(x));
                file.Put(static_cast<u8>(y));
                file.Put(static_cast<u8>(type));
                sprintf(gText, "Mine %02d: (%02d,%02d) type: %02d\n", mineSlot, x, y, type);
                mineSlot++;
            }
        }
    }
    for (x = 0; x < GAME_MINE_COUNT - mineSlot; x++)
        WriteEditMapRecord(file, empty);
}

void editManager::WriteArtifacts(RecordWriter& file) {
    u8 x;
    u8 y;
    mapCell* cell;
    i8 artifactHolders[EDIT_MAP_ARTIFACT_SLOTS];

    memset(artifactHolders, GAME_TABLE_FREE, sizeof(artifactHolders));
    cell = NULL;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_ARTIFACT))
                artifactHolders[cell->m_objectIndex] = GAME_ARTIFACT_ON_MAP;
        }
    }
    file.Put(artifactHolders, sizeof(artifactHolders));
}

void editManager::WriteObelisks(RecordWriter& file) {
    u8 obeliskCount;
    u8 x;
    u8 y;
    mapCell* cell;

    obeliskCount = 0;
    cell = NULL;
    for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            cell = &m_map.cells[x][y];
            if (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_OBELISK))
                obeliskCount++;
        }
    }
    if (!obeliskCount)
        obeliskCount++;
    file.Put(static_cast<u8>(obeliskCount));
    if (obeliskCount > EDIT_MAP_OBELISK_LIMIT) {
        sprintf(gText, localization::Tr("editor.check.obelisks.many"), obeliskCount);
        AddError(gText);
    }
}

i16 editManager::SaveMap(char* name) {
    char fileName[40];
    RecordWriter file;

    ClearErrors();
    gMouseManager->SetPointer(EDIT_POINTER_WAIT);
    CheckObjects();
    UpdateTriggers();
    FreeUnusedExtras();
    sprintf(fileName, ".\\maps\\%s", name);
    WriteMapFile(file);
    if (!file.SaveFile(fileName)) {
        gMouseManager->SetPointer(EDIT_POINTER_DEFAULT);
        return BASE_MANAGER_ERROR;
    }
    gMouseManager->SetPointer(EDIT_POINTER_DEFAULT);
    ShowErrors();
    return BASE_MANAGER_SUCCESS;
}

// The .MAP layout game::LoadMap reads: the header, the version, the cells,
// the town, mine, artifact and obelisk tables (derived from the cells), the
// cell sounds and the extra records; maps of the newer format end with the
// editor's object owner table and next object id, which only the editor
// reads.
void editManager::WriteMapFile(RecordWriter& file) {
    RecordWriter header;
    i32 i;
    i32 x;
    i32 y;

    WriteMapHeader(header, *EDIT_MAP_HEADER());
    file.Put(static_cast<i16>(MAP_HEADER_ID));
    if (gNewMapFormat) {
        file.Bytes(
            header.Data() + offsetof(SMapHeader, difficulty),
            offsetof(SMapHeader, format) - offsetof(SMapHeader, difficulty)
        );
        file.Put(static_cast<i16>(MAP_HEADER_ID));
    } else {
        file.Bytes(header.Data(), offsetof(SMapHeader, format));
    }
    file.Put(static_cast<i16>(EDIT_MAP_VERSION));
    file.Put(static_cast<i16>(MAP_CELL_GRID_SIZE));
    file.Put(static_cast<i16>(MAP_CELL_GRID_SIZE));
    for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
        for (y = 0; y < MAP_CELL_GRID_SIZE; y++)
            WriteMapCell(file, m_map.cells[x][y]);
    }
    WriteTowns(file);
    WriteMines(file);
    WriteArtifacts(file);
    WriteObelisks(file);
    file.Put(&m_mapSounds[0][0], sizeof(m_mapSounds));
    file.Put(m_extraCount);
    for (i = MAP_EXTRA_FIRST_RECORD; i < m_extraCount; i++) {
        file.Put(m_extraSizes[i]);
        file.Bytes(m_extras[i], m_extraSizes[i]);
    }
    if (gNewMapFormat) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
                file.Put(m_map.cellPairs[x][y].objectId);
                file.Put(m_map.cellPairs[x][y].overlayId);
            }
        }
        file.Put(gNextObjectId);
    }
}

i16 editManager::LoadMap(char* name) {
    char fileName[40];
    RecordReader file;

    sprintf(fileName, ".\\maps\\%s", name);
    if (!file.LoadFile(fileName))
        return BASE_MANAGER_ERROR;
    // The open map keeps its records until the new one is read.
    FreeMapExtras();
    gMouseManager->SetPointer(EDIT_POINTER_WAIT);
    if (!ReadMapFile(file)) {
        gMouseManager->SetPointer(EDIT_POINTER_DEFAULT);
        FileError(fileName);
        return BASE_MANAGER_ERROR;
    }
    gMouseManager->SetPointer(EDIT_POINTER_DEFAULT);
    gEditManager->SaveUndo();
    if (!gNewMapFormat)
        NormalDialog(localization::Tr("editor.map.old_format"), NORMAL_DIALOG_TYPE_OK);
    return BASE_MANAGER_SUCCESS;
}

// The cells of a map just read, checked where the editor relies on them: the
// town and hero cells name extra records that exist, a hero's record names a
// hero, an artifact cell names an artifact, a mine has room for the cell
// right of it, which holds its resource marker, and no cell becomes a hero
// without a record when the object over it is cleared. The original trusted them
// and indexed past its tables for a map that broke any of these.
i32 editManager::MapObjectsValid(void) {
    i32 x;
    i32 y;
    mapCell* cell;
    mapHeroExtra* heroRecord;

    for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
        for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
            cell = &m_map.cells[x][y];
            switch (cell->m_triggerType) {
                case MAP_TRIGGER_EVENT | MAP_OBJECT_TOWN:
                case MAP_TRIGGER_EVENT | MAP_FILE_OBJECT_RANDOM_TOWN:
                case MAP_TRIGGER_EVENT | MAP_FILE_OBJECT_RANDOM_CASTLE:
                    if (cell->m_objectMetadata >= m_extraCount)
                        return 0;
                    break;
                case MAP_TRIGGER_EVENT | MAP_OBJECT_ARTIFACT:
                    if (cell->m_objectIndex >= EDIT_MAP_ARTIFACT_SLOTS)
                        return 0;
                    break;
                case MAP_TRIGGER_EVENT | MAP_OBJECT_MINE:
                case MAP_TRIGGER_EVENT | MAP_OBJECT_SAWMILL:
                case MAP_TRIGGER_EVENT | MAP_OBJECT_ALCHEMIST_LAB:
                    if (x + 1 >= MAP_CELL_GRID_SIZE)
                        return 0;
                    break;
            }
            // Clearing an object makes the cell's secondary trigger its
            // trigger, without a record: it cannot be a hero.
            if ((cell->m_secondaryTrigger & MAP_TRIGGER_TYPE_MASK) == MAP_FILE_OBJECT_HERO)
                return 0;
            if ((cell->m_triggerType & MAP_TRIGGER_TYPE_MASK) == MAP_FILE_OBJECT_HERO) {
                if (cell->m_objectMetadata < MAP_EXTRA_FIRST_RECORD
                    || cell->m_objectMetadata >= m_extraCount)
                    return 0;
                heroRecord = static_cast<mapHeroExtra*>(m_extras[cell->m_objectMetadata]);
                if (heroRecord->heroId < 0 || heroRecord->heroId >= GAME_HERO_COUNT)
                    return 0;
            }
        }
    }
    return 1;
}

// Reads what WriteMapFile writes. The town, mine, artifact, obelisk and sound
// tables are rebuilt on saving and skipped here. A record count beyond the
// table, a record longer than the file or cells that name records or
// objects that do not exist make the map invalid.
i32 editManager::ReadMapFile(RecordReader& file) {
    u8 headerBytes[MAP_HEADER_RECORD_SIZE];
    i16 width;
    i16 height;
    i16 mapFormat;
    i16 headerId;
    i32 i;
    i32 x;
    i32 y;

    headerId = file.GetI16();
    if (headerId == MAP_HEADER_ID) {
        headerBytes[0] = static_cast<u8>(headerId & 0xff);
        headerBytes[1] = static_cast<u8>((headerId >> 8) & 0xff);
        file.Get(headerBytes + sizeof(headerId), MAP_HEADER_RECORD_SIZE - sizeof(headerId));
        RecordReader header(headerBytes, MAP_HEADER_RECORD_SIZE);
        ReadMapHeader(header, *EDIT_MAP_HEADER());
        headerId = file.GetI16();
    } else {
        NewMap(false);
    }
    mapFormat = EDIT_MAP_HEADER()->format;
    if (mapFormat >= MAP_HEADER_ID && mapFormat <= MAP_HEADER_ID + EDIT_MAP_FORMAT_RANGE)
        gNewMapFormat = true;
    else
        gNewMapFormat = false;
    width = file.GetI16();
    height = file.GetI16();
    for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
        for (y = 0; y < MAP_CELL_GRID_SIZE; y++)
            ReadMapCell(file, m_map.cells[x][y]);
    }
    file.Skip(GAME_TOWN_COUNT * EDIT_MAP_RECORD_SIZE);
    file.Skip(GAME_MINE_COUNT * EDIT_MAP_RECORD_SIZE);
    file.Skip(EDIT_MAP_ARTIFACT_SLOTS);
    file.Skip(1);
    file.Skip(sizeof(m_mapSounds));
    m_extraCount = MAP_EXTRA_FIRST_RECORD;
    if (headerId == EDIT_MAP_VERSION) {
        i32 count = file.GetI32();
        if (count < MAP_EXTRA_FIRST_RECORD || count > MAP_EXTRA_RECORD_CAPACITY)
            return 0;
        for (i = MAP_EXTRA_FIRST_RECORD; i < count; i++) {
            m_extraSizes[i] = file.GetI32();
            if (m_extraSizes[i] < 0 || m_extraSizes[i] > file.Remaining()) {
                m_extraCount = i;
                return 0;
            }
            // The editor reads a record through its larger editing structure.
            m_extras[i] = calloc(
                1,
                m_extraSizes[i] > EDIT_EXTRA_RECORD_MAX_SIZE ? m_extraSizes[i]
                                                             : EDIT_EXTRA_RECORD_MAX_SIZE
            );
            file.Bytes(m_extras[i], m_extraSizes[i]);
            m_extraCount = i + 1;
        }
    }
    if (gNewMapFormat) {
        for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
            for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
                m_map.cellPairs[x][y].objectId = file.GetU16();
                m_map.cellPairs[x][y].overlayId = file.GetU16();
            }
        }
        gNextObjectId = file.GetI16();
    }
    return file.Ok() && MapObjectsValid();
}

i16 editManager::PickMap(char*, char*, i16 mode) {
    fileRequester* requester;
    b32 picked;
    i16 dialogResult;

    picked = false;
    requester = new fileRequester(160, 40, mode, "*.MAP", ".\\MAPS\\", ".MAP");
    dialogResult = gExec->DoDialog(requester);
    if (dialogResult == FILE_REQUESTER_OK) {
        picked = true;
        strcpy(m_mapFileName, gLastFilename);
    }
    delete requester;
    return picked;
}

void editManager::ClearErrors(void) {
    for (; gEditErrorCount > 0; gEditErrorCount--)
        free(gEditErrors[gEditErrorCount - 1]);
    gEditErrorCount = 0;
}

void editManager::ShowErrors(void) {
    i32 oldDebugLevel;
    i32 i;

    oldDebugLevel = gDebugLevel;
    if (gEditErrorCount > 0) {
        gDebugLevel = oldDebugLevel;
        for (i = 0; i < gEditErrorCount; i++) {
            sprintf(gText, localization::Tr("editor.check.next"), gEditErrors[i]);
            NormalDialog(gText, NORMAL_DIALOG_TYPE_YES_NO);
            if (gWindowManager->m_dialogResult == NORMAL_DIALOG_CANCEL)
                break;
        }
    }
}

void editManager::AddError(char* text) {
    i32 length;

    if (gEditErrorCount < EDIT_MANAGER_ERROR_CAPACITY) {
        length = strlen(text) + 1;
        gEditErrors[gEditErrorCount] = static_cast<char*>(malloc(length));
        strcpy(gEditErrors[gEditErrorCount], text);
        gEditErrorCount++;
    }
}

i32 editManager::IsCleared(
    i32 tileset,
    i32 index,
    i32 mask,
    i32 x,
    i32 y
) {
    if (tileset <= TILESET_TERRAIN_OBJECT_LAST || tileset == TILESET_RSRC32) {
        if ((tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_WOOD))
            || (tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_MERCURY))
            || (tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_ORE))
            || (tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_SULFUR))
            || (tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_CRYSTAL))
            || (tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_GEMS))
            || (tileset == TILESET_RSRC32 && index == EDIT_RESOURCE_PILE_FRAME(RESOURCE_GOLD))
            || (tileset == TILESET_RSRC32 && index == EDIT_TREASURE_CHEST_FRAME)
            || (tileset == TILESET_OBJ32_07 && index == EDIT_CHEST_OBJECT_FRAME)
            || (tileset == TILESET_OBJ32_07 && index == EDIT_CAMPFIRE_OBJECT_FRAME)
            || (tileset == TILESET_OBJ32_07 && index == EDIT_LAMP_OBJECT_FRAME))
            return mask & EDIT_CLEAR_TREASURE;
        return mask
               & OVERLAY_TERRAIN_BIT(m_map.cells[x][y].m_tileIndex / MAP_CELL_TILES_PER_TERRAIN);
    }
    if (tileset == TILESET_TOWN32)
        return mask & EDIT_CLEAR_TOWNS;
    if (tileset == TILESET_MONS32)
        return mask & EDIT_CLEAR_MONSTERS;
    if (tileset == TILESET_ART32)
        return mask & EDIT_CLEAR_ARTIFACTS;
    H1_ASSERT(0);
    return EDIT_CLEAR_NONE;
}

void editManager::ClearArea(i32 x, i32 y, i32 width, i32 height, u16 mask, b32 secondLayer) {
    i32 i;
    editMapCellPair* cellIds;
    u16 clearedId;
    i32 j;
    i32 ox;
    i32 pass;
    i32 oy;
    mapCell* otherCell;
    i32 blankSlot;

    H1_ASSERT(
        x >= 0 && x + width - 1 < MAP_CELL_GRID_SIZE && y >= 0
        && y + height - 1 < MAP_CELL_GRID_SIZE
    );
    for (i = x; i < x + width; i++) {
        for (j = y; j < y + height; j++) {
            for (pass = EDIT_CLEAR_OBJECT_LAYER; pass < EDIT_CLEAR_LAYER_COUNT; pass++) {
                if (pass == EDIT_CLEAR_OVERLAY_LAYER && !secondLayer)
                    continue;
                if ((pass == EDIT_CLEAR_OBJECT_LAYER
                     && IsCleared(
                         (m_map.cells[i][j].m_objectTileset & MAP_CELL_TILESET_MASK),
                         m_map.cells[i][j].m_objectIndex,
                         mask,
                         i,
                         j
                     ))
                    || (pass == EDIT_CLEAR_OVERLAY_LAYER
                        && IsCleared(
                            (m_map.cells[i][j].m_overlayTileset & MAP_CELL_TILESET_MASK),
                            m_map.cells[i][j].m_overlayIndex,
                            mask,
                            i,
                            j
                        ))) {
                    if (gNewMapFormat) {
                        if ((pass == EDIT_CLEAR_OBJECT_LAYER && m_map.cellPairs[i][j].objectId)
                            || (pass == EDIT_CLEAR_OVERLAY_LAYER
                                && m_map.cellPairs[i][j].overlayId)) {
                            if (pass == EDIT_CLEAR_OBJECT_LAYER)
                                clearedId = m_map.cellPairs[i][j].objectId;
                            else
                                clearedId = m_map.cellPairs[i][j].overlayId;
                            for (ox = 0; ox < MAP_CELL_GRID_SIZE; ox++) {
                                for (oy = 0; oy < MAP_CELL_GRID_SIZE; oy++) {
                                    otherCell = &m_map.cells[ox][oy];
                                    cellIds = &m_map.cellPairs[ox][oy];
                                    if (cellIds->objectId == clearedId) {
                                        cellIds->objectId = 0;
                                        otherCell->m_objectTileset = 0;
                                        otherCell->m_objectIndex = MAP_CELL_NO_FRAME;
                                        otherCell->m_triggerType =
                                            MAP_OBJECT_TRIGGER(MAP_OBJECT_NONE);
                                        otherCell->m_flags &=
                                            ~(MAP_CELL_OBJECT_ANIMATED | MAP_CELL_OBJECT_EXTRA
                                              | MAP_CELL_OBJECT_SHADOW_ONLY);
                                        if (otherCell->m_secondaryTrigger
                                            & MAP_CELL_SECONDARY_BLOCKED)
                                            otherCell->m_secondaryTrigger -=
                                                MAP_CELL_SECONDARY_BLOCKED;
                                        otherCell->m_triggerType = otherCell->m_secondaryTrigger;
                                        otherCell->m_secondaryTrigger = 0;
                                        otherCell->m_objectMetadata = 0;
                                        otherCell->m_extraFrame = 0;
                                    }
                                    if (cellIds->overlayId == clearedId) {
                                        cellIds->overlayId = 0;
                                        otherCell->m_overlayTileset = 0;
                                        otherCell->m_overlayIndex = MAP_CELL_NO_FRAME;
                                        otherCell->m_flags &=
                                            ~(MAP_CELL_OVERLAY_ANIMATED | MAP_CELL_OVERLAY_EXTRA);
                                        otherCell->m_secondaryTrigger &= MAP_CELL_SECONDARY_BLOCKED;
                                        if (otherCell->m_objectIndex == MAP_CELL_NO_FRAME)
                                            otherCell->m_triggerType =
                                                MAP_OBJECT_TRIGGER(MAP_OBJECT_NONE);
                                    }
                                }
                            }
                        }
                    } else {
                        m_map.cells[i][j].m_objectTileset = 0;
                        m_map.cells[i][j].m_objectIndex = MAP_CELL_NO_FRAME;
                        m_map.cells[i][j].m_overlayTileset = 0;
                        m_map.cells[i][j].m_overlayIndex = MAP_CELL_NO_FRAME;
                        m_map.cells[i][j].m_triggerType &=
                            MAP_CELL_GROUND_FLIP_VERTICAL | MAP_CELL_GROUND_FLIP_HORIZONTAL;
                        m_map.cells[i][j].m_extraFrame = 0;
                        m_map.cells[i][j].m_flags = MAP_CELL_FLAGS_NONE;
                        m_map.cells[i][j].m_secondaryTrigger = 0;
                        m_map.cells[i][j].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_NONE);
                        m_map.cells[i][j].m_objectMetadata = 0;
                    }
                }
            }
        }
    }
}

void editManager::ResetArea(i32 x, i32 y, i32 width, i32 height) {
    i32 i;
    i32 j;

    for (i = x; i < x + width; i++) {
        for (j = y; j < y + height; j++) {
            m_map.cellPairs[i][j].objectId = 0;
            m_map.cellPairs[i][j].overlayId = 0;
            m_map.cells[i][j].m_tileIndex = Random(0, TERRAIN_TILE_VARIANT_COUNT - 1);
            m_map.cells[i][j].m_objectTileset = 0;
            m_map.cells[i][j].m_objectIndex = MAP_CELL_NO_FRAME;
            m_map.cells[i][j].m_overlayTileset = 0;
            m_map.cells[i][j].m_overlayIndex = MAP_CELL_NO_FRAME;
            m_map.cells[i][j].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_NONE);
            m_map.cells[i][j].m_extraFrame = 0;
            m_map.cells[i][j].m_flags = MAP_CELL_FLAGS_NONE;
            m_map.cells[i][j].m_secondaryTrigger = 0;
            m_map.cells[i][j].m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_NONE);
            m_map.cells[i][j].m_objectMetadata = 0;
        }
    }
}

char* MakeMapCode(i32 serial) {
    static char code[EDIT_MAP_CODE_LENGTH + 1];
    i32 unused;

    memset(code, 0, sizeof(code));
    code[3] = gMapCodeLetters[serial % EDIT_MAP_CODE_LETTER_COUNT];
    serial -= serial % EDIT_MAP_CODE_LETTER_COUNT;
    serial /= EDIT_MAP_CODE_LETTER_COUNT;
    code[2] = gMapCodeLetters[serial % EDIT_MAP_CODE_LETTER_COUNT];
    serial -= serial % EDIT_MAP_CODE_LETTER_COUNT;
    serial /= EDIT_MAP_CODE_LETTER_COUNT;
    code[1] = gMapCodeLetters[serial % EDIT_MAP_CODE_LETTER_COUNT];
    serial -= serial % EDIT_MAP_CODE_LETTER_COUNT;
    serial /= EDIT_MAP_CODE_LETTER_COUNT;
    code[0] = serial % EDIT_MAP_CODE_FIRST_LETTERS + 'V';
    return code;
}

void editManager::FreeMapExtras(void) {
    i32 i;

    for (i = MAP_EXTRA_FIRST_RECORD; i < m_extraCount; i++)
        free(m_extras[i]);
    m_extraCount = MAP_EXTRA_FIRST_RECORD;
}

// Whether the cell is a town or a hero with a record in the extra table.
static b32 HasExtraRecord(mapCell* cell, i32 extraCount) {
    return (cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_TOWN)
            || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_TOWN)
            || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_RANDOM_CASTLE)
            || cell->m_triggerType == MAP_EVENT_TRIGGER(MAP_FILE_OBJECT_HERO))
           && cell->m_objectMetadata >= MAP_EXTRA_FIRST_RECORD
           && cell->m_objectMetadata < extraCount;
}

// An erased town or hero, or one whose placement was undone, leaves its
// record in the extra table. The records that neither the map nor its undo
// copy shows are freed, and the others are closed up in their order.
void editManager::FreeUnusedExtras(void) {
    u8 newIndex[MAP_EXTRA_RECORD_CAPACITY];
    i32 oldCount;
    i32 i;
    i32 x;
    i32 y;

    memset(newIndex, 0, sizeof(newIndex));
    for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
        for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
            if (HasExtraRecord(&m_map.cells[x][y], m_extraCount))
                newIndex[m_map.cells[x][y].m_objectMetadata] = true;
            if (HasExtraRecord(&m_undoMap.cells[x][y], m_extraCount))
                newIndex[m_undoMap.cells[x][y].m_objectMetadata] = true;
        }
    }
    oldCount = m_extraCount;
    m_extraCount = MAP_EXTRA_FIRST_RECORD;
    for (i = MAP_EXTRA_FIRST_RECORD; i < oldCount; i++) {
        if (newIndex[i]) {
            newIndex[i] = m_extraCount;
            m_extras[m_extraCount] = m_extras[i];
            m_extraSizes[m_extraCount] = m_extraSizes[i];
            m_extraCount++;
        } else {
            free(m_extras[i]);
        }
    }
    for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
        for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
            if (HasExtraRecord(&m_map.cells[x][y], oldCount))
                m_map.cells[x][y].m_objectMetadata = newIndex[m_map.cells[x][y].m_objectMetadata];
            if (HasExtraRecord(&m_undoMap.cells[x][y], oldCount))
                m_undoMap.cells[x][y].m_objectMetadata =
                    newIndex[m_undoMap.cells[x][y].m_objectMetadata];
        }
    }
}

void editManager::NewMap(b32 random) {
    i32 i;

    gMapHeader->size = MAP_SIZE_MEDIUM;
    gMapHeader->difficulty = MAP_DIFFICULTY_NORMAL;
    gNewMapFormat = true;
    gConfig.currentMapOffset++;
    if (gConfig.firstMapOffset + gConfig.currentMapOffset > EDIT_MAP_SERIAL_LIMIT)
        gConfig.currentMapOffset = 0;
    for (i = 0; i < MAP_HEADER_LANGUAGE_COUNT; i++) {
        if (random)
            sprintf(
                gMapHeader->name[i],
                localization::Tr("editor.map.random.name"),
                gConfig.currentMapOffset % EDIT_MAP_NAME_SERIAL_MODULUS
            );
        else
            sprintf(
                gMapHeader->name[i],
                localization::Tr("editor.map.unnamed"),
                gConfig.currentMapOffset % EDIT_MAP_NAME_SERIAL_MODULUS
            );
        sprintf(gMapHeader->description[i], localization::Tr("editor.map.no_description"));
    }
    sprintf(
        m_mapFileName,
        "%s1234.MAP",
        MakeMapCode(gConfig.firstMapOffset + gConfig.currentMapOffset)
    );
    WritePrefs();
    FreeMapExtras();
}

void ShowStatusWarning(char* text) {
    ShowStatusText(text);
    KBBeep();
    gStatusTextClearTime = KBTickCount() + EDITOR_STATUS_WARNING_MILLISECONDS;
}

void ScatterDetails(void) {
    editMapCellPair* cellIds;
    i32 x;
    i32 y;
    mapCell* cell;

    gEditManager->SaveUndo();
    for (x = 0; x < MAP_CELL_GRID_SIZE; x++) {
        for (y = 0; y < MAP_CELL_GRID_SIZE; y++) {
            cell = &gEditManager->m_map.cells[x][y];
            cellIds = &gEditManager->m_map.cellPairs[x][y];
            if (cell->m_objectIndex == MAP_CELL_NO_FRAME
                && cell->m_overlayIndex == MAP_CELL_NO_FRAME
                && cell->m_tileIndex % MAP_CELL_TILES_PER_TERRAIN < TERRAIN_TILE_VARIANT_COUNT
                && Random(1, 100) <= EDIT_DETAIL_PERCENT) {
                gNextObjectId++;
                cellIds->objectId = gNextObjectId;
                switch (
                    (cell->m_tileIndex / MAP_CELL_TILES_PER_TERRAIN)
                ) {
                    case TERRAIN_GRASS:
                        cell->m_objectTileset = TILESET_OBJ32_01;
                        cell->m_objectIndex = Random(0, 9);
                        cell->m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW);
                        break;
                    case TERRAIN_SNOW:
                        cell->m_objectTileset = TILESET_OBJ32_02;
                        cell->m_objectIndex = Random(0, 2);
                        cell->m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW);
                        break;
                    case TERRAIN_SWAMP:
                        cell->m_objectTileset = TILESET_OBJ32_03;
                        cell->m_objectIndex = Random(0, 1);
                        cell->m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW);
                        break;
                    case TERRAIN_LAVA:
                        cell->m_objectTileset = TILESET_OBJ32_04;
                        cell->m_objectIndex = EDIT_LAVA_DETAIL_FRAME;
                        cell->m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW);
                        break;
                    case TERRAIN_DESERT:
                        cell->m_objectTileset = TILESET_OBJ32_05;
                        cell->m_objectIndex = EDIT_DESERT_DETAIL_FRAME;
                        cell->m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW);
                        break;
                    case TERRAIN_DIRT:
                        cell->m_objectTileset = TILESET_OBJ32_06;
                        cell->m_objectIndex = Random(0, 10);
                        cell->m_triggerType = MAP_OBJECT_TRIGGER(MAP_OBJECT_SHADOW);
                        break;
                }
            }
        }
    }
}
