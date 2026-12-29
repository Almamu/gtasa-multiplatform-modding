-- 007 T025: reads one model ID; logs the Lua heap's growth from that read (the rest of the
-- 14,832 models must cost nothing).
function on_loaded(api_minor)
  collectgarbage("collect")
  local before = collectgarbage("count")
  local v = gtasamf.game.models.infernus
  collectgarbage("collect")
  local grew = math.floor((collectgarbage("count") - before) * 1024)
  gtasamf.log(gtasamf.LOG_INFO, ("GV value=%d grew_bytes=%d heap_bytes=%d"):format(v, grew,
    math.floor(collectgarbage("count") * 1024)))
end
