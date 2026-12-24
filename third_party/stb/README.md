# stb_image, vendored

PNG decoding for mods' textures (spec 006, research R10).

- Upstream: <https://github.com/nothings/stb>, `stb_image.h` **v2.34**, commit
  `21866938dc8288aec83f31bb02e655a0d3847cd7`, sha256
  `dfc2aadda6295f67f677587773f25e5bf8c8ad427ed0db7c518525c91e72e020`
- Licence: public domain or MIT, at the user's choice (the end of the file)
- **Unmodified.** The core compiles it with `STBI_ONLY_PNG` and without stdio
  (`STBI_NO_STDIO`): images are decoded from memory.
