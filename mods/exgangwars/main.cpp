// 006 T050: Extended Gang Wars, a port of Silent's ExGangWars 1.2 (MIT, see
// LICENSE) to gtasamf's host interface, in C++.
//
// The original patches the game's code. Here the same behaviour is the gang-war
// policy, which gtasamf applies on every build (research R9):
// - gang wars with every gang whose [GangN] CanFightWith is set (all of them by
// default; never the
//   Families, gang 2, "no matter what the player sets", as in the original);
// - defensive wars anywhere in the state, not only in Ballas and Vagos land;
// - the map colours every gang's territory, blended by density.
//
// The settings mirror ExGangWars.ini's:
// gtasamf/mod-data/exgangwars/settings.ini holds Gang1.CanFightWith ...
// Gang10.CanFightWith (1 or 0; no Gang2: the Families), written on the first
// start. Not ported: TurfColour (the map uses the game's own gang colours) and
// AttackBlip (the game's own blip): v1 of the host interface has neither.
//
// The mod's page in gtasamf's window lists the gangs it fights and how many
// zones each holds.
#include "gtasamf_rt.h"
#include <gtasamf/mod/gtasamf.h>

namespace {

constexpr int kGangs = 10;
const char *const kGangNames[kGangs] = {"Ballas",
                                        "Grove Street Families",
                                        "Los Santos Vagos",
                                        "San Fierro Rifa",
                                        "Da Nang Boys",
                                        "Mafia",
                                        "Mountain Cloud Triads",
                                        "Varrio Los Aztecas",
                                        "Gang 9",
                                        "Gang 10"};

int g_fightable[kGangs];
bool g_gangs = false;      // the build provides the gangs capability
gtasamf_handle g_page = 0; // 0: no page
float g_since_page = 0.0f;

int32_t setting_or_default(const char *name, int32_t def) {
  int32_t v = def;
  if (gtasamf_setting_get_i32(name, strlen(name), def, &v) != GTASAMF_OK)
    return def;
  // written back, so the player finds every setting in the file, as in
  // ExGangWars.ini
  gtasamf_setting_set_i32(name, strlen(name), v);
  return v;
}

void apply_policy() {
  for (int g = 0; g < kGangs; ++g) {
    if (g == GTASAMF_GANG_GROVE)
      continue; // never fightable: the core refuses it too
    const int32_t r = gtasamf_gangs_set_fightable(g, g_fightable[g]);
    if (r == GTASAMF_W_OVERRIDDEN)
      gtasamf_logf(GTASAMF_LOG_WARN,
                   "%s: another mod had set whether it can be fought",
                   kGangNames[g]);
    else if (r < 0)
      gtasamf_logf(GTASAMF_LOG_ERROR, "gangs_set_fightable(%d) failed: %d", g,
                   r);
  }
  if (gtasamf_gangs_set_defensive_wars_anywhere(1) == GTASAMF_W_OVERRIDDEN)
    gtasamf_logf(GTASAMF_LOG_WARN,
                 "another mod had set where defensive wars happen");
  if (gtasamf_gangs_set_zone_colour_mode(GTASAMF_ZONE_COLOUR_DENSITY_BLEND) ==
      GTASAMF_W_OVERRIDDEN)
    gtasamf_logf(GTASAMF_LOG_WARN,
                 "another mod had set how the map colours territories");
}

// The page: one line per gang, with its zones while a game runs.
char g_lines[kGangs + 3][160];
gtasamf_page_item g_items[kGangs + 3];

void set_line(int i, int32_t kind) {
  g_items[i].kind = kind;
  g_items[i].texture = 0;
  g_items[i].text =
      static_cast<int32_t>(reinterpret_cast<uintptr_t>(g_lines[i]));
  g_items[i].text_len = static_cast<int32_t>(strlen(g_lines[i]));
}

void update_page(bool in_game) {
  if (!g_page)
    return;
  int32_t held[kGangs] = {};
  int32_t zones = 0, contested = 0;
  if (in_game && gtasamf_zone_count(&zones) == GTASAMF_OK) {
    for (int32_t z = 0; z < zones; ++z) {
      gtasamf_zone_info info;
      if (gtasamf_zone_get(z, &info) != GTASAMF_OK || info.owner < 0 ||
          info.owner >= kGangs)
        continue;
      ++held[info.owner];
      ++contested;
    }
  }
  int n = 0;
  if (!g_gangs)
    snprintf(g_lines[n], sizeof g_lines[n],
             "This build doesn't let mods change gang wars: the game's rules "
             "apply.");
  else if (in_game)
    snprintf(g_lines[n], sizeof g_lines[n],
             "Your gang holds %d of the %d zones gangs hold.",
             static_cast<int>(held[GTASAMF_GANG_GROVE]),
             static_cast<int>(contested));
  else
    snprintf(g_lines[n], sizeof g_lines[n],
             "Start or load a game to see who holds what.");
  set_line(n++, GTASAMF_ITEM_TEXT);
  g_lines[n][0] = '\0';
  set_line(n++, GTASAMF_ITEM_SEPARATOR);
  for (int g = 0; g < kGangs; ++g) {
    const char *state = g == GTASAMF_GANG_GROVE ? "your gang"
                        : g_fightable[g]        ? "wars on"
                                                : "wars off";
    if (in_game)
      snprintf(g_lines[n], sizeof g_lines[n], "%s: %s, %d zones", kGangNames[g],
               state, static_cast<int>(held[g]));
    else
      snprintf(g_lines[n], sizeof g_lines[n], "%s: %s", kGangNames[g], state);
    set_line(n++, GTASAMF_ITEM_TEXT);
  }
  snprintf(g_lines[n], sizeof g_lines[n],
           "Settings: gtasamf/mod-data/exgangwars/settings.ini, "
           "GangN.CanFightWith = 1 or 0.");
  set_line(n++, GTASAMF_ITEM_TEXT);
  gtasamf_page_set_items(g_page, g_items, static_cast<uint32_t>(n));
}

} // namespace

extern "C" {

void gtasamf_on_loaded(int32_t) {
  for (int g = 0; g < kGangs; ++g) {
    char name[32];
    snprintf(name, sizeof name, "Gang%d.CanFightWith", g + 1);
    g_fightable[g] =
        g == GTASAMF_GANG_GROVE ? 0 : (setting_or_default(name, 1) != 0);
  }
  g_gangs = gtasamf_capability(GTASAMF_CAP_GANGS) != 0;
  if (g_gangs)
    apply_policy();
  else
    gtasamf_logf(
        GTASAMF_LOG_WARN,
        "the gangs capability isn't available on this build: nothing to do");
  static const char title[] = "Extended Gang Wars";
  if (gtasamf_page_create(title, sizeof title - 1, &g_page) != GTASAMF_OK)
    g_page = 0;
  update_page(false);
}

void gtasamf_on_game_start(int32_t) { update_page(true); }

void gtasamf_on_frame(float dt) {
  g_since_page += dt;
  if (g_since_page < 5.0f)
    return; // zones change slowly; 168 reads every 5 s
  g_since_page = 0.0f;
  update_page(true);
}

void gtasamf_on_game_end(void) { update_page(false); }

} // extern "C"
