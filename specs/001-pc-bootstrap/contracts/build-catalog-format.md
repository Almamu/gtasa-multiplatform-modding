# Contract: Build Catalog Data Format

**File**: `data/builds/pc.tsv` (one file per platform; only PC in this feature). It is turned into
a constant table at build time. The core reads no catalog file at runtime.

## Format

- UTF-8 TSV. The first line is a header. Lines starting with `#` are comments and are ignored.
- Columns, in order:

| Column | Rules |
|--------|-------|
| `sha256` | 64 lowercase hex characters; unique within the file |
| `platform` | `pc-win32-x86` |
| `name` | Human-readable build name, e.g. `PC 1.0 US (compact)` |
| `classification` | `supported` or `unsupported` |
| `source` | Where the hash comes from: `<project>@<revision>:<path>`, or `manual:<who/how>` |
| `notes` | Free text (may be empty) |

- The build fails (with a clear message) on: a malformed hash, a duplicate hash, an unknown
  classification or platform, or a wrong column count.
- Any hash not in the file classifies as **unknown**.

## Initial content

```tsv
sha256	platform	name	classification	source	notes
23343eaae1b8ec1091477333cd21c0f59ffcb25fc0e617403c89406379362419	pc-win32-x86	PC 1.0 US (compact)	supported	gtasa-pc-matching@bf1148f72304:config/gta_sa.sha256	byte-matched base of gtasa-pc-matching
```

Other executables, including gtasa-pc-matching's normal exe, are not listed yet and classify as
unknown. When a hash changes upstream, a **new row** is added with the new revision in `source`.
The old row stays unless it is deliberately retired.
