#ifndef CH_BUF_H
#define CH_BUF_H

#include <stddef.h>

#include "ch_err.h"

typedef struct ch_buf {
    unsigned char *data;
    size_t         size;
    size_t         capacity;
} ch_buf;

/* Alokuje prazdny zasobnik s danou kapacitou (0 = predvolena, 64 B). */
ch_err ch_buf_init(ch_buf *self, size_t capacity);

/* Uvolni pamat zasobnika a vynuluje ho. Znesie NULL. */
void ch_buf_cleanup(ch_buf *self);

/* Zabezpeci miesto na dalsich need bajtov; kapacitu podla potreby zdvojnasobuje. */
ch_err ch_buf_reserve(ch_buf *self, size_t need);

/* Prida size bajtov z data na koniec zasobnika. */
ch_err ch_buf_append(ch_buf *self, const void *restrict data, size_t size);


/* Prida retazec na koniec zasobnika, bez ukoncovacej nuly. */
ch_err ch_buf_append_str(ch_buf *self, const char *restrict text);


/* Odoberie n bajtov zo zaciatku zasobnika a zvysok posunie dopredu. */
void ch_buf_consume(ch_buf *self, size_t n);


/* Vyprazdni zasobnik; kapacita a pamat ostavaju. */
void ch_buf_clear(ch_buf *self);

/* Pocet ulozenych bajtov. */
size_t               ch_buf_size(const ch_buf *self);
/* Velkost alokovanej pamate v bajtoch. */
size_t               ch_buf_capacity(const ch_buf *self);
/* Zapozicany ukazovatel na data; po zmene zasobnika moze byt neplatny. */
const unsigned char *ch_buf_data(const ch_buf *self);

#endif /* CH_BUF_H */