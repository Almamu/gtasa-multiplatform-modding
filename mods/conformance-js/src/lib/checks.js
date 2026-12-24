// The checks' bookkeeping (imported by main.js: exercises import inside the mod).
// A pass is only counted (the log allows 100 lines a second); a failure is logged in full.
import * as g from "gtasamf";

export const state = { pass: 0, fail: 0, eventPass: 0 };

export function check(ok, name, got) {
  if (ok) {
    state.pass++;
    state.eventPass++;
  } else {
    state.fail++;
    console.error(`FAIL ${name} (got ${got})`);
  }
}

// An expected error code (thrown as GtasamfError), or success when want is OK.
export function is(want, name, fn) {
  try {
    const r = fn();
    check(want === g.OK, name, r);
    return r;
  } catch (e) {
    if (!(e instanceof g.GtasamfError)) throw e;
    check(e.code === want, name, e.code);
    return undefined;
  }
}

export function summary(event) {
  console.log(`PASS ${event} checks=${state.eventPass}`);
  state.eventPass = 0;
}

export const near = (a, b) => typeof a === "number" && Math.abs(a - b) < 0.001;
