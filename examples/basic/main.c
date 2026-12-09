#include <stdio.h>
#include <string.h>

#include "../../sm3.h"

static void print_digest(const char *label, const uint8_t digest[SM3_DIGEST_SIZE])
{
    char hex[SM3_DIGEST_SIZE * 2 + 1];
    sm3_hex(digest, hex);
    printf("%s: %s\n", label, hex);
}

int main(void)
{
    const char *msg = "abc";
    uint8_t digest[SM3_DIGEST_SIZE];
    sm3_ctx ctx;

    /* 一次性计算 */
    sm3(msg, strlen(msg), digest);
    print_digest("SM3(\"abc\")", digest);

    /* 流式计算，结果与一次性计算一致 */
    sm3_init(&ctx);
    sm3_update(&ctx, "a", 1);
    sm3_update(&ctx, "bc", 2);
    sm3_final(&ctx, digest);
    print_digest("SM3(stream)", digest);

    return 0;
}

