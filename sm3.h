#ifndef SM3_H
#define SM3_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SM3_DIGEST_SIZE 32
#define SM3_BLOCK_SIZE  64

typedef struct {
    uint32_t state[8];                  /* 8 个 32 位字中间状态 */
    uint64_t bitlen;                    /* 已输入消息的总位数 */
    uint8_t  buffer[SM3_BLOCK_SIZE];    /* 未处理完的分组缓存 */
    size_t   buflen;                    /* buffer 中已有字节数 */
} sm3_ctx;

/* 流式计算接口 */
void sm3_init(sm3_ctx *ctx);
void sm3_update(sm3_ctx *ctx, const void *data, size_t len);
void sm3_final(sm3_ctx *ctx, uint8_t digest[SM3_DIGEST_SIZE]);

/* 一次性计算：data 为输入，digest 输出 32 字节摘要 */
void sm3(const void *data, size_t len, uint8_t digest[SM3_DIGEST_SIZE]);

/* 将 32 字节摘要转为 64 字符小写十六进制字符串（末尾补 '\0'） */
void sm3_hex(const uint8_t digest[SM3_DIGEST_SIZE], char hex[SM3_DIGEST_SIZE * 2 + 1]);

#ifdef __cplusplus
}
#endif

#endif /* SM3_H */
