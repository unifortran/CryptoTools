#include "sm3.h"

#include <string.h>

static const uint32_t SM3_IV[8] = {
    0x7380166FUL, 0x4914B2B9UL, 0x172442D7UL, 0xDA8A0600UL,
    0xA96F30BCUL, 0x163138AAUL, 0xE38DEE4DUL, 0xB0FB0E4EUL
};

static uint32_t rotl(uint32_t x, int n)
{
    n &= 31;
    return n == 0 ? x : ((x << n) | (x >> (32 - n)));
}

#define P0(x) ((x) ^ rotl((x), 9) ^ rotl((x), 17))
#define P1(x) ((x) ^ rotl((x), 15) ^ rotl((x), 23))

#define FF0(x, y, z) ((x) ^ (y) ^ (z))
#define FF1(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define GG0(x, y, z) ((x) ^ (y) ^ (z))
#define GG1(x, y, z) (((x) & (y)) | ((~(x)) & (z)))

static uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | ((uint32_t)p[3]);
}

static void store_be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void sm3_compress(sm3_ctx *ctx, const uint8_t block[SM3_BLOCK_SIZE])
{
    uint32_t W[68], W1[64];
    uint32_t A, B, C, D, E, F, G, H;
    uint32_t SS1, SS2, TT1, TT2;
    uint32_t Tj;
    int j;

    for (j = 0; j < 16; j++) {
        W[j] = load_be32(block + j * 4);
    }
    for (; j < 68; j++) {
        W[j] = P1(W[j - 16] ^ W[j - 9] ^ rotl(W[j - 3], 15)) ^
               rotl(W[j - 13], 7) ^ W[j - 6];
    }
    for (j = 0; j < 64; j++) {
        W1[j] = W[j] ^ W[j + 4];
    }

    A = ctx->state[0]; B = ctx->state[1];
    C = ctx->state[2]; D = ctx->state[3];
    E = ctx->state[4]; F = ctx->state[5];
    G = ctx->state[6]; H = ctx->state[7];

    for (j = 0; j < 64; j++) {
        Tj = (j < 16) ? 0x79CC4519UL : 0x7A879D8AUL;
        SS1 = rotl(rotl(A, 12) + E + rotl(Tj, j), 7);
        SS2 = SS1 ^ rotl(A, 12);
        if (j < 16) {
            TT1 = FF0(A, B, C) + D + SS2 + W1[j];
            TT2 = GG0(E, F, G) + H + SS1 + W[j];
        } else {
            TT1 = FF1(A, B, C) + D + SS2 + W1[j];
            TT2 = GG1(E, F, G) + H + SS1 + W[j];
        }
        D = C;
        C = rotl(B, 9);
        B = A;
        A = TT1;
        H = G;
        G = rotl(F, 19);
        F = E;
        E = P0(TT2);
    }

    ctx->state[0] ^= A; ctx->state[1] ^= B;
    ctx->state[2] ^= C; ctx->state[3] ^= D;
    ctx->state[4] ^= E; ctx->state[5] ^= F;
    ctx->state[6] ^= G; ctx->state[7] ^= H;
}

void sm3_init(sm3_ctx *ctx)
{
    if (ctx == NULL) {
        return;
    }
    memcpy(ctx->state, SM3_IV, sizeof(SM3_IV));
    ctx->bitlen = 0;
    ctx->buflen = 0;
}

void sm3_update(sm3_ctx *ctx, const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;

    if (ctx == NULL || (data == NULL && len > 0)) {
        return;
    }
    ctx->bitlen += (uint64_t)len * 8;
    while (len > 0) {
        size_t n = SM3_BLOCK_SIZE - ctx->buflen;
        if (n > len) {
            n = len;
        }
        memcpy(ctx->buffer + ctx->buflen, p, n);
        ctx->buflen += n;
        p += n;
        len -= n;
        if (ctx->buflen == SM3_BLOCK_SIZE) {
            sm3_compress(ctx, ctx->buffer);
            ctx->buflen = 0;
        }
    }
}

void sm3_final(sm3_ctx *ctx, uint8_t digest[SM3_DIGEST_SIZE])
{
    uint64_t bitlen;
    size_t i;
    int k;

    if (ctx == NULL || digest == NULL) {
        return;
    }
    bitlen = ctx->bitlen;
    i = ctx->buflen;

    ctx->buffer[i++] = 0x80;
    if (i > 56) {
        while (i < SM3_BLOCK_SIZE) {
            ctx->buffer[i++] = 0;
        }
        sm3_compress(ctx, ctx->buffer);
        i = 0;
    }
    while (i < 56) {
        ctx->buffer[i++] = 0;
    }
    for (k = 7; k >= 0; k--) {
        ctx->buffer[i++] = (uint8_t)(bitlen >> (k * 8));
    }
    sm3_compress(ctx, ctx->buffer);

    for (k = 0; k < 8; k++) {
        store_be32(digest + k * 4, ctx->state[k]);
    }
    memset(ctx, 0, sizeof(*ctx));
}

void sm3(const void *data, size_t len, uint8_t digest[SM3_DIGEST_SIZE])
{
    sm3_ctx ctx;
    sm3_init(&ctx);
    sm3_update(&ctx, data, len);
    sm3_final(&ctx, digest);
}

void sm3_hex(const uint8_t digest[SM3_DIGEST_SIZE], char hex[SM3_DIGEST_SIZE * 2 + 1])
{
    static const char chars[] = "0123456789abcdef";
    int i;

    if (digest == NULL || hex == NULL) {
        return;
    }
    for (i = 0; i < SM3_DIGEST_SIZE; i++) {
        hex[i * 2]     = chars[digest[i] >> 4];
        hex[i * 2 + 1] = chars[digest[i] & 0x0F];
    }
    hex[SM3_DIGEST_SIZE * 2] = '\0';
}
