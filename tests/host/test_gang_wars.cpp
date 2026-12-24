// 006 T045: the core's gang-war functions (common/mods/gang_wars) against the game's own, with the
// game's policy: on random worlds, AddKillToProvocation, PickZoneToAttack,
// UpdateTerritoryUnderControlPercentage and FillZonesWithGangColours leave exactly what the
// decompilation's versions (copied below, Control/gangwars.cpp and Core/zones.cpp) leave. Then what
// each part of a mod's policy changes.
#include "doctest.h"

#include <cmath>
#include <cstring>
#include <map>
#include <random>
#include <vector>

#include "common/mods/gang_wars.h"

using namespace gtasamf::game;
namespace gw = gtasamf::mods::gang_wars;
using gtasamf::mods::GangPolicy;

namespace {

// --- a world, behind a gtasamf_embed_gang_wars ---
constexpr int kZones = 24, kInfos = 12;
struct World {
    CZone zones[kZones];
    CZoneInfo infos[kInfos];
    gtasamf_u16 zone_count = kZones, info_count = kInfos;
    Bool8 can_trigger = 0, on_mission = 0, training = 0;
    float provocation = 0, difficulty = 0, territory = 0;
    gtasamf_i32 num_specific = 0, specific[6] = {}, gang1 = -1, gang2 = -1, state = 0, state2 = 0, ferocity = 0;
    gtasamf_i32 ratings[3] = {-1, -1, -1}, rating_strength[3] = {-1, -1, -1};
    CZoneInfo* info_to_fight = nullptr;
    CZone* zone_to_fight = nullptr;
    CVector point_of_attack{}, coors_at_start{}, player{};
    gtasamf_u32 time_started = 0, time_ms = 0;
    CAutomobile* drive_by_car = nullptr;
    gtasamf_u8 colour_r[10], colour_g[10], colour_b[10];
    bool can_start[kInfos];
    std::vector<int> sequence;
    std::map<int, float> stats;
};
World g_world;

gtasamf_bool8 on_mission() { return g_world.on_mission; }
void init_sequence(gtasamf_i32 n)
{
    // CCarCtrl's is random: a fixed shuffle per world here
    g_world.sequence.resize(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) g_world.sequence[static_cast<std::size_t>(i)] = (i * 7 + 3) % n;
}
gtasamf_i32 sequence(gtasamf_i32 e) { return g_world.sequence[static_cast<std::size_t>(e)]; }
float distance(CZone* a, CZone* b)
{
    const float ax = (a->x1 + a->x2) * 0.5f, ay = (a->y1 + a->y2) * 0.5f;
    const float bx = (b->x1 + b->x2) * 0.5f, by = (b->y1 + b->y2) * 0.5f;
    return std::sqrt((ax - bx) * (ax - bx) + (ay - by) * (ay - by)) / 40.0f;
}
CVector player_coors(gtasamf_i32) { return g_world.player; }
CZoneInfo* zone_info_at(const CVector*, CZone** z)
{
    *z = &g_world.zones[3];
    return &g_world.infos[g_world.zones[3].ZoneInfoIndex];
}
gtasamf_bool8 can_start(CZoneInfo* info) { return g_world.can_start[info - g_world.infos]; }
float get_stat(gtasamf_u16 id) { return g_world.stats[id]; }
void set_stat(gtasamf_u16 id, float v) { g_world.stats[id] = v; }
char g_text[] = "text";
char* text_get(const char*) { return g_text; }
void add_message(char*, gtasamf_u32, gtasamf_u16, gtasamf_bool8) {}
void add_brief(char*, gtasamf_i32, gtasamf_i32, gtasamf_i32, gtasamf_i32, gtasamf_i32, gtasamf_i32, char*) {}
void clear_streets() {}
void tell_gang(gtasamf_i32) {}

gtasamf_embed_gang_wars table()
{
    World& w = g_world;
    gtasamf_embed_gang_wars t;
    std::memset(&t, 0, sizeof t);
    t.struct_size = sizeof t;
    t.NavigationZoneArray = w.zones;
    t.TotalNumberOfNavigationZones = &w.zone_count;
    t.ZoneInfoArray = w.infos;
    t.TotalNumberOfZoneInfos = &w.info_count;
    t.bCanTriggerGangWarWhenOnAMission = &w.can_trigger;
    t.Provocation = &w.provocation;
    t.NumSpecificZones = &w.num_specific;
    t.aSpecificZones = w.specific;
    t.Gang1 = &w.gang1;
    t.Gang2 = &w.gang2;
    t.pZoneInfoToFightOver = &w.info_to_fight;
    t.pZoneToFightOver = &w.zone_to_fight;
    t.PointOfAttack = &w.point_of_attack;
    t.CoorsOfPlayerAtStartOfWar = &w.coors_at_start;
    t.Difficulty = &w.difficulty;
    t.TerritoryUnderControlPercentage = &w.territory;
    t.State = &w.state;
    t.State2 = &w.state2;
    t.TimeStarted = &w.time_started;
    t.WarFerocity = &w.ferocity;
    t.bTrainingMission = &w.training;
    t.pDriveByCar = &w.drive_by_car;
    t.GangRatings = w.ratings;
    t.GangRatingStrength = w.rating_strength;
    t.gaGangColoursR = w.colour_r;
    t.gaGangColoursG = w.colour_g;
    t.gaGangColoursB = w.colour_b;
    t.m_snTimeInMilliseconds = &w.time_ms;
    t.IsPlayerOnAMission = &on_mission;
    t.InitSequence = &init_sequence;
    t.FindSequenceElement = &sequence;
    t.Calc2DDistanceBetween2Zones = &distance;
    t.FindPlayerCoors = &player_coors;
    t.GetZoneInfo = &zone_info_at;
    t.CanPlayerStartAGangWarHere = &can_start;
    t.GetStatValue = &get_stat;
    t.SetStatValue = &set_stat;
    t.text_get = &text_get;
    t.AddMessage = &add_message;
    t.AddToPreviousBriefArray = &add_brief;
    t.ClearTheStreets = &clear_streets;
    t.TellGangMembersTo = &tell_gang;
    return t;
}

void random_world(std::mt19937& rng)
{
    World& w = g_world;
    w = World{};
    auto r = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); };
    for (CZone& z : w.zones) {
        z = CZone{};
        // around the Families' home (2500, -1666), so the home test both passes and fails
        z.x1 = static_cast<std::int16_t>(r(1800, 3000));
        z.x2 = static_cast<std::int16_t>(z.x1 + r(50, 700));
        z.y1 = static_cast<std::int16_t>(r(-2300, -1300));
        z.y2 = static_cast<std::int16_t>(z.y1 + r(50, 700));
        z.ZoneInfoIndex = static_cast<std::uint16_t>(r(0, 3) == 0 ? 0 : r(1, kInfos - 1));
    }
    for (int i = 0; i < kInfos; ++i) {
        CZoneInfo& info = w.infos[i];
        std::memset(&info, 0, sizeof info);
        for (auto& s : info.aGangStrengths) s = static_cast<std::uint8_t>(r(0, 2) == 0 ? 0 : r(0, 40));
        info.ZonePopulationType = static_cast<std::uint8_t>(r(0, 31));
        info.bNoCops = static_cast<std::uint8_t>(r(0, 1));
        w.can_start[i] = r(0, 3) != 0;
    }
    for (int g = 0; g < 10; ++g) {
        w.colour_r[g] = static_cast<std::uint8_t>(r(0, 255));
        w.colour_g[g] = static_cast<std::uint8_t>(r(0, 255));
        w.colour_b[g] = static_cast<std::uint8_t>(r(0, 255));
    }
    w.player = CVector{static_cast<float>(r(1800, 3500)), static_cast<float>(r(-2300, -1000)), 10.0f};
    w.can_trigger = static_cast<Bool8>(r(0, 1));
    w.on_mission = static_cast<Bool8>(r(0, 1));
    w.num_specific = r(0, 2) == 0 ? r(1, 6) : 0;
    for (auto& s : w.specific) s = r(0, kZones - 1);
    w.stats[237] = static_cast<float>(r(0, 20));
}

// --- the game's own, from the decompilation (PEDTYPE_GANG1 7, PEDTYPE_GANG3 9; Ballas 0, Families 1,
// Vagos 2), over the same world ---
void game_add_kill_to_provocation(gtasamf_i32 PedType)
{
    World& w = g_world;
    if (w.can_trigger || !on_mission()) {
        if (PedType == 7 || PedType == 9) {
            if (w.num_specific) {
                for (gtasamf_i32 C = 0; C < w.num_specific; C++)
                    if (w.infos[w.zones[w.specific[C]].ZoneInfoIndex].aGangStrengths[PedType - 7] > 0) {
                        w.provocation += 1.0f;
                        return;
                    }
            } else {
                w.provocation += 1.0f;
            }
        }
    }
}

bool game_pick_zone_to_attack()
{
    World& w = g_world;
    init_sequence(w.zone_count);
    for (int Zone = 0; Zone < w.zone_count; Zone++) {
        int ZoneToTry = sequence(Zone);
        if (!w.zones[ZoneToTry].ZoneInfoIndex) continue;
        unsigned InfoZoneToTry = w.zones[ZoneToTry].ZoneInfoIndex;
        int TotalEnemyStrength = w.infos[InfoZoneToTry].aGangStrengths[0] + w.infos[InfoZoneToTry].aGangStrengths[2];
        if (TotalEnemyStrength < 20) continue;
        for (int PlayerZone = 0; PlayerZone < w.zone_count; PlayerZone++) {
            if (!w.zones[PlayerZone].ZoneInfoIndex) continue;
            if (w.zones[PlayerZone].x1 > 2500.0f || w.zones[PlayerZone].x2 < 2500.0f || w.zones[PlayerZone].y1 > -1666.0f ||
                w.zones[PlayerZone].y2 < -1666.0f) {
                unsigned PlayerInfoZoneToTry = w.zones[PlayerZone].ZoneInfoIndex;
                if (w.infos[PlayerInfoZoneToTry].aGangStrengths[1] > 15) {
                    if (distance(&w.zones[ZoneToTry], &w.zones[PlayerZone]) < 10.0f) {
                        if (w.infos[InfoZoneToTry].aGangStrengths[0] > w.infos[InfoZoneToTry].aGangStrengths[2])
                            w.gang1 = 0;
                        else
                            w.gang1 = 2;
                        w.info_to_fight = &w.infos[PlayerInfoZoneToTry];
                        w.zone_to_fight = &w.zones[PlayerZone];
                        w.point_of_attack = CVector{(w.zone_to_fight->x1 + w.zone_to_fight->x2) * 0.5f,
                                                    (w.zone_to_fight->y1 + w.zone_to_fight->y2) * 0.5f, 10.0f};
                        const float dx = w.point_of_attack.x - w.player.x, dy = w.point_of_attack.y - w.player.y;
                        if (std::sqrt(dx * dx + dy * dy) > 60.0f) return true;
                    }
                }
            }
        }
    }
    return false;
}

void game_update_territory_under_control_percentage()
{
    World& w = g_world;
    int PlayerControlledZones = 0, Enemy1ControlledZones = 0, Enemy2ControlledZones = 0;
    for (int Zone = 0; Zone < w.zone_count; Zone++) {
        if (!w.zones[Zone].ZoneInfoIndex) continue;
        const CZoneInfo& info = w.infos[w.zones[Zone].ZoneInfoIndex];
        int TotalEnemyStrength = info.aGangStrengths[0] + info.aGangStrengths[2];
        int PlayerStrength = info.aGangStrengths[1];
        if (TotalEnemyStrength || PlayerStrength) {
            if (TotalEnemyStrength > PlayerStrength) {
                if (info.aGangStrengths[0] > info.aGangStrengths[2]) Enemy1ControlledZones++;
                else Enemy2ControlledZones++;
            } else {
                PlayerControlledZones++;
            }
        }
    }
    set_stat(236, static_cast<float>(PlayerControlledZones));
    set_stat(237, std::max(static_cast<float>(PlayerControlledZones), get_stat(237)));
    if (Enemy1ControlledZones + Enemy2ControlledZones + PlayerControlledZones == 0) {
        w.territory = 0.0f;
        return;
    }
    w.territory = static_cast<float>(PlayerControlledZones) /
                  static_cast<float>(Enemy1ControlledZones + Enemy2ControlledZones + PlayerControlledZones);
    w.ratings[0] = 1;
    w.rating_strength[0] = PlayerControlledZones;
    w.ratings[1] = 0;
    w.rating_strength[1] = Enemy1ControlledZones;
    w.ratings[2] = 2;
    w.rating_strength[2] = Enemy2ControlledZones;
    bool bChangeMade = true;
    while (bChangeMade) {
        bChangeMade = false;
        for (int C = 0; C < 2; C++)
            if (w.rating_strength[C] < w.rating_strength[C + 1]) {
                std::swap(w.ratings[C], w.ratings[C + 1]);
                std::swap(w.rating_strength[C], w.rating_strength[C + 1]);
                bChangeMade = true;
            }
    }
}

void game_fill_zones_with_gang_colours(bool bSwitchOff)
{
    World& w = g_world;
    for (int I = 0; I < w.info_count; I++) {
        int ResultR = 0, ResultG = 0, ResultB = 0, TotalGangStrength = 0;
        for (int Gang = 0; Gang < 10; Gang++)
            if (Gang == 0 || Gang == 1 || Gang == 2) {
                int StrengthOfThisGang = w.infos[I].aGangStrengths[Gang];
                TotalGangStrength += StrengthOfThisGang;
                ResultR += StrengthOfThisGang * w.colour_r[Gang];
                ResultG += StrengthOfThisGang * w.colour_g[Gang];
                ResultB += StrengthOfThisGang * w.colour_b[Gang];
            }
        if (TotalGangStrength != 0 && !bSwitchOff && can_start(&w.infos[I])) w.infos[I].RadarMode = 1;
        else w.infos[I].RadarMode = 0;
        w.infos[I].RadarAlpha = static_cast<std::uint8_t>(std::min(120, TotalGangStrength * 3));
        if (TotalGangStrength) w.infos[I].RadarAlpha = std::max<std::uint8_t>(w.infos[I].RadarAlpha, 55);
        TotalGangStrength = std::max(TotalGangStrength, 1);
        w.infos[I].RadarRed = static_cast<std::uint8_t>(ResultR / TotalGangStrength);
        w.infos[I].RadarGreen = static_cast<std::uint8_t>(ResultG / TotalGangStrength);
        w.infos[I].RadarBlue = static_cast<std::uint8_t>(ResultB / TotalGangStrength);
    }
}

// what the five leave behind, comparable (pointers as indices)
struct Outcome {
    float provocation, territory, point[3];
    gtasamf_i32 gang1, ratings[3], strength[3];
    long info_to_fight, zone_to_fight;
    std::map<int, float> stats;
    std::vector<std::uint8_t> infos;
    bool picked;
    bool operator==(const Outcome& o) const
    {
        return provocation == o.provocation && territory == o.territory && std::memcmp(point, o.point, sizeof point) == 0 &&
               gang1 == o.gang1 && std::memcmp(ratings, o.ratings, sizeof ratings) == 0 &&
               std::memcmp(strength, o.strength, sizeof strength) == 0 && info_to_fight == o.info_to_fight &&
               zone_to_fight == o.zone_to_fight && stats == o.stats && infos == o.infos && picked == o.picked;
    }
};
Outcome outcome(bool picked)
{
    const World& w = g_world;
    Outcome o{};
    o.provocation = w.provocation;
    o.territory = w.territory;
    o.point[0] = w.point_of_attack.x;
    o.point[1] = w.point_of_attack.y;
    o.point[2] = w.point_of_attack.z;
    o.gang1 = w.gang1;
    std::memcpy(o.ratings, w.ratings, sizeof o.ratings);
    std::memcpy(o.strength, w.rating_strength, sizeof o.strength);
    o.info_to_fight = w.info_to_fight ? static_cast<long>(w.info_to_fight - w.infos) : -1;
    o.zone_to_fight = w.zone_to_fight ? static_cast<long>(w.zone_to_fight - w.zones) : -1;
    o.stats = w.stats;
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(w.infos);
    o.infos.assign(bytes, bytes + sizeof w.infos);
    o.picked = picked;
    return o;
}

struct Access {
    gtasamf_embed_gang_wars t = table();
    Access() { gw::set_access(&t); }
    ~Access()
    {
        gw::set_access(nullptr);
        gw::set_policy_override(nullptr);
    }
};

} // namespace

TEST_CASE("gang wars: with the game's policy, the five do what the game's do")
{
    Access a;
    const GangPolicy game = GangPolicy::game_default();
    gw::set_policy_override(&game);
    for (unsigned seed = 1; seed <= 300; ++seed) {
        CAPTURE(seed);
        std::mt19937 rng(seed);
        random_world(rng);
        const World start = g_world;
        const int ped_type = static_cast<int>(seed % 12) + 5; // around PEDTYPE_GANG1..10
        const bool switch_off = seed % 5 == 0;

        game_add_kill_to_provocation(ped_type);
        const bool game_picked = game_pick_zone_to_attack();
        game_update_territory_under_control_percentage();
        game_fill_zones_with_gang_colours(switch_off);
        const Outcome expected = outcome(game_picked);

        g_world = start;
        gw::add_kill_to_provocation(ped_type);
        const bool picked = gw::pick_zone_to_attack();
        gw::update_territory_under_control_percentage();
        gw::fill_zones_with_gang_colours(switch_off);
        CHECK(outcome(picked) == expected);
    }
}

TEST_CASE("gang wars: active only with a policy that differs and the game's table")
{
    const GangPolicy game = GangPolicy::game_default();
    GangPolicy other = game;
    other.zone_colour_mode = 1;
    gw::set_policy_override(&other);
    CHECK_FALSE(gw::active()); // no table
    {
        Access a;
        gw::set_policy_override(&game);
        CHECK_FALSE(gw::active());
        gw::set_policy_override(&other);
        CHECK(gw::active());
    }
}

TEST_CASE("gang wars: what a mod's policy changes")
{
    Access a;
    std::mt19937 rng(7);
    random_world(rng);
    World& w = g_world;
    w.can_trigger = 1;
    w.num_specific = 0;
    GangPolicy p = GangPolicy::game_default();

    SUBCASE("a fightable gang's kills provoke; the Families' never")
    {
        p.fightable[7] = true; // the Aztecas
        p.fightable[1] = true; // Grove: ignored
        gw::set_policy_override(&p);
        gw::add_kill_to_provocation(7 + 7);
        CHECK(w.provocation == 1.0f);
        gw::add_kill_to_provocation(7 + 1);
        CHECK(w.provocation == 1.0f);
        gw::add_kill_to_provocation(7 + 3); // the Rifa, not fightable
        CHECK(w.provocation == 1.0f);
    }
    SUBCASE("the Ballas not fightable: their kills don't provoke")
    {
        p.fightable[0] = false;
        gw::set_policy_override(&p);
        gw::add_kill_to_provocation(7);
        CHECK(w.provocation == 0.0f);
    }
    SUBCASE("zone colour mode 1 blends every gang")
    {
        for (CZoneInfo& info : w.infos) std::memset(info.aGangStrengths, 0, sizeof info.aGangStrengths);
        w.infos[0].aGangStrengths[7] = 10; // only the Aztecas
        w.can_start[0] = true;
        gw::set_policy_override(&p);
        gw::fill_zones_with_gang_colours(false);
        CHECK(w.infos[0].RadarAlpha == 0); // the game's: the Aztecas don't colour the map
        CHECK(int(w.infos[0].RadarMode) == 0);
        p.zone_colour_mode = 1;
        gw::fill_zones_with_gang_colours(false);
        CHECK(w.infos[0].RadarRed == w.colour_r[7]);
        CHECK(w.infos[0].RadarGreen == w.colour_g[7]);
        CHECK(w.infos[0].RadarBlue == w.colour_b[7]);
        CHECK(w.infos[0].RadarAlpha == 55); // 10 * 3, at least 55
        CHECK(int(w.infos[0].RadarMode) == 1);
    }
    SUBCASE("a fightable gang's zones count as theirs, the strongest of them winning")
    {
        for (CZone& z : w.zones) z.ZoneInfoIndex = 1;
        std::memset(w.infos[1].aGangStrengths, 0, sizeof w.infos[1].aGangStrengths);
        w.infos[1].aGangStrengths[1] = 10; // the Families
        w.infos[1].aGangStrengths[7] = 15; // the Aztecas, stronger
        gw::set_policy_override(&p);
        gw::update_territory_under_control_percentage();
        CHECK(w.territory == 1.0f); // the game's: the Aztecas don't hold zones
        p.fightable[7] = true;
        gw::update_territory_under_control_percentage();
        CHECK(w.territory == 0.0f);
        CHECK(w.ratings[0] == 7);
        CHECK(w.rating_strength[0] == kZones);
        CHECK(w.stats[236] == 0.0f);
    }
    SUBCASE("defensive wars anywhere: the zone at the Families' home can be attacked")
    {
        for (CZone& z : w.zones) {
            // every zone around the home point, the Families weak
            z.x1 = 2400;
            z.x2 = 2600;
            z.y1 = -1700;
            z.y2 = -1600;
            z.ZoneInfoIndex = 1;
        }
        std::memset(w.infos[1].aGangStrengths, 0, sizeof w.infos[1].aGangStrengths);
        w.infos[1].aGangStrengths[0] = 30;
        w.player = CVector{0, 0, 0};
        gw::set_policy_override(&p);
        CHECK_FALSE(gw::pick_zone_to_attack());
        p.defensive_wars_anywhere = true;
        CHECK(gw::pick_zone_to_attack());
        CHECK(w.gang1 == 0);
    }
}
