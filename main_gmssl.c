#include <stdio.h>
#include <string.h>

#include <gmssl/sm3.h>

static void print_digest(const char *label, const uint8_t dgst[SM3_DIGEST_SIZE])
{
    static const char hex_chars[] = "0123456789abcdef";
    char hex[SM3_DIGEST_SIZE * 2 + 1];
    int i;

    for (i = 0; i < SM3_DIGEST_SIZE; i++) {
        hex[i * 2]     = hex_chars[dgst[i] >> 4];
        hex[i * 2 + 1] = hex_chars[dgst[i] & 0x0F];
    }
    hex[SM3_DIGEST_SIZE * 2] = '\0';
    printf("%s: %s\n", label, hex);
}

int main(void)
{
    uint8_t dgst[SM3_DIGEST_SIZE];
    SM3_CTX ctx;

    /* 一次性计算：abc */
    sm3_init(&ctx);
    sm3_update(&ctx, (const uint8_t *)"abc", 3);
    sm3_finish(&ctx, dgst);
    print_digest("GmSSL SM3(\"abc\")", dgst);

    /* 流式计算，分段输入，结果应一致 */
    sm3_init(&ctx);
    sm3_update(&ctx, (const uint8_t *)"a", 1);
    sm3_update(&ctx, (const uint8_t *)"bc", 2);
    sm3_finish(&ctx, dgst);
    print_digest("GmSSL SM3(stream)", dgst);

    return 0;
}
