-- 007 T025: reads no game value (the baseline for test-gv-lua-one).
function on_loaded(api_minor)
  collectgarbage("collect")
  gtasamf.log(gtasamf.LOG_INFO, ("GV heap_bytes=%d"):format(math.floor(collectgarbage("count") * 1024)))
end
