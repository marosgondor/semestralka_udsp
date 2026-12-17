#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "ch_bytes.h"
#include "ch_msg.h"
#include "ch_str.h"

ch_err ch_msg_init(ch_msg *self, ch_msg_kind kind)
{
    assert(self != NULL);

    memset(self, 0, sizeof *self);
    self->kind = kind;
    return CH_OK;
}

void ch_msg_cleanup(ch_msg *self)
{
    if (self == NULL)
        return;

    free(self->room);
    free(self->text);
    free(self->name);
    self->room = NULL;
    self->text = NULL;
    self->name = NULL;
}

/*
 * Nahradi vlastneny retazec kopiou noveho. Stary sa uvolni az po
 * uspesnej alokacii noveho, aby sprava pri neuspechu ostala platna.
 */
static ch_err replace(char **slot, const char *value, size_t max)
{
    if (value == NULL) {
        free(*slot);
        *slot = NULL;
        return CH_OK;
    }

    if (ch_str_len(value) > max)
        return CH_ERR_RANGE;

    char *copy = ch_str_dup(value);
    if (copy == NULL)
        return CH_ERR_MEM;

    free(*slot);
    *slot = copy;
    return CH_OK;
}

ch_err ch_msg_set_room(ch_msg *self, const char *room)
{
    assert(self != NULL);
    return replace(&self->room, room, CH_MSG_ROOM_MAX);
}

ch_err ch_msg_set_text(ch_msg *self, const char *text)
{
    assert(self != NULL);
    if (text != NULL && !ch_utf8_valid(text))
        return CH_ERR_FORMAT;
    return replace(&self->text, text, CH_MSG_TEXT_MAX);
}

ch_err ch_msg_set_file(ch_msg *self, const char *name, uint64_t size)
{
    assert(self != NULL);

    ch_err err = replace(&self->name, name, CH_MSG_NAME_MAX);
    if (err != CH_OK)
        return err;

    self->body_size = size;
    return CH_OK;
}

void ch_msg_set_flags(ch_msg *self, uint32_t flags)
{
    assert(self != NULL);
    self->flags = flags;
}

ch_err ch_msg_copy(ch_msg *restrict dst, const ch_msg *restrict src)
{
    assert(dst != NULL);
    assert(src != NULL);
    assert(dst != src);

    dst->kind      = src->kind;
    dst->flags     = src->flags;
    dst->body_size = src->body_size;

    if (replace(&dst->room, src->room, CH_MSG_ROOM_MAX) != CH_OK ||
        replace(&dst->text, src->text, CH_MSG_TEXT_MAX) != CH_OK ||
        replace(&dst->name, src->name, CH_MSG_NAME_MAX) != CH_OK) {
        ch_msg_cleanup(dst);        /* ciastocna kopia sa nesmie vratit */
        return CH_ERR_MEM;
    }

    return CH_OK;
}

ch_msg_kind ch_msg_kind_of(const ch_msg *self)
{
    assert(self != NULL);
    return self->kind;
}

const char *ch_msg_room(const ch_msg *self)
{
    assert(self != NULL);
    return self->room;
}

const char *ch_msg_text(const ch_msg *self)
{
    assert(self != NULL);
    return self->text;
}

const char *ch_msg_name(const ch_msg *self)
{
    assert(self != NULL);
    return self->name;
}

uint32_t ch_msg_flags(const ch_msg *self)
{
    assert(self != NULL);
    return self->flags;
}

uint64_t ch_msg_body_size(const ch_msg *self)
{
    assert(self != NULL);
    return self->body_size;
}

const char *ch_msg_kind_name(ch_msg_kind kind)
{
    switch (kind) {
    case CH_MSG_JOIN:  return "JOIN";
    case CH_MSG_LEAVE: return "LEAVE";
    case CH_MSG_TEXT:  return "MSG";
    case CH_MSG_FILE:  return "FILE";
    }
    return "?";
}

ch_err ch_msg_header_put(const ch_msg *self, unsigned char *dst, size_t size)
{
    assert(self != NULL);
    assert(dst != NULL);
    if (size < CH_MSG_HDR_SIZE)
        return CH_ERR_RANGE;

    uint16_t room_len = (uint16_t)ch_str_len(self->room);
    uint16_t name_len = (uint16_t)ch_str_len(self->name);

    ch_put_u16(dst + 0, CH_MSG_MAGIC);
    dst[2] = (unsigned char)CH_MSG_VERSION;
    dst[3] = (unsigned char)self->kind;
    ch_put_u32(dst + 4, self->flags);
    ch_put_u16(dst + 8, room_len);
    ch_put_u16(dst + 10, name_len);
    ch_put_u64(dst + 12, self->body_size);

    return CH_OK;
}

ch_err ch_msg_header_get(ch_msg *self, const unsigned char *src, size_t size)
{
    assert(self != NULL);
    assert(src != NULL);
    if (size < CH_MSG_HDR_SIZE)
        return CH_ERR_RANGE;

    if (ch_get_u16(src) != CH_MSG_MAGIC)
        return CH_ERR_FORMAT;
    if (src[2] != CH_MSG_VERSION)
        return CH_ERR_FORMAT;
    if (src[3] > (unsigned char)CH_MSG_FILE)
        return CH_ERR_FORMAT;

    self->kind      = (ch_msg_kind)src[3];
    self->flags     = ch_get_u32(src + 4);
    self->body_size = ch_get_u64(src + 12);

    return CH_OK;
}
