#include <stdio.h>
#include <string.h>

#include "ch_flags.h"

uint32_t ch_flags_set(uint32_t flags, uint32_t which)
{
    return flags | which;
}

uint32_t ch_flags_clear(uint32_t flags, uint32_t which)
{
    return flags & ~which;
}

uint32_t ch_flags_toggle(uint32_t flags, uint32_t which)
{
    return flags ^ which;
}

int ch_flags_test(uint32_t flags, uint32_t which)
{
    return (flags & which) == which;
}

int ch_flags_count(uint32_t flags)
{
    int n = 0;
    while (flags != 0u) {
        flags &= flags - 1u;   /* zrusi najnizsi nastaveny bit */
        n++;
    }

    return n;
}

void ch_flags_describe(uint32_t flags, char *restrict buf, size_t size)
{
    static const struct {
        uint32_t    bit;
        const char *name;
    } table[] = {
        { CH_FLAG_URGENT,     "URGENT"     },
        { CH_FLAG_SYSTEM,     "SYSTEM"     },
        { CH_FLAG_ENCRYPTED,  "ENCRYPTED"  },
        { CH_FLAG_COMPRESSED, "COMPRESSED" },
        { CH_FLAG_HAS_BODY,   "HAS_BODY"   }
    };

    if (buf == NULL || size == 0)
        return;

    buf[0] = '\0';
    size_t used = 0;

    for (size_t i = 0; i < sizeof table / sizeof table[0]; i++) {
        if (!ch_flags_test(flags, table[i].bit))
            continue;
        const char *sep = (used > 0) ? "|" : "";
        int n = snprintf(buf + used, size - used, "%s%s", sep, table[i].name);
        if (n < 0 || (size_t)n >= size - used)
            return;
        used += (size_t)n;
    }

    if (used == 0)
        snprintf(buf, size, "NONE");
}
