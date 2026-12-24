-- The checks' bookkeeping (required by main.lua: exercises require inside the mod).
-- A pass is only counted (the log allows 100 lines a second); a failure is logged in full.
local M = { pass = 0, fail = 0, event_pass = 0 }

function M.check(ok, name, got)
  if ok then
    M.pass = M.pass + 1
    M.event_pass = M.event_pass + 1
  else
    M.fail = M.fail + 1
    gtasamf.log(gtasamf.LOG_ERROR, "FAIL " .. name .. " (got " .. tostring(got) .. ")")
  end
end

-- r, code = gtasamf.f(...): an expected error code, or success (want == OK)
function M.is(want, name, r, code)
  if want == gtasamf.OK then
    M.check(r ~= nil, name, code)
  else
    M.check(r == nil and code == want, name, code or r)
  end
end

function M.summary(event)
  gtasamf.log(gtasamf.LOG_INFO, ("PASS %s checks=%d"):format(event, M.event_pass))
  M.event_pass = 0
end

function M.near(a, b) return a ~= nil and math.abs(a - b) < 0.001 end

return M
