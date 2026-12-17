#include <assert.h>
#include <string.h>

#include "ch_frame.h"

ch_err ch_frame_line(ch_buf *restrict in, char *restrict out,
                     size_t size, int *restrict found)
{
    assert(in != NULL);
    assert(out != NULL);
    assert(found != NULL);
    assert(size > 0);

    *found = 0;

    const unsigned char *data = ch_buf_data(in);
    size_t               len  = ch_buf_size(in);

    for (size_t i = 0; i + 1 < len; i++) {
        if (data[i] != '\r' || data[i + 1] != '\n')
            continue;

        if (i >= size)
            return CH_ERR_RANGE;        /* riadok sa nezmesti do ciela */

        memcpy(out, data, i);
        out[i] = '\0';
        ch_buf_consume(in, i + 2);
        *found = 1;
        return CH_OK;
    }

    /*
     * Bez tejto kontroly staci posielat bajty bez ukoncenia riadka
     * a zasobnik narastie az do vycerpania pamate.
     */
    if (len > CH_LINE_MAX)
        return CH_ERR_RANGE;

    return CH_OK;
}
