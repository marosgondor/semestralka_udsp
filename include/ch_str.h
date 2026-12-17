#ifndef CH_STR_H
#define CH_STR_H

#include <stddef.h>

#include "ch_err.h"

/* Dlzka retazca v bajtoch; pre NULL vrati 0. */
size_t ch_str_len(const char *s);

/*
 * Skopiruje src do dst velkosti size a vzdy ho ukonci nulou.
 * Ak sa nezmesti, skrati ho a vrati CH_ERR_RANGE.
 */
ch_err ch_str_copy(char *restrict dst, size_t size,
                   const char *restrict src);

/* Kopia retazca na halde; volajuci ju uvolni cez free. Pri chybe NULL. */
char *ch_str_dup(const char *src);

/* Odstrani biele znaky zo zaciatku a konca retazca (na mieste). */
void ch_str_trim(char *s);

/*
 * Rozdeli retazec na slova podla bielych znakov (na mieste, prepise ich
 * nulami). Ukazovatele na slova ulozi do out, najviac max; vrati ich pocet.
 */
size_t ch_str_split(char *s, char **out, size_t max);

/* Pocet bajtov sekvencie UTF-8 podla prveho bajtu; 0 znamena chybu. */
size_t ch_utf8_seq_len(unsigned char first);

/* Overi, ci je cely retazec platnym UTF-8. */
int ch_utf8_valid(const char *s);

/* Pocet znakov retazca v kodovani UTF-8; pri neplatnom vstupe (size_t)-1. */
size_t ch_utf8_count(const char *s);

/*
 * Kodovanie Base64. Nie je to kryptografia, ale kodovanie: prevadza
 * trojicu bajtov na stvoricu znakov, takze binarne hodnoty prejdu
 * riadkovou castou protokolu.
 *
 * Potrebna velkost ciela pri kodovani: 4 * ((size + 2) / 3) + 1.
 * Zdroj a ciel sa nesmu prekryvat.
 */
/* Dlzka zakodovaneho textu pre size bajtov, bez ukoncovacej nuly. */
size_t ch_b64_encoded_len(size_t size);
/* Zakoduje size bajtov z data do out ako retazec Base64 ukonceny nulou. */
ch_err ch_b64_encode(const void *restrict data, size_t size,
                     char *restrict out, size_t out_size);
/* Dekoduje text Base64 do out; pocet zapisanych bajtov ulozi do *out_len. */
ch_err ch_b64_decode(const char *restrict text,
                     unsigned char *restrict out, size_t out_size,
                     size_t *restrict out_len);

#endif /* CH_STR_H */