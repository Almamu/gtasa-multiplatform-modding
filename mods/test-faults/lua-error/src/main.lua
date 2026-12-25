-- 006 T036: a Lua error in the third on_frame.
local frames = 0
function on_frame(dt)
  frames = frames + 1
  if frames == 3 then
    local t = nil
    return t.field
  end
end
