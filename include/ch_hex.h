/*
 * ch_hex - vypis pamatovej reprezentacie
 *
 * Nastroj pouzivany na ladenie sprav v projekte
 */
#ifndef CH_HEX_H
#define CH_HEX_H

#include <stddef.h>
#include <stdio.h>

/*
 * Vypise blok pamate v sestnastkovej sustave, 16 bajtov na riadok.
 * Na zaciatku riadka je posun od zaciatku bloku, na konci vytlacitelne
 * znaky, pricom nevytlacitelne su nahradene bodkou.
 *
 * Vlastnictvo: modul si na data neuplatnuje ziadny narok.
 */
void ch_hexdump(const void *data, size_t size);

/*
 * Vypise blok pamate v sestnastkovej sustave, 16 bajtov na riadok.
 * Na zaciatku riadka je posun od zaciatku bloku, na konci vytlacitelne
 * znaky, pricom nevytlacitelne su nahradene bodkou. 
 * Vypise to ale do zvoleneho prudu a s volitelnym nazvom bloku. 
 */
void ch_hexdump_to(FILE *out, const char *label, const void *data, size_t size);

#endif /* CH_HEX_H */
