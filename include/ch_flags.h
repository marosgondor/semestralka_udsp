/*
 * ch_flags - bitove priznaky spravy
 *
 * Priznaky su ulozene v jedinom 32-bitovom poli. Kazdy priznak je
 * mocninou dvojky, takze ich lubovolna kombinacia sa zmesti do
 * jednej hodnoty.
 */
#ifndef CH_FLAGS_H
#define CH_FLAGS_H

#include <stddef.h>
#include <stdint.h>

enum {
    CH_FLAG_NONE       = 0u,
    CH_FLAG_URGENT     = 1u << 0,  /* sprava ma prednost             */
    CH_FLAG_SYSTEM     = 1u << 1,  /* spravu poslal server           */
    CH_FLAG_ENCRYPTED  = 1u << 2,  /* telo je sifrovane              */
    CH_FLAG_COMPRESSED = 1u << 3,  /* telo je komprimovane           */
    CH_FLAG_HAS_BODY   = 1u << 4,  /* za riadkom nasleduje telo      */

    /* maska vsetkych definovanych priznakov */
    CH_FLAG_ALL = CH_FLAG_URGENT | CH_FLAG_SYSTEM | CH_FLAG_ENCRYPTED |
                  CH_FLAG_COMPRESSED | CH_FLAG_HAS_BODY
};

uint32_t ch_flags_set(uint32_t flags, uint32_t which);     /* zapne bity which    */
uint32_t ch_flags_clear(uint32_t flags, uint32_t which);   /* vypne bity which    */
uint32_t ch_flags_toggle(uint32_t flags, uint32_t which);  /* prepne bity which   */
int      ch_flags_test(uint32_t flags, uint32_t which);    /* 1, ak su VSETKY bity which zapnute */
int      ch_flags_count(uint32_t flags);                   /* pocet zapnutych bitov */

/*
 * Zapise do buf textovy zoznam nastavenych priznakov.
 * Vlastnictvo: buf vlastni volajuci.
 */
void ch_flags_describe(uint32_t flags, char *restrict buf, size_t size);

#endif /* CH_FLAGS_H */