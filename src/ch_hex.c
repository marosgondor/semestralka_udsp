#include <assert.h>

#include "ch_hex.h"

#define CH_HEX_COLS 16

static char printable(unsigned char c)
{
    return (c >= 0x20 && c < 0x7F) ? (char)c : '.';
}

void ch_hexdump_to(FILE *out, const char *label, const void *data, size_t size)
{
    const unsigned char *p = (const unsigned char *)data;

    assert(out != NULL);

    if (label != NULL)
        fprintf(out, "%s (%zu B)\n", label, size);

    if (data == NULL || size == 0) {
        fprintf(out, "  <prazdny blok>\n");
        return;
    }

    for (size_t off = 0; off < size; off += CH_HEX_COLS) {
        fprintf(out, "  %08zX  ", off);

        for (size_t i = 0; i < CH_HEX_COLS; i++) {
            if (off + i < size)
                fprintf(out, "%02X ", p[off + i]);
            else
                fprintf(out, "   ");
            if (i == CH_HEX_COLS / 2 - 1)
                fputc(' ', out);
        }

        fprintf(out, " |");
        for (size_t i = 0; i < CH_HEX_COLS && off + i < size; i++)
            fputc(printable(p[off + i]), out);
        fprintf(out, "|\n");
    }
}

void ch_hexdump(const void *data, size_t size)
{
    ch_hexdump_to(stdout, NULL, data, size);
}
