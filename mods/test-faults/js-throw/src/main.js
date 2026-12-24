// 006 T036: an uncaught exception in the third on_frame.
let frames = 0;
export function on_frame(dt) {
  if (++frames === 3) throw new Error("deliberate failure");
}
