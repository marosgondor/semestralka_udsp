/*
 * ch_bytes - serializacia cisel do sietoveho poradia bajtov
 *
 * Funkcie pracuju s hodnotou, nie s pamatovou reprezentaciou premennej,
 * takze davaju rovnaky vysledok na kazdej architekture.
 *
 * Vlastnictvo: volajuci zodpoveda za to, ze cielovy blok ma dost miesta.
 */
#ifndef CH_BYTES_H
#define CH_BYTES_H

#include <stdint.h>

/* Zapisu cislo do dst v poradi big-endian (2, 4 alebo 8 bajtov). */
void ch_put_u16(unsigned char *dst, uint16_t value);
void ch_put_u32(unsigned char *dst, uint32_t value);
void ch_put_u64(unsigned char *dst, uint64_t value);

/* Precitaju cislo zo src ulozene v poradi big-endian. */
uint16_t ch_get_u16(const unsigned char *src);
uint32_t ch_get_u32(const unsigned char *src);
uint64_t ch_get_u64(const unsigned char *src);

/*
 * Realne cislo sa prenasa ako jeho bitovy vzor. Prenos do celociselneho
 * typu sa robi funkciou memcpy a nie pretypovanim ukazovatela, lebo
 * citanie objektu cez ukazovatel na iny typ je nedefinovane spravanie.
 */
void   ch_put_f64(unsigned char *dst, double value);
double ch_get_f64(const unsigned char *src);

/*
 * Zistenie poradia bajtov architektury. Serializacia ho nepotrebuje,
 * lebo pracuje s hodnotou a nie s pamatovou reprezentaciou. Funkcie
 * su tu na porovnanie a na ladenie.
 */
int         ch_is_big_endian_ptr(void);    /* cez ukazovatel na znak */
int         ch_is_big_endian_union(void);  /* cez zjednotenie        */
const char *ch_endian_name(void);      /* "big-endian" alebo "little-endian" */

#endif /* CH_BYTES_H */