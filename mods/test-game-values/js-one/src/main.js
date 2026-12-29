// 007 T025: reads one model ID (the rest of the 14,832 models must cost nothing).
import { game } from "gtasamf";
export function on_loaded(apiMinor) { console.log(`GV value=${game.models.infernus}`); }
