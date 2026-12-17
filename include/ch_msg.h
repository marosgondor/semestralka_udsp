/*
 * ch_msg - sprava protokolu
 *
 * Textove polia su dynamicky alokovane retazce. Sprava
 * sa tym stava objektom s konstruktorom a destruktorom, lebo uz
 * vlastni pamat, ktoru treba uvolnit.
 *
 * Protokol je riadkovy s volitelnym binarnym telom:
 *
 *      MSG #siete 27\r\n
 *      <27 bajtov tela>
 *
 * Binarna hlavicka pevnej velkosti (20 bajtov):
 *
 *      posun  velkost  pole
 *          0        2  magicke cislo 0x4348
 *          2        1  verzia protokolu
 *          3        1  druh spravy
 *          4        4  priznaky
 *          8        2  dlzka nazvu kanala
 *         10        2  dlzka nazvu suboru
 *         12        8  dlzka tela
 *
 * VLASTNICTVO PAMATE
 *   Sprava vlastni retazce room, text a name. Funkcie ch_msg_set_*
 *   si retazec skopiruju, volajuci si svoj originál ponecháva.
 *
 * PREDPOKLADY
 *   Kazda funkcia okrem ch_msg_cleanup vyzaduje platnu inicializovanu
 *   spravu.
 */
#ifndef CH_MSG_H
#define CH_MSG_H

#include <stddef.h>
#include <stdint.h>

#include "ch_err.h"

#define CH_MSG_MAGIC     0x4348u   /* "CH" */
#define CH_MSG_VERSION   1u
#define CH_MSG_HDR_SIZE  20u
#define CH_MSG_ROOM_MAX  32
#define CH_MSG_NAME_MAX  255
#define CH_MSG_TEXT_MAX  1024

typedef enum ch_msg_kind {
    CH_MSG_JOIN = 0,
    CH_MSG_LEAVE,
    CH_MSG_TEXT,
    CH_MSG_FILE
} ch_msg_kind;

typedef struct ch_msg {
    /* sukromne zlozky, mimo modulu sa nepouzivaju */
    uint64_t    body_size;
    uint32_t    flags;
    ch_msg_kind kind;
    char       *room;
    char       *text;
    char       *name;
} ch_msg;

/* Vynuluje spravu a nastavi jej druh. */
ch_err ch_msg_init(ch_msg *self, ch_msg_kind kind);

/* Uvolni retazce spravy, nie samotnu rukovat. Znesie NULL. */
void ch_msg_cleanup(ch_msg *self);

/* Hlboka kopia spravy do uz inicializovaneho ciela. */
ch_err ch_msg_copy(ch_msg *restrict dst, const ch_msg *restrict src);

/* Nastavi nazov kanala (najviac CH_MSG_ROOM_MAX znakov); NULL ho zmaze. */
ch_err ch_msg_set_room(ch_msg *self, const char *room);
/* Nastavi text (platne UTF-8, najviac CH_MSG_TEXT_MAX); NULL ho zmaze. */
ch_err ch_msg_set_text(ch_msg *self, const char *text);
/* Nastavi nazov suboru (najviac CH_MSG_NAME_MAX) a dlzku tela. */
ch_err ch_msg_set_file(ch_msg *self, const char *name, uint64_t size);
/* Nastavi priznaky spravy (pozri ch_flags.h). */
void   ch_msg_set_flags(ch_msg *self, uint32_t flags);

/* Zapozicane ukazovatele; NEUVOLNUJTE ich a neuchovavajte po destroy. */
ch_msg_kind ch_msg_kind_of(const ch_msg *self);
const char *ch_msg_room(const ch_msg *self);
const char *ch_msg_text(const ch_msg *self);
const char *ch_msg_name(const ch_msg *self);
uint32_t    ch_msg_flags(const ch_msg *self);
uint64_t    ch_msg_body_size(const ch_msg *self);

/* Textovy nazov druhu spravy ("JOIN", "MSG", ...); pri neznamom "?". */
const char *ch_msg_kind_name(ch_msg_kind kind);

/* Zapise 20-bajtovu binarnu hlavicku spravy do dst. */
ch_err ch_msg_header_put(const ch_msg *self, unsigned char *dst, size_t size);
/* Precita a overi binarnu hlavicku zo src; nastavi druh, priznaky a dlzku tela. */
ch_err ch_msg_header_get(ch_msg *self, const unsigned char *src, size_t size);

#endif /* CH_MSG_H */