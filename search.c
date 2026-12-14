#include "search.h"

#include <stdint.h>
#include <string.h>

/* TODO 1: Polynomial hash */
uint64_t rk_hash(const unsigned char *data, size_t length)
{
    uint64_t hash = 0;

    for (size_t i = 0; i < length; i++) {
        hash = (hash * RK_BASE + data[i]) % RK_MOD;
    }

    return hash;
}

/* TODO 2: Rolling hash */
uint64_t rk_roll(uint64_t current, unsigned char outgoing,
                 unsigned char incoming, uint64_t high_power)
{
    uint64_t removed =
        ((uint64_t)outgoing * high_power) % RK_MOD;

    /* Модультай хасалтыг сөрөг болгохгүй */
    uint64_t hash = (current + RK_MOD - removed) % RK_MOD;

    hash = (hash * RK_BASE + incoming) % RK_MOD;

    return hash;
}

/* TODO 3: Rabin-Karp search */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    /* Оролтын шалгалт */
    if (pattern == NULL || m == 0 || emit == NULL) {
        return SEARCH_BAD_ARGUMENT;
    }

    if (n > 0 && text == NULL) {
        return SEARCH_BAD_ARGUMENT;
    }

    /* Хэв текстээс урт бол */
    if (n < m) {
        return SEARCH_OK;
    }

    /* BASE^(m-1) mod MOD */
    uint64_t high_power = 1;

    for (size_t i = 1; i < m; i++) {
        high_power = (high_power * RK_BASE) % RK_MOD;
    }

    /* Pattern болон эхний цонхны hash */
    uint64_t pattern_hash = rk_hash(pattern, m);
    uint64_t text_hash = rk_hash(text, m);

    /* Бүх цонхоор гулсуулна */
    for (size_t i = 0; i <= n - m; i++) {

        if (text_hash == pattern_hash) {

            /* Hash collision-оос хамгаална */
            if (memcmp(text + i, pattern, m) == 0) {

                if (emit(i, context) != 0) {
                    return SEARCH_OUTPUT_ERROR;
                }
            }
        }

        /* Дараагийн цонхны hash */
        if (i < n - m) {
            text_hash = rk_roll(
                text_hash,
                text[i],
                text[i + m],
                high_power
            );
        }
    }

    return SEARCH_OK;
}