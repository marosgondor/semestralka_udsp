/*
 * ch_conn - spojenie a jeho zasobniky
 *
 * Obalka nad popisovacom schranky, ktora k nemu pridava prijimaci
 * zasobnik a zamok na zapis. Zamok je potrebny preto, lebo do spojenia
 * klienta zapisuje aj vlakno ineho klienta pri rozposielani spravy.
 *
 * VLASTNICTVO: ch_conn_create preberá vlastnictvo popisovaca a zatvori
 * ho v ch_conn_destroy.
 */
#ifndef CH_CONN_H
#define CH_CONN_H

#include <stdarg.h>
#include <stddef.h>

#include "ch_err.h"

typedef struct ch_conn ch_conn;

/* Vytvori spojenie nad popisovacom fd; pri chybe vrati NULL. */
ch_conn *ch_conn_create(int fd);
/* Zatvori popisovac a uvolni spojenie. Znesie NULL. */
void     ch_conn_destroy(ch_conn *self);

/* Popisovac schranky spojenia. */
int ch_conn_fd(const ch_conn *self);

/* Jedno citanie zo schranky do prijimacieho zasobnika. */
ch_err ch_conn_pump(ch_conn *self);

/* Vyberie kompletny riadok zo zasobnika bez citania zo schranky. */
ch_err ch_conn_next_line(ch_conn *self, char *out, size_t size, int *found);

/* Cita, kym nie je k dispozicii cely riadok. */
ch_err ch_conn_read_line(ch_conn *self, char *out, size_t size);

/* Cita presne size bajtov tela. */
ch_err ch_conn_read_exact(ch_conn *self, void *restrict dst, size_t size);

/* Zapise cely blok; opakuje zapis, kym nie je odoslane vsetko. */
ch_err ch_conn_write(ch_conn *self, const void *data, size_t size);

/* Zapise riadok ukonceny CR LF. */
ch_err ch_conn_writef(ch_conn *self, const char *fmt, ...);

/* Zapise riadok a hned za nim telo, atomicky voci ostatnym vlaknam. */
ch_err ch_conn_write_body(ch_conn *self, const char *restrict line,
                          const void *restrict body, size_t size);

#endif /* CH_CONN_H */