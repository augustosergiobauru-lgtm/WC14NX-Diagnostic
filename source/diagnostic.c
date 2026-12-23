#include "diagnostic.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static void check(diag_result *r, diag_report report, const char *name, int ok) {
    if (ok) ++r->passed; else ++r->failed;
    if (report) report(name, ok);
}
static uint32_t swap32(uint32_t n) {
    return ((n & UINT32_C(0xff)) << 24) |
           ((n & UINT32_C(0xff00)) << 8) |
           ((n >> 8) & UINT32_C(0xff00)) | (n >> 24);
}
diag_result diag_run(diag_report report) {
    diag_result r = {0, 0};
    volatile uint32_t value = UINT32_C(0x12345678);
    uint32_t v = value;
    unsigned char bytes[4];
    memcpy(bytes, &v, sizeof bytes);
    check(&r, report, "Ponteiros de 64 bits", sizeof(void *) == 8);
    check(&r, report, "Ordem little-endian", bytes[0] == 0x78 && bytes[3] == 0x12);
    check(&r, report, "Conversao PPC de 32 bits", swap32(v) == UINT32_C(0x78563412));
    check(&r, report, "Conversao reversivel", swap32(swap32(v)) == v);
    check(&r, report, "Aritmetica de 64 bits", (uint64_t)v * 2 == UINT64_C(0x2468acf0));
    volatile float x = 1.5f, y = 4.0f;
    check(&r, report, "Ponto flutuante", x * y + 1.0f == 7.0f);

    const size_t capacity = 1024u * 1024u;
    unsigned char *memory = malloc(capacity);
    check(&r, report, "Alocacao 1 MiB", memory != NULL);
    int ok = memory != NULL;
    if (memory) {
        for (size_t i = 0; i < capacity; ++i) memory[i] = (unsigned char)(i ^ (i >> 8));
        for (size_t i = 0; i < capacity; ++i) {
            if (memory[i] != (unsigned char)(i ^ (i >> 8))) { ok = 0; break; }
        }
        free(memory);
    }
    check(&r, report, "Leitura/escrita da memoria", ok);
    return r;
}
