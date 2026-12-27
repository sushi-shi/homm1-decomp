// Regression tests for the original's defects in the shared game units: those
// that are always corrected (docs/port/divergences.md) and, with the outcome
// that HOMM1_FIX_BUGS chooses, the optional fixes (docs/optional-fixes.md).
// Without the switch those cases expect what the original did. The test links the native game
// without its entry point and starts it headless (SDL's dummy drivers) on
// the game data, like editor_maps_test. Most cases matter most under the
// sanitizers (ctest in a -DHOMM1_SANITIZERS=ON build), where the original
// code fails at once; each also checks the corrected result.
//
// Needs $HOMM1_DATA; without it the test is skipped (exit code 77).

#include <H1/Ints.h>

#include <BASE/Misc.h>
#include <BASE/executive.h>
#include <BASE/font.h>
#include <BASE/heroWindowManager.h>
#include <BASE/miscwin.h>
#include <BASE/mouseManager.h>
#include <BASE/palette.h>
#include <BASE/resourceManager.h>
#include <PLATFORM/File.h>
#include <PLATFORM/Records.h>
#include <SOURCE/KB.h>
#include <SOURCE/advManager.h>
#include <SOURCE/artifactTypes.h>
#include <SOURCE/creatureTypes.h>
#include <SOURCE/game.h>
#include <SOURCE/hero.h>
#include <SOURCE/kbwin.h>
#include <SOURCE/mapCell.h>
#include <SOURCE/mapObjectTypes.h>
#include <SOURCE/philAI.h>
#include <SOURCE/playerData.h>
#include <SOURCE/resourceTypes.h>
#include <SOURCE/searchArray.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

bool KBStartHost(const char* dataRoot, const char* gameArguments, i32 fullScreen);

namespace {

#if HOMM1_FIX_BUGS
const bool kFixBugs = true;
#else
const bool kFixBugs = false;
#endif

int gFailures = 0;

void Expect(bool condition, const char* what) {
    std::printf("%s %s\n", condition ? "ok" : "FAIL", what);
    if (!condition)
        gFailures++;
}

void StartGame() {
    if (gExec->InitSystem())
        std::_Exit(1);
    gPalette = gResourceManager->GetPalette("kb.pal");
    PostprocessPalette(gPalette->m_data);
    SetPalette(gPalette->m_data, 1);
    gPhilAI->m_debugFont = gResourceManager->GetFont("smalfont.fnt");
    LoadSystemwideIcons();
    memset(gThisNetHumanPlayer, 0, GAME_PLAYER_COUNT);
}

// A new single-player game on a shipped map, as the new game window starts it.
void NewGame(const char* map) {
    gNumHumanPlayers = 1;
    gHumanPlayer[0] = 1;
    gGame->LoadGame(const_cast<char*>("origdata.bin"), 1, 0);
    gGame->m_playerCount = GAME_PLAYER_COUNT;
    for (int i = 1; i < GAME_PLAYER_COUNT; i++)
        gGame->m_players[i].m_difficulty = PLAYER_TYPE_AVERAGE;
    gGame->NewMap(const_cast<char*>(map));
}

// GiveArtifact recorded the spell book's owner one past the random artifact
// table, over the first boat's id.
void SpellBookKeepsBoatTable() {
    hero* bearer = &gGame->m_heroRecs[3];
    memset(bearer->m_artifacts, ARTIFACT_NONE, sizeof(bearer->m_artifacts));
    gGame->m_boats[0].id = 0x55;
    gAdvManager->GiveArtifact(bearer, ARTIFACT_MAGIC_BOOK);
    Expect(gGame->m_boats[0].id == 0x55, "the spell book does not overwrite the boat table");
    Expect(bearer->HasArtifact(ARTIFACT_MAGIC_BOOK) != 0, "the hero has the spell book");
}

// The ultimate artifact's value was read at index -1 once it was dug up.
void ObeliskValueWithoutUltimate() {
    i8 saved = gGame->m_ultimateArtifactId;
    gGame->m_ultimateArtifactId = ARTIFACT_NONE;
    Expect(gPhilAI->TurnValueOfObelisk(1) == 0.0f, "no obelisk value once the artifact is gone");
    gGame->m_ultimateArtifactId = saved;
}

// The flag of a site on the top rows has no place above the map. The original
// put it at the bottom of the column to the left. For a site in the first
// column there is no such cell; it wrote before the grid.
void MineFlagOutsideTheMap() {
    static mapCell before[MAP_CELL_GRID_SIZE][MAP_CELL_GRID_SIZE];
    memcpy(before, gGame->m_map, sizeof(before));
    i8 slot = GAME_MINE_COUNT - 1;
    mineRecord saved = gGame->m_mines[slot];
    gGame->m_mines[slot].x = 40;
    gGame->m_mines[slot].y = 1;
    gGame->m_mines[slot].type = RESOURCE_MERCURY;
    gGame->ClaimMine(slot, 0);
    Expect(gGame->m_mineOwners[slot] == 0, "a mine on row 1 is claimed");
    mapCell& wrapped = gGame->m_map[39][MAP_CELL_GRID_SIZE - 1];
    if (kFixBugs) {
        Expect(memcmp(before, gGame->m_map, sizeof(before)) == 0, "its flag is not drawn");
    } else {
        Expect((wrapped.m_flags & MAP_CELL_OVERLAY_EXTRA) != 0,
               "original: its flag is at the bottom of the column to the left");
        wrapped = before[39][MAP_CELL_GRID_SIZE - 1];
        Expect(memcmp(before, gGame->m_map, sizeof(before)) == 0, "original: and nowhere else");
    }
    gGame->m_mines[slot].x = 0;
    gGame->ClaimMine(slot, 0);
    Expect(memcmp(before, gGame->m_map, sizeof(before)) == 0, "a flag before the first column is not written");
    gGame->m_mines[slot] = saved;
    gGame->m_mineOwners[slot] = GAME_PLAYER_NONE;
}

// The campaign scenarios against the lords have heroes on the map, and player 0
// gets a starting hero. The original drew it among all heroes of its class,
// those on the map included.
void StartingHeroAmongTheLords() {
    int games = 0;
    int taken = 0;
    for (int scenario = CAMPAIGN_SCENARIO_LORD_FIRST; scenario <= CAMPAIGN_SCENARIO_LORD_LAST; scenario++) {
        for (u32 seed = 1; seed <= 25; seed++) {
            srand(seed);
            gNumHumanPlayers = 1;
            gHumanPlayer[0] = 1;
            gGame->InitEntireCampaign(1);
            gGame->m_campaignScenario = scenario;
            gGame->InitCampaignMap(scenario, 0);
            games++;
            taken += gGame->m_heroOwners[gGame->m_players[0].m_heroIds[0]] != 0;
        }
    }
    std::printf("in %d of %d games the starting hero is a lord's\n", taken, games);
    if (kFixBugs)
        Expect(taken == 0, "the starting hero is none of those on the map");
    else
        Expect(taken > 0, "original: the starting hero can be one of the lord's");
}

// The adventure screen of a new game.
void EnterAdventure() {
    gGameInitialized = 1;
    gInCheckEndGame = 1;
    gMapX = 0;
    gMapY = 0;
    if (gExec->AddManager(gAdvManager, BASE_MANAGER_PRIORITY_UNASSIGNED))
        std::_Exit(1);
}

// Town Gate without a town: the original went on after its message with the
// byte before the town list, 0, as the number of the town.
void TownGateWithoutTowns() {
    hero* caster = gGame->GetHero(gCurPlayerData->m_currentHero);
    i8 towns = gCurPlayerData->m_townCount;
    i8 page = gCurPlayerData->m_townLocatorPage;
    town& first = gGame->m_castleRecs[0];
    first.m_occupyingHeroId = TOWN_OCCUPYING_HERO_NONE;
    caster->m_x = first.m_x > 36 ? 10 : 60;
    caster->m_y = 36;
    caster->m_locationType = 0;
    caster->m_locationMetadata = 0;
    gAdvManager->m_mapOriginX = caster->m_x - ADVMGR_VIEW_CENTER;
    gAdvManager->m_mapOriginY = caster->m_y - ADVMGR_VIEW_CENTER;
    i8 x = caster->m_x;
    gCurPlayerData->m_townCount = 0;
    gCurPlayerData->m_townLocatorPage = 0;
    caster->AddSpell(SPELL_TOWN_GATE, 5, false);
    gAdvManager->TownGate();
    if (kFixBugs)
        Expect(caster->m_x == x && first.m_occupyingHeroId == TOWN_OCCUPYING_HERO_NONE,
               "Town Gate without a town leaves the hero there");
    else
        Expect(caster->m_x == first.m_x && caster->m_y == first.m_y && first.m_occupyingHeroId == caster->m_id,
               "original: Town Gate without a town leads to the first town of the map");
    gCurPlayerData->m_townCount = towns;
    gCurPlayerData->m_townLocatorPage = page;
}

// A computer player's teleport that nobody watches: the view, which decides
// where the hero is put down, stayed where it was.
void TeleportOutOfSight() {
    hero* caster = gGame->GetHero(gCurPlayerData->m_currentHero);
    i8 blackout = gConfig.blackoutComputer;
    gConfig.blackoutComputer = 1;
    gHumanPlayer[gCurPlayer] = 0;
    caster->m_locationType = 0;
    gAdvManager->m_mapOriginX = 20 - ADVMGR_VIEW_CENTER;
    gAdvManager->m_mapOriginY = 20 - ADVMGR_VIEW_CENTER;
    gAdvManager->TeleportTo(50, 45, 0);
    bool followed = gAdvManager->m_mapOriginX == 50 - ADVMGR_VIEW_CENTER
                    && gAdvManager->m_mapOriginY == 45 - ADVMGR_VIEW_CENTER;
    bool stayed = gAdvManager->m_mapOriginX == 20 - ADVMGR_VIEW_CENTER
                  && gAdvManager->m_mapOriginY == 20 - ADVMGR_VIEW_CENTER;
    if (kFixBugs)
        Expect(followed, "the view follows a teleport out of sight");
    else
        Expect(stayed, "original: a teleport out of sight does not move the view");
    gHumanPlayer[gCurPlayer] = 1;
    gConfig.blackoutComputer = blackout;
}

// A cell left behind by a hero that is dead or for hire names a hero without an
// owner. Without HOMM1_FIX_BUGS the game leaves such cells. The original used
// the owner, -1 or 64, as an index: into the human players, and when such a hero
// lost into the players' records, which changed the name of the saved game.
void HeroWithoutAnOwner() {
    const int x = 40;
    const int y = 40;
    const int savedPlayer = gCurPlayer;
    hero* attacker = gGame->GetPlayerHero(1, 0);
    int id = 0;
    while (gGame->m_heroOwners[id] >= 0 && gGame->m_heroOwners[id] < GAME_PLAYER_COUNT)
        id++;
    hero* stray = gGame->GetHero(id);
    mapCell* cell = &gGame->m_map[x][y];
    const mapCell savedCell = *cell;
    bool valued = true;
    bool lost = true;
    char before[sizeof(gGame->m_saveName)];
    memcpy(before, gGame->m_saveName, sizeof(before));
    gCurPlayer = 1;
    gCurPlayerData = &gGame->m_players[1];
    for (i8 availability : {HERO_AVAILABILITY_UNAVAILABLE, HERO_AVAILABILITY_RETREATED}) {
        for (int slot = 0; slot < ARMY_GROUP_SLOT_COUNT; slot++) {
            attacker->m_army.m_creatureTypes[slot] = CREATURE_DRAGON;
            attacker->m_army.m_creatureCounts[slot] = 100;
            stray->m_army.m_creatureTypes[slot] = CREATURE_NONE;
            stray->m_army.m_creatureCounts[slot] = 0;
        }
        stray->m_army.m_creatureTypes[0] = CREATURE_PEASANT;
        stray->m_army.m_creatureCounts[0] = 1;
        stray->m_owner = GAME_PLAYER_NONE;
        stray->m_x = x;
        stray->m_y = y;
        stray->m_locationType = MAP_OBJECT_NONE;
        stray->m_locationMetadata = 0;
        stray->m_artifacts[0] = ARTIFACT_ULTIMATE_BOOK;
        gGame->m_heroOwners[id] = availability;
        cell->m_triggerType = MAP_TRIGGER_EVENT | MAP_OBJECT_HERO;
        cell->m_objectMetadata = id;
        i32 chance = 0;
        gPhilAI->ValueOfEventAtPosition(attacker, x, y, 1, &chance);
        valued = valued && chance > 0;
        gAdvManager->DoAIEvent(cell, attacker, x, y);
        lost = lost && stray->m_artifacts[0] == ARTIFACT_NONE
               && gGame->m_heroOwners[id] == HERO_AVAILABILITY_UNAVAILABLE;
    }
    Expect(valued, "the computer values a hero without an owner");
    Expect(lost, "a hero without an owner loses a battle");
    Expect(memcmp(before, gGame->m_saveName, sizeof(before)) == 0, "and nothing else changes");
    *cell = savedCell;
    gCurPlayer = savedPlayer;
    gCurPlayerData = &gGame->m_players[savedPlayer];
}

// BuildPath followed a stale route out of the grid and kept its steps.
void RouteLeavingTheGrid() {
    gSearchArray->Clear();
    searchNode& node = gSearchArray->m_cells[0][5];
    node.x = 0;
    node.y = 5;
    node.visited = 1;
    node.distance = 1;
    node.direction = MAP_DIRECTION_EAST;  // traced back: west, out of the map
    i32 length = gSearchArray->BuildPath(10, 10, 0, 5, 100);
    Expect(length == 0 && gSearchArray->m_pathLength == 0, "a route traced off the map fails empty");
}

// The map contents are checked when a game starts on them.
void MapChecks() {
    Expect(gGame->MapDataValid() != 0, "the started map is valid");
    mapCell saved = gGame->m_map[10][10];
    gGame->m_map[10][10].m_triggerType = MAP_TRIGGER_EVENT | MAP_OBJECT_MONSTER;
    gGame->m_map[10][10].m_objectIndex = CREATURE_COUNT + 3;
    Expect(gGame->MapDataValid() == 0, "a monster of no creature type is refused");
    gGame->m_map[10][10] = saved;
    gGame->m_map[10][10].m_tileIndex = MAP_CELL_GROUND_TILE_COUNT;
    Expect(gGame->MapDataValid() == 0, "a ground tile past the table is refused");
    gGame->m_map[10][10] = saved;
    gGame->m_map[10][10].m_triggerType = MAP_TRIGGER_EVENT | MAP_OBJECT_TOWN;
    Expect(gGame->MapDataValid() == 0, "a town cell without a town record is refused");
    gGame->m_map[10][10] = saved;
    Expect(gGame->MapDataValid() != 0, "the map is valid again");
}

// Week turns with the empty tavern slots of players not in the game.
void WeekWithAbsentPlayers() {
    gGame->m_players[3].m_availableHeroIds[0] = HERO_ID_NONE;
    gGame->m_players[3].m_availableHeroIds[1] = HERO_ID_NONE;
    gGame->PerWeek();
    Expect(gGame->m_players[3].m_availableHeroIds[0] >= 0, "an absent player's tavern is drawn");
}

// Four-player campaign scenarios read a fourth crest from a three-entry table.
void CampaignCrests() {
    gNumHumanPlayers = 1;
    gHumanPlayer[0] = 1;
    gGame->InitEntireCampaign(1);
    bool distinct = true;
    for (int i = 0; i < gGame->m_playerCount; i++)
        for (int j = i + 1; j < gGame->m_playerCount; j++)
            distinct = distinct && gGame->m_players[i].m_color != gGame->m_players[j].m_color;
    Expect(distinct, "campaign crests are distinct");
}

// A word wider than a multi-line field: LineLength counted lines without
// end (the editor hung while typing a long word into the map description),
// and both it and DrawBoundedString read before the text on the first line.
void LongWords() {
    font* small = gResourceManager->GetFont(const_cast<char*>("smalfont.fnt"));
    char word[64];
    memset(word, 'W', sizeof(word) - 1);
    word[sizeof(word) - 1] = 0;
    i32 lines = small->LineLength(word, 40);
    Expect(lines > 1 && lines < 64, "a long word is counted over several lines");
    char sentence[] = "short WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW end";
    Expect(small->LineLength(sentence, 40) >= 3, "a long word inside a sentence is broken");
    small->DrawBoundedString(word, 10, 10, 40, 60, 0, 0);
    Expect(true, "a long word is drawn in a bounded box");
    // Without the fix this does not return, as in the original.
    if (kFixBugs) {
        char lines2[] = "one\ntwo";
        char joined[] = "onetwo";
        Expect(small->LineWidth(lines2) == small->LineWidth(joined), "the widths of two lines are added up");
    }
    gResourceManager->Dispose(small);
}

}  // namespace

int main() {
    const char* data = std::getenv("HOMM1_DATA");
    if (data == nullptr || data[0] == '\0') {
        std::printf("skipped: needs HOMM1_DATA\n");
        return 77;
    }
    setenv("SDL_VIDEODRIVER", "dummy", 0);
    // SIGTERM ends the program at once (timeout, ctest); SDL would turn it into
    // a quit event that a hung loop never reads.
    setenv("SDL_NO_SIGNAL_HANDLERS", "1", 0);
    setenv("SDL_AUDIO_DRIVER", "dummy", 0);
    setenv("HOMM1_NO_DIALOGS", "1", 1);
    const char* temporary = std::getenv("TMPDIR");
    std::string config = std::string(temporary != nullptr && temporary[0] != '\0' ? temporary : "/tmp")
                         + "/homm1-game-regressions-XXXXXX";
    if (mkdtemp(config.data()) == nullptr)
        return 1;
    setenv("HOMM1_CONFIG", config.c_str(), 1);
    // Every message is answered with a key.
    std::string replay = config + "/answers.replay";
    std::ofstream answers(replay);
    for (int i = 0; i < 600; i++)
        answers << (i == 0 ? "200" : "+200") << " key enter\n";
    answers.close();
    setenv("HOMM1_INPUT_REPLAY", replay.c_str(), 1);
    setenv("HOMM1_TIME_SCALE", "20", 0);
    if (!KBStartHost(data, "/I0", 0))
        return 1;
    StartGame();
    NewGame("AES31000.MAP");
    SpellBookKeepsBoatTable();
    ObeliskValueWithoutUltimate();
    MineFlagOutsideTheMap();
    RouteLeavingTheGrid();
    MapChecks();
    WeekWithAbsentPlayers();
    CampaignCrests();
    LongWords();
    StartingHeroAmongTheLords();
    NewGame("AES31000.MAP");
    EnterAdventure();
    TownGateWithoutTowns();
    TeleportOutOfSight();
    HeroWithoutAnOwner();
    std::error_code error;
    std::filesystem::remove_all(config, error);
    if (error)
        std::fprintf(stderr, "could not remove %s\n", config.c_str());
    std::fflush(stdout);
    std::_Exit(gFailures != 0 ? 1 : 0);
}
