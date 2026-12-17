#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ch_buf.h"
#include "ch_conn.h"
#include "ch_frame.h"

struct ch_conn {
    int             fd;
    ch_buf          in;
    pthread_mutex_t write_lock;
};

ch_conn *ch_conn_create(int fd)
{
    ch_conn *self = malloc(sizeof *self);
    if (self == NULL)
        return NULL;

    if (ch_buf_init(&self->in, CH_LINE_MAX) != CH_OK) {
        free(self);
        return NULL;
    }

    if (pthread_mutex_init(&self->write_lock, NULL) != 0) {
        ch_buf_cleanup(&self->in);
        free(self);
        return NULL;
    }

    self->fd = fd;
    return self;
}

void ch_conn_destroy(ch_conn *self)
{
    if (self == NULL)
        return;
    if (self->fd >= 0)
        close(self->fd);
    pthread_mutex_destroy(&self->write_lock);
    ch_buf_cleanup(&self->in);
    free(self);
}

int ch_conn_fd(const ch_conn *self)
{
    assert(self != NULL);
    return self->fd;
}

ch_err ch_conn_pump(ch_conn *self)
{
    assert(self != NULL);

    unsigned char chunk[4096];
    ssize_t n;

    do {
        n = read(self->fd, chunk, sizeof chunk);
    } while (n < 0 && errno == EINTR);

    if (n == 0)
        return CH_ERR_IO;          /* protistrana zatvorila spojenie */
    if (n < 0)
        return CH_ERR_IO;

    return ch_buf_append(&self->in, chunk, (size_t)n);
}

ch_err ch_conn_next_line(ch_conn *self, char *out, size_t size, int *found)
{
    assert(self != NULL);
    return ch_frame_line(&self->in, out, size, found);
}

ch_err ch_conn_read_line(ch_conn *self, char *out, size_t size)
{
    for (;;) {
        int    found = 0;
        ch_err err = ch_conn_next_line(self, out, size, &found);
        if (err != CH_OK)
            return err;
        if (found)
            return CH_OK;
        if ((err = ch_conn_pump(self)) != CH_OK)
            return err;
    }
}

ch_err ch_conn_read_exact(ch_conn *self, void *restrict dst, size_t size)
{
    assert(self != NULL);
    assert(dst != NULL || size == 0);

    unsigned char *p = dst;
    size_t got = 0;

    while (got < size) {
        size_t have = ch_buf_size(&self->in);
        if (have > 0) {
            size_t take = (have < size - got) ? have : size - got;
            memcpy(p + got, ch_buf_data(&self->in), take);
            ch_buf_consume(&self->in, take);
            got += take;
            continue;
        }
        ch_err err = ch_conn_pump(self);
        if (err != CH_OK)
            return err;
    }

    return CH_OK;
}

/* Zapis bez zamku; volajuci ho musi drzat. */
static ch_err write_raw(int fd, const void *data, size_t size)
{
    const unsigned char *p = data;
    size_t sent = 0;

    while (sent < size) {
        ssize_t n = write(fd, p + sent, size - sent);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return CH_ERR_IO;
        }
        sent += (size_t)n;        /* jedno volanie nemusi odoslat vsetko */
    }
    return CH_OK;
}

ch_err ch_conn_write(ch_conn *self, const void *data, size_t size)
{
    assert(self != NULL);

    pthread_mutex_lock(&self->write_lock);
    ch_err err = write_raw(self->fd, data, size);
    pthread_mutex_unlock(&self->write_lock);
    return err;
}

ch_err ch_conn_writef(ch_conn *self, const char *fmt, ...)
{
    char line[CH_LINE_MAX + 2];
    va_list ap;

    va_start(ap, fmt);
    int n = vsnprintf(line, sizeof line - 2, fmt, ap);
    va_end(ap);

    if (n < 0 || (size_t)n >= sizeof line - 2)
        return CH_ERR_RANGE;

    line[n]     = '\r';
    line[n + 1] = '\n';
    return ch_conn_write(self, line, (size_t)n + 2);
}

ch_err ch_conn_write_body(ch_conn *self, const char *restrict line,
                          const void *restrict body, size_t size)
{
    assert(self != NULL);
    assert(line != NULL);

    size_t line_len = strlen(line);
    if (line_len + 2 > CH_LINE_MAX)
        return CH_ERR_RANGE;

    char header[CH_LINE_MAX + 2];
    memcpy(header, line, line_len);
    header[line_len]     = '\r';
    header[line_len + 1] = '\n';

    /*
     * Riadok a telo musia odist bez toho, aby sa medzi ne vmiestil
     * zapis ineho vlakna, preto je zamok drzany cez obe casti.
     */
    pthread_mutex_lock(&self->write_lock);
    ch_err err = write_raw(self->fd, header, line_len + 2);
    if (err == CH_OK && size > 0)
        err = write_raw(self->fd, body, size);
    pthread_mutex_unlock(&self->write_lock);

    return err;
}
