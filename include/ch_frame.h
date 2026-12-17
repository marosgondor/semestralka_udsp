/*
 * ch_frame - ramcovanie protokolu
 *
 * Prud TCP nema hranice sprav. Jedno citanie moze priniest polovicu
 * spravy, tri spravy naraz alebo ukoncenie riadka rozdelene na dve
 * casti. Modul preto z prijimacieho zasobnika vybera kompletne riadky
 * a zvysok necha na dalsie kolo.
 *
 * Modul nepozna schranky, pracuje len nad ch_buf, takze sa da testovat
 * bez siete.
 */
#ifndef CH_FRAME_H
#define CH_FRAME_H

#include <stddef.h>

#include "ch_buf.h"
#include "ch_err.h"

#define CH_LINE_MAX 2048          /* horna hranica dlzky riadka       */
#define CH_BODY_MAX (16u << 20)   /* horna hranica dlzky tela: 16 MiB */

/*
 * Ak je v zasobniku kompletny riadok ukonceny CR LF, skopiruje ho bez
 * ukoncenia do out, odoberie zo zasobnika a nastavi *found na 1.
 * Ak riadok este nie je cely, vrati CH_OK a *found = 0.
 * Ak riadok prekrocil CH_LINE_MAX, vrati CH_ERR_RANGE.
 */
ch_err ch_frame_line(ch_buf *restrict in, char *restrict out,
                     size_t size, int *restrict found);

#endif /* CH_FRAME_H */
