# stb_image, vendored

PNG decoding for mods' textures (spec 006, research R10).

- Upstream: <https://github.com/nothings/stb>, `stb_image.h` **v2.34**, commit
  `21866938dc8288aec83f31bb02e655a0d3847cd7`, sha256
  `dfc2aadda6295f67f677587773f25e5bf8c8ad427ed0db7c518525c91e72e020`
- Licence: public domain or MIT, at the user's choice (the end of the file)
- **Unmodified.** The core compiles it with `STBI_ONLY_PNG` and without stdio
  (`STBI_NO_STDIO`): images are decoded from memory.

# stb_vorbis, vendored

Ogg Vorbis decoding for resource packs' sounds and tracks (spec 008, research R11).

- Upstream: <https://github.com/nothings/stb>, `stb_vorbis.c` **v1.25**, the same commit as stb_image
  (`21866938dc8288aec83f31bb02e655a0d3847cd7`), sha256
  `97a8febc738e6a29fafc8d8bc557c7f17ad3db7ba6544485f59395cc6008b764`
- Licence: public domain or MIT, at the user's choice (the end of the file)
- **Unmodified.** The core compiles it once (`core/common/resources/audio_decode.cpp` includes it) and
  decodes from memory (`stb_vorbis_decode_memory`).
