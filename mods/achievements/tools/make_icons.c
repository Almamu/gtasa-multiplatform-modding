/* 006 T052: draws the Achievements mod's icons (64x64 RGBA PNGs) into the folder given: a star on a
 * rounded badge, one colour per category, and a grey locked one. gtasamf's own art; the original
 * mod's .txd icons aren't used. Standalone C99, no libraries (stored deflate blocks).
 *   cc -O2 -o make_icons make_icons.c -lm && ./make_icons ../assets */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 64
#define SS 4 /* supersampling per axis */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static uint32_t crc_table[256];
static void crc_init(void)
{
    for (uint32_t n = 0; n < 256; ++n) {
        uint32_t c = n;
        for (int k = 0; k < 8; ++k) c = c & 1 ? 0xedb88320u ^ (c >> 1) : c >> 1;
        crc_table[n] = c;
    }
}
static uint32_t crc(uint32_t c, const uint8_t* p, size_t n)
{
    c = ~c;
    while (n--) c = crc_table[(c ^ *p++) & 0xff] ^ (c >> 8);
    return ~c;
}
static void be32(FILE* f, uint32_t v)
{
    uint8_t b[4] = {v >> 24, v >> 16, v >> 8, v};
    fwrite(b, 1, 4, f);
}
static void chunk(FILE* f, const char* type, const uint8_t* data, uint32_t len)
{
    be32(f, len);
    uint8_t t[4];
    memcpy(t, type, 4);
    fwrite(t, 1, 4, f);
    if (len) fwrite(data, 1, len, f);
    uint32_t c = crc(0, t, 4);
    c = crc(c, data, len);
    be32(f, c);
}

static int write_png(const char* path, const uint8_t* rgba)
{
    const uint32_t row = N * 4 + 1, raw_len = row * N;
    uint8_t* raw = malloc(raw_len);
    for (int y = 0; y < N; ++y) {
        raw[y * row] = 0;
        memcpy(raw + y * row + 1, rgba + y * N * 4, N * 4);
    }
    /* zlib: header, stored blocks of up to 65535 bytes, adler32 */
    const uint32_t blocks = (raw_len + 65534) / 65535;
    uint32_t z_len = 2 + raw_len + blocks * 5 + 4;
    uint8_t* z = malloc(z_len);
    uint32_t o = 0, a = 1, b = 0;
    z[o++] = 0x78;
    z[o++] = 0x01;
    for (uint32_t i = 0; i < raw_len;) {
        uint32_t n = raw_len - i > 65535 ? 65535 : raw_len - i;
        z[o++] = i + n == raw_len;
        z[o++] = n & 0xff;
        z[o++] = n >> 8;
        z[o++] = ~n & 0xff;
        z[o++] = (~n >> 8) & 0xff;
        memcpy(z + o, raw + i, n);
        o += n;
        i += n;
    }
    for (uint32_t i = 0; i < raw_len; ++i) {
        a = (a + raw[i]) % 65521;
        b = (b + a) % 65521;
    }
    uint32_t ad = (b << 16) | a;
    z[o++] = ad >> 24;
    z[o++] = ad >> 16;
    z[o++] = ad >> 8;
    z[o++] = ad;
    FILE* f = fopen(path, "wb");
    if (!f) return 1;
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n'};
    fwrite(sig, 1, 8, f);
    uint8_t ihdr[13] = {0, 0, 0, N, 0, 0, 0, N, 8, 6, 0, 0, 0};
    chunk(f, "IHDR", ihdr, 13);
    chunk(f, "IDAT", z, o);
    chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(raw);
    free(z);
    return 0;
}

/* inside a rounded square of half-size h and corner radius r, centred at (c, c) */
static int in_badge(double x, double y, double c, double h, double r)
{
    double dx = fabs(x - c) - (h - r), dy = fabs(y - c) - (h - r);
    if (dx <= 0 || dy <= 0) return fabs(x - c) <= h && fabs(y - c) <= h;
    return dx * dx + dy * dy <= r * r;
}

/* inside a five-pointed star (outer radius ro, inner ri) centred at (cx, cy) */
static int in_star(double x, double y, double cx, double cy, double ro, double ri)
{
    double px[10], py[10];
    for (int i = 0; i < 10; ++i) {
        double ang = -M_PI / 2 + i * M_PI / 5, rad = i % 2 ? ri : ro;
        px[i] = cx + rad * cos(ang);
        py[i] = cy + rad * sin(ang);
    }
    int inside = 0;
    for (int i = 0, j = 9; i < 10; j = i++)
        if ((py[i] > y) != (py[j] > y) && x < (px[j] - px[i]) * (y - py[i]) / (py[j] - py[i]) + px[i])
            inside = !inside;
    return inside;
}

static void draw(uint8_t* out, uint32_t badge, uint32_t ring, uint32_t star)
{
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < N; ++x) {
            double acc[4] = {0, 0, 0, 0};
            for (int sy = 0; sy < SS; ++sy)
                for (int sx = 0; sx < SS; ++sx) {
                    double fx = x + (sx + 0.5) / SS, fy = y + (sy + 0.5) / SS;
                    uint32_t c = 0;
                    if (in_badge(fx, fy, 32, 30, 10)) c = ring;
                    if (in_badge(fx, fy, 32, 26, 7)) c = badge;
                    if (in_star(fx, fy, 32, 33.5, 21, 8.5)) c = star;
                    const double al = (c & 0xff) / 255.0;
                    acc[0] += ((c >> 24) & 0xff) * al;
                    acc[1] += ((c >> 16) & 0xff) * al;
                    acc[2] += ((c >> 8) & 0xff) * al;
                    acc[3] += al;
                }
            uint8_t* p = out + (y * N + x) * 4;
            for (int k = 0; k < 3; ++k) p[k] = acc[3] > 0 ? (uint8_t)(acc[k] / acc[3] + 0.5) : 0;
            p[3] = (uint8_t)(acc[3] / (SS * SS) * 255 + 0.5);
        }
}

int main(int argc, char** argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: make_icons <out dir>\n");
        return 2;
    }
    crc_init();
    static const struct {
        const char* name;
        uint32_t badge, ring, star;
    } icons[] = {
        {"story", 0xc8962aff, 0x5a3c0aff, 0xfff4c8ff},   /* the story: gold */
        {"body", 0x2f7fd0ff, 0x123a66ff, 0xe8f3ffff},    /* skills, stats: blue */
        {"jobs", 0x3c9a46ff, 0x174a1cff, 0xeaffe8ff},    /* side jobs, schools: green */
        {"money", 0x8a4fc0ff, 0x3e1d5eff, 0xf3e8ffff},   /* gambling, property: purple */
        {"feat", 0xc23b32ff, 0x5c1410ff, 0xffe9e6ff},    /* feats, the law: red */
        {"master", 0x202020ff, 0xc8962aff, 0xffd34dff},  /* all of them: black and gold */
        {"locked", 0x5a5a5aff, 0x2c2c2cff, 0x8c8c8cff},  /* not yet */
    };
    static uint8_t px[N * N * 4];
    char path[1024];
    for (size_t i = 0; i < sizeof icons / sizeof icons[0]; ++i) {
        draw(px, icons[i].badge, icons[i].ring, icons[i].star);
        snprintf(path, sizeof path, "%s/%s.png", argv[1], icons[i].name);
        if (write_png(path, px)) {
            fprintf(stderr, "make_icons: can't write %s\n", path);
            return 1;
        }
        printf("%s\n", path);
    }
    return 0;
}
