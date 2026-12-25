// 006 T052: Achievements, a port of elcascavel's Achievements.SA (MIT, see LICENSE) to gtasamf's
// host interface, in JavaScript.
//
// The Steam list, checked through the main script's globals, the stats, the player's money and
// wanted level, and the gang territories. An unlock shows a notification with its icon and is
// kept in the mod's saved data; the mod's page in gtasamf's window lists every achievement.
//
// Differences from the original:
// - Progress is the mod's saved data (gtasamf/mod-data/achievements/data.bin), one set for every
//   save, as Steam keeps them; the original kept a file next to each save.
// - The icons are gtasamf's own (assets/, drawn by tools/make_icons.c), one per category.
// - Not ported, because v1 of the host interface can't see what they need: "Smooth Moves" (the
//   dance script's locals), "With Extra Dip" and "What are the Odds" (the interior the player is
//   in), "Assassin" (the ped pool), "They Can't Stop All of Us" (a mission's locals) and
//   "Remastered" (the completion percentage). "I Ain't No Buster" asks for every ported one.
// - "Today Was a Good Day" counts 24 game hours (24 minutes of play) with no wanted level and no
//   kill; the original also watched the game's chaos level, which v1 doesn't give.
// - The RetroAchievements list isn't ported: most of its 301 conditions read mission scripts'
//   locals and memory v1 doesn't offer.
import * as g from "gtasamf";

// the game's stat ids (CStats: floats from 0, integers from 120)
const STAT = {
  PROPERTY_BUDGET: 15, FAT: 21, SEX_APPEAL: 25, MONEY_WON_GAMBLING: 37, BEST_TIME_BMX: 49,
  RESPECT_TOTAL: 64, PISTOL_SKILL: 69, M4_SKILL: 78, PEOPLE_KILLED_BY_PLAYER: 121,
  SPRAYINGS: 138, TIMES_DROWNED: 170, VEHICLES_EXPORTED: 213, HIGHEST_BASKETBALL_SCORE: 215,
  BEST_TIME_NRG: 222, GIRLFRIEND_DENISE: 252, GIRLFRIEND_MILLIE: 257,
};
// the main script's globals (ScriptSpace indices, as the original names them)
const GLOBAL = {
  FLAG_INTRO_MISSION_COUNTER: 448, FLAG_LA1FIN1_MISSION_COUNTER: 458, FLAG_SYND_MISSION_COUNTER: 545,
  FLAG_CASINO_MISSION_COUNTER: 597, FLAG_RIOT_MISSION_COUNTER: 629, F1_BRONZE_AWARD: 7417,
  FLAG_BIKESCHOOL_PASSED: 2201, BOAT_PASSED_ONCE: 1969, DONE_AMBULANCE_PROGRESS: 1487,
  DONE_COPCAR_PROGRESS: 1488, DONE_FIRETRUCK_PROGRESS: 1489, DONE_TAXIODD_PROGRESS: 1491,
  TORENO_DIRECTIONS: 7321, ROULETTE_ACTIVE: 3505, ROULETTE_RED: 8536, ROULETTE_BLACK: 8537,
  ROULETTE_STAKE: 8551, WOF_INITIAL_STAKE: 9438, WOF_REFUND: 9439, PROP_SAVE_HOUSE_BLIP_BASE: 1621,
};
const GANG_GROVE = 1;
const CLEAN_DAY_MS = 24 * 60 * 1000; // 24 game hours: a game minute is a second of play
const WATCH_EVERY = 1.0;              // seconds between the stateful checks
const CHECKS_PER_FRAME = 1;          // the others, round-robin (a round a second at 30 fps)
const TOAST_SECONDS = 8;
const ICONS = ["story", "body", "jobs", "money", "feat", "master", "locked"];

const value = (f, fallback) => { try { return f(); } catch (e) { return fallback; } };
// Plain calls, no closure and try for each (that allocated on every call): a check that fails
// (an error thrown) counts as not done, in grant's value(), and the watch step has its own try.
const glob = (i) => g.script_global_i32(i);
const stat = (id) => g.stat_get(id);
const flag = (i, at = 1) => glob(i) >= at;
const money = () => g.player_money();
const wanted = () => g.player_wanted_level();

// what the stateful checks remember between checks (reset each game)
let w = {};
function resetWatch() {
  w = { wanted: 0, sprays: -1, won: -1, kills: -1, cleanSince: -1, toreno: -1, roulette: null };
}

function ownsEveryTurf() {
  const n = value(() => g.zone_count(), 0);
  let held = 0;
  for (let i = 0; i < n; i++) {
    const z = value(() => g.zone_get(i), null);
    if (!z) return false;
    const total = z.densities.reduce((a, b) => a + b, 0);
    if (total === 0) continue;
    if (z.owner !== GANG_GROVE) return false;
    held++;
  }
  return held > 0;
}

function ownsEveryProperty() {
  for (let i = 3; i <= 31; i++) if (glob(GLOBAL.PROP_SAVE_HOUSE_BLIP_BASE + i) === 0) return false;
  return true;
}

const ACHIEVEMENTS = [
  { id: "ACH01", icon: "story", title: "Getting Started", desc: "Complete \"Big Smoke\".",
    check: () => flag(GLOBAL.FLAG_INTRO_MISSION_COUNTER) },
  { id: "ACH08", icon: "feat", title: "Pay 'n' Spray", desc: "Use a Pay 'n' Spray with a wanted level.",
    watch: true, check: (s) => s.spraysRose && w.wanted > 0 },
  { id: "ACH23", icon: "story", title: "All Dressed Up for San Fierro", desc: "Complete \"The Green Sabre\".",
    check: () => flag(GLOBAL.FLAG_LA1FIN1_MISSION_COUNTER, 2) },
  { id: "ACH07", icon: "money", title: "The American Dream", desc: "Purchase any house.",
    check: () => stat(STAT.PROPERTY_BUDGET) >= 1 },
  { id: "ACH13", icon: "jobs", title: "School's Out", desc: "Fully complete a vehicle school.",
    check: () => flag(GLOBAL.F1_BRONZE_AWARD) || flag(GLOBAL.FLAG_BIKESCHOOL_PASSED) || flag(GLOBAL.BOAT_PASSED_ONCE) },
  { id: "ACH22", icon: "story", title: "What happens in Las Venturas...", desc: "Complete \"Yay Ka-Boom-Boom\".",
    check: () => flag(GLOBAL.FLAG_SYND_MISSION_COUNTER, 10) },
  { id: "ACH29", icon: "feat", title: "Today Was a Good Day",
    desc: "Go 24 hours (in game) without being wanted or killing anyone.",
    watch: true, check: (s) => w.cleanSince >= 0 && s.now - w.cleanSince >= CLEAN_DAY_MS },
  { id: "ACH14", icon: "feat", title: "Horror of the Santa Maria", desc: "Drown.",
    check: () => stat(STAT.TIMES_DROWNED) >= 1 },
  { id: "ACH28", icon: "body", title: "Original Gangster", desc: "Reach maximum respect.",
    check: () => stat(STAT.RESPECT_TOTAL) >= 1000 },
  { id: "ACH11", icon: "story", title: "Liberty City State of Mind", desc: "Complete \"Saint Mark's Bistro\".",
    check: () => flag(GLOBAL.FLAG_CASINO_MISSION_COUNTER, 9) },
  { id: "ACH03", icon: "story", title: "The End of the Line", desc: "Complete \"End of the Line\".",
    check: () => flag(GLOBAL.FLAG_RIOT_MISSION_COUNTER, 5) },
  { id: "ACH18", icon: "jobs", title: "Saviour", desc: "Complete 12 levels of Paramedic.",
    check: () => flag(GLOBAL.DONE_AMBULANCE_PROGRESS) },
  { id: "ACH19", icon: "jobs", title: "Rescue a Kitten Too?", desc: "Complete 12 levels of Firefighter.",
    check: () => flag(GLOBAL.DONE_FIRETRUCK_PROGRESS) },
  { id: "ACH06", icon: "body", title: "I'll Have Two Number 9s", desc: "Reach maximum weight.",
    check: () => stat(STAT.FAT) >= 1000 },
  { id: "ACH30", icon: "feat", title: "Public Enemy No. 1", desc: "Reach 6 wanted stars.",
    check: () => wanted() >= 6 },
  { id: "ACH26", icon: "money", title: "Double or Nothin'",
    desc: "Put all your money or the maximum bet on red or black and win.",
    watch: true, check: (s) => s.wonRose && w.roulette !== null && w.roulette.valid },
  { id: "ACH12", icon: "body", title: "Swiss Army Strife", desc: "Max all weapon skills.",
    check: () => { for (let id = STAT.PISTOL_SKILL; id <= STAT.M4_SKILL; id++) if (stat(id) < 1000) return false; return true; } },
  { id: "ACH17", icon: "jobs", title: "What the City Needs", desc: "Complete 12 levels of Vigilante.",
    check: () => flag(GLOBAL.DONE_COPCAR_PROGRESS) },
  { id: "ACH09", icon: "jobs", title: "Bike or Biker", desc: "Complete the BMX or NRG challenge.",
    check: () => stat(STAT.BEST_TIME_BMX) >= 1 || stat(STAT.BEST_TIME_NRG) >= 1 },
  { id: "ACH20", icon: "jobs", title: "Yes I Speak English", desc: "Reach 50 fares in Taxi Mode.",
    check: () => flag(GLOBAL.DONE_TAXIODD_PROGRESS) },
  { id: "ACH10", icon: "feat", title: "Who Needs Directions?",
    desc: "Find Mike Toreno without any of the referenced locations during \"Mike Toreno\".",
    watch: true, check: (s) => s.torenoSkipped },
  { id: "ACH31", icon: "body", title: "Chick Magnet", desc: "Achieve maximum sex appeal.",
    check: () => stat(STAT.SEX_APPEAL) >= 1000 },
  { id: "ACH32", icon: "money", title: "Ain't Nothing But a G Thing",
    desc: "Own all gang warfare turfs, properties and have $1,000,000.",
    check: () => money() >= 1000000 && ownsEveryProperty() && ownsEveryTurf() },
  { id: "ACH21", icon: "money", title: "Lucky Spinner", desc: "Win at least $1,000 in a single spin of the Wheel of Fortune.",
    watch: true, check: (s) => s.wonBy >= 1000 && glob(GLOBAL.WOF_INITIAL_STAKE) > 0 && glob(GLOBAL.WOF_REFUND) === 0 },
  { id: "ACH04", icon: "body", title: "Hoopin' it Up", desc: "Score at least 30 points in the basketball mini-game.",
    check: () => stat(STAT.HIGHEST_BASKETBALL_SCORE) >= 30 },
  { id: "ACH05", icon: "money", title: "A Legitimate Business", desc: "Export all three car lists.",
    check: () => stat(STAT.VEHICLES_EXPORTED) >= 30 },
  { id: "ACH24", icon: "feat", title: "Not a Player", desc: "Go on at least one date with every potential girlfriend.",
    check: () => { for (let id = STAT.GIRLFRIEND_DENISE; id <= STAT.GIRLFRIEND_MILLIE; id++) if (stat(id) < 1) return false; return true; } },
  { id: "ACH35", icon: "master", title: "I Ain't No Buster", desc: "Unlock all achievements.",
    check: () => ACHIEVEMENTS.every((a) => a.id === "ACH35" || unlocked[a.id]) },
];

const STAKES = new Set([100, 1000, 10000, 100000, 1000000]);
let unlocked = {};     // id -> true
let textures = {};     // icon name -> texture handle
let page = 0;
let pending = [];      // unlocks waiting for room in the notification queue
let silent = true;     // the first check of a game grants what's already true, quietly
let since = 0;
let next = 0;           // the round-robin's next achievement
let roundStart = 0;     // where the current round began: a round ends back there
let dirty = false;

function load() {
  const text = value(() => (g.data_size() > 0 ? g.data_read() : ""), "");
  if (!text) return;
  try {
    const d = JSON.parse(text);
    if (d && d.list === "steam" && d.unlocked) for (const id of d.unlocked) unlocked[id] = true;
  } catch (e) {
    g.log(g.LOG_WARN, "the saved progress isn't readable: starting over");
  }
}

function save() {
  const ids = ACHIEVEMENTS.filter((a) => unlocked[a.id]).map((a) => a.id);
  value(() => g.data_write(JSON.stringify({ version: 1, list: "steam", unlocked: ids })), 0);
  dirty = false;
}

function updatePage() {
  if (!page) return;
  const count = ACHIEVEMENTS.filter((a) => unlocked[a.id]).length;
  const items = [
    { kind: g.ITEM_TEXT, text: `Unlocked: ${count} of ${ACHIEVEMENTS.length}` },
    { kind: g.ITEM_SEPARATOR, text: "" },
  ];
  for (const a of ACHIEVEMENTS) {
    const icon = textures[unlocked[a.id] ? a.icon : "locked"] || 0;
    items.push({ kind: icon ? g.ITEM_ICON_TEXT : g.ITEM_TEXT, texture: icon, text: `${a.title}: ${a.desc}` });
  }
  value(() => g.page_set_items(page, items), 0);
}

function flushToasts() {
  while (pending.length) {
    const a = pending[0];
    try {
      g.notify(`Achievement Unlocked: ${a.title}`, textures[a.icon] || 0, TOAST_SECONDS);
    } catch (e) {
      if (e.code === g.E_LIMIT) return; // the queue is full: next check
    }
    pending.shift();
  }
}

function grant(a) {
  unlocked[a.id] = true;
  dirty = true;
  if (!silent) pending.push(a);
  g.log(g.LOG_INFO, `unlocked ${a.id} ${a.title}${silent ? " (already done when the game started)" : ""}`);
}

// Once a second: what changed since the last time (resprays, winnings, kills, Toreno's counter),
// and the achievements that need it.
function watchStep(now) {
  const s = { now, spraysRose: false, wonRose: false, wonBy: 0, torenoSkipped: false };
  const sprays = stat(STAT.SPRAYINGS), won = stat(STAT.MONEY_WON_GAMBLING), kills = stat(STAT.PEOPLE_KILLED_BY_PLAYER);
  const wantedNow = wanted();
  if (w.sprays >= 0) s.spraysRose = sprays > w.sprays;
  if (w.won >= 0) { s.wonBy = won - w.won; s.wonRose = s.wonBy > 0; }
  // a clean day: restarted by a wanted level or a kill
  if (w.cleanSince < 0 || wantedNow > 0 || (w.kills >= 0 && kills > w.kills)) w.cleanSince = now;
  // Toreno: the directions counter going from before the first location (<8) straight to the end (>=24)
  const toreno = glob(GLOBAL.TORENO_DIRECTIONS);
  if (toreno === 0) w.toreno = 0;
  else if (w.toreno >= 0 && w.toreno < 8 && toreno >= 24) s.torenoSkipped = true;
  if (toreno !== 0) w.toreno = toreno;

  for (const a of ACHIEVEMENTS) if (a.watch && !unlocked[a.id] && value(() => a.check(s), false)) grant(a);

  // what the next step compares with (the roulette bet as it stood before a win)
  w.wanted = wantedNow;
  w.sprays = sprays;
  w.won = won;
  w.kills = kills;
  const red = glob(GLOBAL.ROULETTE_RED), black = glob(GLOBAL.ROULETTE_BLACK), stake = glob(GLOBAL.ROULETTE_STAKE);
  w.roulette = glob(GLOBAL.ROULETTE_ACTIVE) !== 0
    ? { valid: (red > 0) !== (black > 0) && (money() === 0 || STAKES.has(stake)) }
    : null;
}

// Each frame: the next few of the others. The first full round of a game is silent.
function roundRobin() {
  for (let n = 0; n < CHECKS_PER_FRAME; n++) {
    const a = ACHIEVEMENTS[next];
    if (!a.watch && !unlocked[a.id] && value(() => a.check(null), false)) grant(a);
    next = (next + 1) % ACHIEVEMENTS.length;
    if (next === roundStart) {
      silent = false;
      return;
    }
  }
}


export function on_loaded() {
  for (const name of ICONS) textures[name] = value(() => g.texture_load(`${name}.png`), 0);
  load();
  page = value(() => g.page_create("Achievements"), 0);
  updatePage();
}

export function on_game_start() {
  resetWatch();
  silent = true;
  since = WATCH_EVERY;
  roundStart = next;
}

export function on_frame(dt) {
  since += dt;
  if (since >= WATCH_EVERY) {
    since = 0;
    try { watchStep(g.game_time_ms()); } catch (e) { /* a value v1 can't give: next second */ }
  }
  roundRobin();
  if (dirty) {
    updatePage();
    save();
  }
  flushToasts();
}

export function on_game_end() {
  if (dirty) save();
  pending = [];
}

export function on_unloading() {
  if (dirty) save();
}
