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
#include <BASE/bitmap.h>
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
#include <SOURCE/army.h>
#include <SOURCE/artifactTypes.h>
#include <SOURCE/campaignTypes.h>
#include <SOURCE/combatManager.h>
#include <SOURCE/creatureTypes.h>
#include <SOURCE/EVENTS.h>
#include <SOURCE/game.h>
#include <SOURCE/hero.h>
#include <SOURCE/kbwin.h>
#include <SOURCE/mapCell.h>
#include <SOURCE/mapObjectTypes.h>
#include <SOURCE/philAI.h>
#include <SOURCE/playerData.h>
#include <SOURCE/resourceTypes.h>
#include <SOURCE/searchArray.h>
#include <SOURCE/townManager.h>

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
    // A map whose header counts no obelisks divided the value by zero.
    i8 savedCount = gGame->m_obeliskCount;
    gGame->m_obeliskCount = 0;
    if (gGame->m_ultimateArtifactId == ARTIFACT_NONE)
        gGame->m_ultimateArtifactId = ARTIFACT_ULTIMATE_BOOK;
    Expect(gPhilAI->TurnValueOfObelisk(1) == 0.0f, "no obelisk value without obelisks");
    gGame->m_obeliskCount = savedCount;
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
    for (i8 availability : {HERO_AVAILABILITY_UNAVAILABLE, HERO_AVAILABILITY_IN_TAVERN}) {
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


// A commander's Attack and Defense were added into the stack's 8-bit
// attack and defense, which wrapped negative above 127.
void CommanderStatsHoldInTheirByte() {
    hero* commander = &gGame->m_heroRecs[5];
    i8 savedAttack = commander->m_primaryStats[HERO_PRIMARY_ATTACK];
    i8 savedDefense = commander->m_primaryStats[HERO_PRIMARY_DEFENSE];
    hero* savedHero = gCombatManager->m_heroes[0];
    commander->m_primaryStats[HERO_PRIMARY_ATTACK] = 120;
    commander->m_primaryStats[HERO_PRIMARY_DEFENSE] = 120;
    gCombatManager->m_heroes[0] = commander;
    army* stack = new army;
    stack->Init(CREATURE_DRAGON, 1, 0, 0);
    Expect(stack->m_stats.attack == ARMY_STAT_MAX && stack->m_stats.defense == ARMY_STAT_MAX,
           "a commander's skill of 120 holds the stack's attack and defense at 127");
    delete stack;
    gCombatManager->m_heroes[0] = savedHero;
    commander->m_primaryStats[HERO_PRIMARY_ATTACK] = savedAttack;
    commander->m_primaryStats[HERO_PRIMARY_DEFENSE] = savedDefense;
}

// A berserk stack with nothing to attack: a flier drew hexes without end,
// a walker that drew a blocked direction was left without an action.
void BerserkWithNothingToAttack() {
    hexcell savedCells[COMBAT_HEX_COUNT];
    memcpy(savedCells, gCombatManager->m_hexCells, sizeof(savedCells));
    for (int i = 0; i < COMBAT_HEX_COUNT; i++) {
        gCombatManager->m_hexCells[i].m_occupantSide = COMBAT_SIDE_NONE;
        gCombatManager->m_hexCells[i].m_obstacleIndex = COMBAT_OBSTACLE_NONE;
    }
    // Hex 0 is a corner the flier's draws (1-43) never pick.
    gCombatManager->m_hexCells[0].m_occupantSide = 0;
    gCombatManager->m_hexCells[0].m_occupantIndex = 0;
    hero* savedHero = gCombatManager->m_heroes[0];
    gCombatManager->m_heroes[0] = nullptr;
    army* stack = new army;
    stack->Init(CREATURE_GRIFFIN, 5, 0, 0);
    stack->m_hex = 0;
    gNextAction = ACTION_NONE;
    stack->GoBerserk();
    Expect(gNextAction == ACTION_SKIP_TURN, "a berserk flier with nothing to reach waits");
    // A walker whose neighbours are all obstacles.
    stack->Init(CREATURE_PEASANT, 5, 0, 0);
    stack->m_hex = 0;
    for (int direction = COMBAT_DIRECTION_ADJACENT_FIRST; direction <= COMBAT_DIRECTION_ADJACENT_LAST;
         direction++) {
        i16 next = GetAdjacentCellIndexNoArmy(0, direction);
        if (ValidHex(next))
            gCombatManager->m_hexCells[next].m_obstacleIndex = 0;
    }
    gNextAction = ACTION_NONE;
    stack->GoBerserk();
    Expect(gNextAction == ACTION_SKIP_TURN, "a berserk walker that cannot move waits");
    delete stack;
    gCombatManager->m_heroes[0] = savedHero;
    memcpy(gCombatManager->m_hexCells, savedCells, sizeof(savedCells));
    gNextAction = ACTION_NONE;
}


// MaxBuyableCreatures kept only the last resource's (gold's) count.
void AffordableCreaturesNeedEveryResource() {
    i32 cost[RESOURCE_COUNT];
    i32 saved[RESOURCE_COUNT];
    int creature = CREATURE_DRAGON;
    GetMonsterCost(creature, cost);
    int scarce = RESOURCE_FIRST;
    while (scarce < RESOURCE_GOLD && cost[scarce] == 0)
        scarce++;
    gCurPlayerData = &gGame->m_players[0];
    memcpy(saved, gCurPlayerData->m_resources, sizeof(saved));
    for (int i = RESOURCE_FIRST; i < RESOURCE_COUNT; i++)
        gCurPlayerData->m_resources[i] = 1000;
    gCurPlayerData->m_resources[RESOURCE_GOLD] = 1000000;
    gCurPlayerData->m_resources[scarce] = 0;
    Expect(scarce < RESOURCE_GOLD && gPhilAI->MaxBuyableCreatures(creature) == 0,
           "a creature whose rare resource is missing is not affordable");
    memcpy(gCurPlayerData->m_resources, saved, sizeof(saved));
}

// The value of the stack a purchase replaces was read from the creature
// numbered like its slot.
void ReplacedStackIsTheWeakest() {
    hero* buyer = &gGame->m_heroRecs[6];
    armyGroup saved = buyer->m_army;
    const int types[ARMY_GROUP_SLOT_COUNT] = {CREATURE_DRAGON, CREATURE_GRIFFIN, CREATURE_UNICORN,
                                              CREATURE_CENTAUR, CREATURE_PEASANT};
    for (int i = 0; i < ARMY_GROUP_SLOT_COUNT; i++) {
        buyer->m_army.m_creatureTypes[i] = types[i];
        buyer->m_army.m_creatureCounts[i] = 1;
    }
    i32 count = 0;
    i32 value = 0;
    i32 slot = -1;
    gPhilAI->EvaluateOneTimeCreaturePurchase(buyer, CREATURE_GOBLIN, 1, true, count, value, slot);
    Expect(slot == ARMY_GROUP_SLOT_COUNT - 1, "a purchase replaces the weakest stack (the peasant)");
    buyer->m_army = saved;
}

// ResetHeroRVs measured the y distance to a hero with the hero's x.
void HeroDistanceUsesY() {
    hero* far = &gGame->m_heroRecs[7];
    i16 savedX = far->m_x;
    i16 savedY = far->m_y;
    far->m_x = 10;
    far->m_y = 40;
    gHeroLiveChance[7] = 50;
    ResetHeroRVs(true, 10, 10);
    Expect(gHeroLiveChance[7] == 50, "a hero 30 cells away is not reset as near");
    far->m_x = savedX;
    far->m_y = savedY;
}

// BuildPath accepted a node from another cell when one coordinate matched.
void RouteThroughAStaleNode() {
    gSearchArray->Clear();
    searchNode& node = gSearchArray->m_cells[20][20];
    node.x = 20;
    node.y = 21;
    node.visited = 1;
    node.distance = 1;
    node.direction = MAP_DIRECTION_EAST;
    Expect(gSearchArray->BuildPath(19, 20, 20, 20, 100) == 0, "a node left from another cell ends the route");
}

// A site's random artifact for a hero with no free slot was lost.
void RandomArtifactWithoutAFreeSlot() {
    hero* bearer = &gGame->m_heroRecs[8];
    i8 savedArtifacts[HERO_ARTIFACT_SLOT_COUNT];
    memcpy(savedArtifacts, bearer->m_artifacts, sizeof(savedArtifacts));
    i8 savedOwner = bearer->m_owner;
    bearer->m_owner = 0;
    memset(bearer->m_artifacts, ARTIFACT_FIRST, sizeof(bearer->m_artifacts));
    i32 gold = gGame->m_players[0].m_resources[RESOURCE_GOLD];
    i32 artifact = gAdvManager->GiveRandomArtifact(&gAdvManager->m_mapData[30][30], bearer);
    Expect(artifact == ARTIFACT_NONE && gGame->m_players[0].m_resources[RESOURCE_GOLD] == gold + 1000,
           "a hero with every slot full is paid 1000 gold for a site's artifact");
    gGame->m_players[0].m_resources[RESOURCE_GOLD] = gold;
    memcpy(bearer->m_artifacts, savedArtifacts, sizeof(savedArtifacts));
    bearer->m_owner = savedOwner;
}


// The computer's campfire cleared the ambient sound at the view's centre
// instead of its own cell; a computer hero with every slot full lost the
// map artifacts it walked onto.
void ComputerCampfireAndFullHero() {
    hero* visitor = &gGame->m_heroRecs[9];
    i8 savedOwner = visitor->m_owner;
    i8 savedArtifacts[HERO_ARTIFACT_SLOT_COUNT];
    memcpy(savedArtifacts, visitor->m_artifacts, sizeof(savedArtifacts));
    visitor->m_owner = 1;
    i32 centreX = gAdvManager->m_mapOriginX + ADVMGR_VIEW_CENTER;
    i32 centreY = gAdvManager->m_mapOriginY + ADVMGR_VIEW_CENTER;
    int x = centreX < 36 ? 50 : 20;
    int y = 30;
    mapCell saved = gGame->m_map[x][y];
    i8 savedCentreSound = gGame->m_mapSounds[centreX][centreY];
    gGame->m_mapSounds[centreX][centreY] = 3;
    gGame->m_mapSounds[x][y] = 5;
    gGame->m_map[x][y].m_triggerType = MAP_EVENT_TRIGGER(MAP_OBJECT_CAMPFIRE);
    gGame->m_map[x][y].m_objectMetadata = (2 << CAMPFIRE_AMOUNT_SHIFT) | RESOURCE_WOOD;
    gAdvManager->DoAIEvent(&gGame->m_map[x][y], visitor, x, y);
    Expect(gGame->m_mapSounds[centreX][centreY] == 3 && gGame->m_mapSounds[x][y] == MAP_SOUND_NONE,
           "a computer's campfire silences its own cell, not the view's centre");
    gGame->m_map[x][y] = saved;
    gGame->m_map[x][y].m_triggerType = MAP_EVENT_TRIGGER(MAP_OBJECT_ARTIFACT);
    gGame->m_map[x][y].m_objectIndex = ARTIFACT_FIRST + 1;
    gGame->m_map[x][y].m_objectMetadata = ARTIFACT_EVENT_MODE_PICKUP;
    memset(visitor->m_artifacts, ARTIFACT_FIRST, sizeof(visitor->m_artifacts));
    gAdvManager->DoAIEvent(&gGame->m_map[x][y], visitor, x, y);
    Expect(gGame->m_map[x][y].m_triggerType == MAP_EVENT_TRIGGER(MAP_OBJECT_ARTIFACT),
           "a computer hero with every slot full leaves the artifact on the map");
    gGame->m_map[x][y] = saved;
    gGame->m_mapSounds[centreX][centreY] = savedCentreSound;
    memcpy(visitor->m_artifacts, savedArtifacts, sizeof(savedArtifacts));
    visitor->m_owner = savedOwner;
}

// Beside the map's east edge Summon Boat tried the cells past it, which
// GetCell answers with cell (0,0): with water there, the boat went to x 72.
void SummonBoatOnTheEdge() {
    const int x = MAP_CELL_GRID_SIZE - 1;
    const int y = 20;
    mapCell* map = &gGame->m_map[0][0];
    mapCell savedMap[MAP_CELL_GRID_SIZE][MAP_CELL_GRID_SIZE];
    memcpy(savedMap, gGame->m_map, sizeof(savedMap));
    boatRecord savedBoat = gGame->m_boats[0];
    i8 savedSlot = gGame->m_boatSlots[0];
    i16 savedOriginX = gAdvManager->m_mapOriginX;
    i16 savedOriginY = gAdvManager->m_mapOriginY;
    i8 savedHero = gGame->m_players[0].m_currentHero;
    for (int dx = -1; dx <= 0; dx++)
        for (int dy = -1; dy <= 1; dy++) {
            gGame->m_map[x + dx][y + dy].m_tileIndex = 2 * MAP_CELL_TILES_PER_TERRAIN;
            gGame->m_map[x + dx][y + dy].m_objectIndex = MAP_CELL_NO_FRAME;
        }
    gGame->m_map[x - 1][y].m_tileIndex = 0;
    map->m_tileIndex = 0;
    map->m_objectIndex = MAP_CELL_NO_FRAME;
    gGame->m_boatSlots[0] = 0;
    gGame->m_boats[0].heroId = static_cast<i8>(BOAT_VACATED_FLAG);
    gGame->m_boats[0].owner = 0;
    gGame->m_boats[0].x = 60;
    gGame->m_boats[0].y = 60;
    gCurPlayer = 0;
    gCurPlayerData = &gGame->m_players[0];
    gCurPlayerData->m_currentHero = gCurPlayerData->m_heroIds[0];
    gAdvManager->m_mapOriginX = x - ADVMGR_VIEW_CENTER;
    gAdvManager->m_mapOriginY = y - ADVMGR_VIEW_CENTER;
    b32 savedShowIt = gShowIt;
    gShowIt = false;
    gAdvManager->SummonBoat();
    gShowIt = savedShowIt;
    Expect(gGame->m_boats[0].x == x - 1 && gGame->m_boats[0].y == y,
           "Summon Boat on the map's edge puts the boat on the water beside the hero");
    memcpy(gGame->m_map, savedMap, sizeof(savedMap));
    gGame->m_boats[0] = savedBoat;
    gGame->m_boatSlots[0] = savedSlot;
    gAdvManager->m_mapOriginX = savedOriginX;
    gAdvManager->m_mapOriginY = savedOriginY;
    gGame->m_players[0].m_currentHero = savedHero;
}

// PNM31234 keeps towns without records under two monsters; once a monster
// was gone, its cell showed and selected town 0. The triggers stay as the
// map has them; such a cell has no record, and its lookups are left out.
void StrayTownsUnderMonsters() {
    NewGame("PNM31234.MAP");
    const int cells[][2] = {{7, 45}, {33, 61}};
    bool kept = true;
    bool recordless = true;
    for (const auto& c : cells) {
        mapCell* cell = &gGame->m_map[c[0]][c[1]];
        gAdvManager->EraseObj(cell, c[0], c[1]);
        kept = kept && MAP_TRIGGER_OBJECT(cell->m_triggerType) == MAP_OBJECT_TOWN;
        recordless = recordless && !gGame->CellHasRecord(c[0], c[1]);
    }
    Expect(kept, "a defeated monster on PNM31234 uncovers the town trigger the map keeps");
    Expect(recordless, "the uncovered town cells have no town record");
    bool towns = true;
    for (int i = 0; i < GAME_TOWN_COUNT; i++) {
        const town& t = gGame->m_castleRecs[i];
        if (MAP_CELL_IN_BOUNDS(t.m_x, t.m_y)
            && MAP_TRIGGER_OBJECT(gGame->m_map[t.m_x][t.m_y].m_triggerType) == MAP_OBJECT_TOWN)
            towns = towns && gGame->CellHasRecord(t.m_x, t.m_y)
                    && gGame->CellHasRecord(t.m_x - 1, t.m_y - 1);
    }
    bool heroes = true;
    for (int i = 0; i < GAME_HERO_COUNT; i++) {
        const hero& h = gGame->m_heroRecs[i];
        if (h.m_owner >= 0 && MAP_CELL_IN_BOUNDS(h.m_x, h.m_y)
            && MAP_TRIGGER_OBJECT(gGame->m_map[h.m_x][h.m_y].m_triggerType) == MAP_OBJECT_HERO)
            heroes = heroes && gGame->CellHasRecord(h.m_x, h.m_y);
    }
    Expect(towns && heroes, "real town and hero cells keep their records");
    NewGame("AES31000.MAP");
}


// The campaign's crests are read by player number, as the original reads
// them; only the fourth player's entry, past the three-entry table, is not
// read (its crest is random, as the value found there always made it).
void CampaignLordCrest() {
    i32 savedType = gGame->m_campaignType;
    i32 savedScenario = gGame->m_campaignScenario;
    i8 savedCount = gGame->m_playerCount;
    i16 savedColors[GAME_PLAYER_COUNT];
    for (int i = 0; i < GAME_PLAYER_COUNT; i++)
        savedColors[i] = gGame->m_players[i].m_color;
    bool retail = true;
    bool distinct = true;
    for (int scenario = CAMPAIGN_SCENARIO_5; scenario <= CAMPAIGN_SCENARIO_8; scenario++) {
        gGame->m_campaignType = CAMPAIGN_IRONFIST;
        gGame->m_campaignScenario = scenario;
        gGame->m_playerCount = GAME_PLAYER_COUNT;
        i16 crest = gCampaignScenarios[scenario].playerCrests[1];
        gGame->m_players[0].m_color = crest == PLAYER_COLOR_BLUE ? PLAYER_COLOR_GREEN : PLAYER_COLOR_BLUE;
        gGame->RandomizePlayerCrests();
        if (crest >= PLAYER_COLOR_BLUE && crest < PLAYER_COLOR_COUNT)
            retail = retail && gGame->m_players[1].m_color == crest;
        for (int a = 0; a < GAME_PLAYER_COUNT; a++)
            for (int b = a + 1; b < GAME_PLAYER_COUNT; b++)
                distinct = distinct && gGame->m_players[a].m_color != gGame->m_players[b].m_color;
    }
    Expect(retail, "campaign scenarios 5-8 give player 1 the crest of entry 1, as the original");
    Expect(distinct, "the fourth player's crest is drawn among the free ones");
    gGame->m_campaignType = savedType;
    gGame->m_campaignScenario = savedScenario;
    gGame->m_playerCount = savedCount;
    for (int i = 0; i < GAME_PLAYER_COUNT; i++)
        gGame->m_players[i].m_color = savedColors[i];
}


// ComputeUALoc tested player > 0: the first player never had the hint a
// computer player digs at.
void FirstPlayerUltimateHint() {
    playerData& first = gGame->m_players[0];
    playerData saved = first;
    i8 savedArtifact = gGame->m_ultimateArtifactId;
    if (gGame->m_ultimateArtifactId == ARTIFACT_NONE)
        gGame->m_ultimateArtifactId = ARTIFACT_ULTIMATE_BOOK;
    memset(first.m_puzzlePiecesRemoved, 0xFF, sizeof(first.m_puzzlePiecesRemoved));
    first.m_ultimateArtifactHintChance = 0;
    ComputeUALoc(0);
    Expect(first.m_ultimateArtifactHintChance > 0
               && first.m_ultimateArtifactHintX != PLAYER_ULTIMATE_HINT_NONE,
           "the first player gets the ultimate artifact hint");
    first = saved;
    gGame->m_ultimateArtifactId = savedArtifact;
}

// The "built today" flags held 32 towns: a build in towns 32-35 set bits
// of the first hero's id, which were never cleared.
void TownFlagsForEveryTown() {
    town* last = &gGame->m_castleRecs[GAME_TOWN_COUNT - 1];
    town saved = *last;
    i32 resources[RESOURCE_COUNT];
    memcpy(resources, gCurPlayerData->m_resources, sizeof(resources));
    i8 heroId = gGame->m_heroRecs[0].m_id;
    last->m_id = GAME_TOWN_COUNT - 1;
    memset(gGame->m_townBuiltToday, 0, sizeof(gGame->m_townBuiltToday));
    gPhilAI->BuildBuilding(last, BUILDING_SLOT_WELL);
    Expect(gGame->m_heroRecs[0].m_id == heroId, "a build in town 35 leaves the first hero's id");
    Expect(!CanBuild(last, BUILDING_SLOT_TAVERN), "town 35 has built today");
    memset(gGame->m_townBuiltToday, 0, sizeof(gGame->m_townBuiltToday));
    *last = saved;
    memcpy(gCurPlayerData->m_resources, resources, sizeof(resources));
}

// CopyTo's full-width branch added the rows without multiplying them by the
// row length, copying the wrong rows onto themselves.
void FullWidthCopy() {
    const int rows = 8;
    bitmap source(0, LOGICAL_SCREEN_WIDTH, rows);
    bitmap destination(0, LOGICAL_SCREEN_WIDTH, rows);
    for (int i = 0; i < LOGICAL_SCREEN_WIDTH * rows; i++) {
        source.m_pixels[i] = static_cast<u8>(i / LOGICAL_SCREEN_WIDTH + 1);
        destination.m_pixels[i] = 0xEE;
    }
    source.CopyTo(&destination, 0, 3, 0, 3, LOGICAL_SCREEN_WIDTH, 2);
    bool copied = true;
    for (int row = 0; row < rows; row++)
        for (int x = 0; x < LOGICAL_SCREEN_WIDTH; x++)
            copied = copied
                     && destination.m_pixels[row * LOGICAL_SCREEN_WIDTH + x]
                            == (row == 3 || row == 4 ? row + 1 : 0xEE);
    Expect(copied, "a full-width copy from row 3 writes rows 3 and 4");
}

// A crest the scenario's table gives that the first player already holds
// was drawn again without end; it is drawn among the free crests. The
// shipped scenarios name no crest at the entries the players read (entry 0
// is never read), so the test gives scenario 5's entries 1 and 2 crests:
// the first player's, and a free one, which the third player keeps unless
// the second player drew it.
void CampaignTakenCrest() {
    i32 savedType = gGame->m_campaignType;
    i32 savedScenario = gGame->m_campaignScenario;
    i8 savedCount = gGame->m_playerCount;
    i16 savedColors[GAME_PLAYER_COUNT];
    for (int i = 0; i < GAME_PLAYER_COUNT; i++)
        savedColors[i] = gGame->m_players[i].m_color;
    campaignScenario& scenario = gCampaignScenarios[CAMPAIGN_SCENARIO_5];
    i16 savedCrests[CAMPAIGN_CREST_COUNT];
    for (int i = 0; i < CAMPAIGN_CREST_COUNT; i++)
        savedCrests[i] = scenario.playerCrests[i];
    scenario.playerCrests[1] = PLAYER_COLOR_RED;
    scenario.playerCrests[2] = PLAYER_COLOR_YELLOW;
    gGame->m_campaignType = CAMPAIGN_IRONFIST;
    gGame->m_campaignScenario = CAMPAIGN_SCENARIO_5;
    gGame->m_playerCount = GAME_PLAYER_COUNT;
    gGame->m_players[0].m_color = PLAYER_COLOR_RED;
    gGame->RandomizePlayerCrests();
    bool distinct = true;
    for (int a = 0; a < GAME_PLAYER_COUNT; a++)
        for (int b = a + 1; b < GAME_PLAYER_COUNT; b++)
            distinct = distinct && gGame->m_players[a].m_color != gGame->m_players[b].m_color;
    // The second player's draw may take yellow first; then the third
    // player's table crest is taken too and drawn as well.
    Expect(distinct
               && (gGame->m_players[2].m_color == PLAYER_COLOR_YELLOW
                   || gGame->m_players[1].m_color == PLAYER_COLOR_YELLOW),
           "a table crest the first player holds is drawn among the free ones");
    for (int i = 0; i < CAMPAIGN_CREST_COUNT; i++)
        scenario.playerCrests[i] = savedCrests[i];
    gGame->m_campaignType = savedType;
    gGame->m_campaignScenario = savedScenario;
    gGame->m_playerCount = savedCount;
    for (int i = 0; i < GAME_PLAYER_COUNT; i++)
        gGame->m_players[i].m_color = savedColors[i];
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
    AffordableCreaturesNeedEveryResource();
    ReplacedStackIsTheWeakest();
    HeroDistanceUsesY();
    RouteThroughAStaleNode();
    RandomArtifactWithoutAFreeSlot();
    CommanderStatsHoldInTheirByte();
    BerserkWithNothingToAttack();
    ComputerCampfireAndFullHero();
    SummonBoatOnTheEdge();
    StrayTownsUnderMonsters();
    CampaignLordCrest();
    CampaignTakenCrest();
    FirstPlayerUltimateHint();
    TownFlagsForEveryTown();
    FullWidthCopy();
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
