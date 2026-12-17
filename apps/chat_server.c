/*
 * chat_server - jednoduchy chatovaci server
 *
 * Kazdy klient ma vlastne vlakno. Vlakno precita meno klienta a potom
 * kazdy dalsi riadok rozposle vsetkym ostatnym pripojenym klientom.
 *
 * Protokol (riadky ukoncene CR LF):
 *   klient -> server:  prvy riadok je meno, dalsie riadky su spravy
 *   server -> klient:  "meno: text", "* meno sa pripojil(a)", ...
 *
 * Spustenie:  ./chat_server [port]      (predvolene 5555)
 */
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#include "ch_conn.h"
#include "ch_frame.h"
#include "ch_list.h"
#include "ch_net.h"
#include "ch_str.h"

#define NAME_MAX_LEN 32

/* Jeden pripojeny klient. */
typedef struct client {
    ch_conn *conn;
    char     name[NAME_MAX_LEN + 1];
} client;

/*
 * Zdielany stav servera: zoznam pripojenych klientov a zamok, ktory ho
 * chrani. Pod tym istym zamkom prebieha aj rozposielanie, takze sa
 * klient nemoze odpojit (a uvolnit) uprostred rozposielania. Aby sa
 * neprekryli zapisy do jedneho klienta z roznych vlakien, sa stara
 * zamok na zapis vo vnutri ch_conn.
 */
static ch_list         clients;
static pthread_mutex_t clients_lock = PTHREAD_MUTEX_INITIALIZER;

/* ------------------------------------------------ rozposielanie */

/* Kontext pre ch_list_for_each: kto spravu poslal a co poslat. */
typedef struct broadcast_ctx {
    const client *from;
    const char   *line;
} broadcast_ctx;

static void send_to_one(void *data, void *inout)
{
    client              *c   = data;
    const broadcast_ctx *ctx = inout;

    if (c == ctx->from)
        return;                     /* odosielatelovi spravu nevraciame */

    /*
     * "%s" a nie ctx->line priamo ako format: text od klienta nesmie byt
     * formatovacim retazcom
     * Chybu zapisu ignorujeme: odpojenie vybavi vlakno toho klienta.
     */
    (void)ch_conn_writef(c->conn, "%s", ctx->line);
}

/* Posle riadok vsetkym klientom okrem odosielatela. */
static void broadcast(const client *from, const char *line)
{
    broadcast_ctx ctx = { from, line };

    pthread_mutex_lock(&clients_lock);
    ch_list_for_each(&clients, send_to_one, &ctx);
    pthread_mutex_unlock(&clients_lock);
}

static int same_client(const void *value, const void *key)
{
    return value == key;
}

/* ------------------------------------------------ vlakno klienta */

static void *client_thread(void *arg)
{
    client *c = arg;
    char    line[CH_LINE_MAX + 1];
    char    out[CH_LINE_MAX + NAME_MAX_LEN + 8];

    /* 1. Prvy riadok je meno. */
    if (ch_conn_read_line(c->conn, line, sizeof line) != CH_OK) {
        ch_conn_destroy(c->conn);
        free(c);
        return NULL;
    }
    ch_str_trim(line);
    if (line[0] == '\0' ||
        ch_str_copy(c->name, sizeof c->name, line) != CH_OK) {
        (void)ch_conn_writef(c->conn, "* neplatne meno");
        ch_conn_destroy(c->conn);
        free(c);
        return NULL;
    }

    /* 2. Zaradenie medzi pripojenych klientov. */
    pthread_mutex_lock(&clients_lock);
    int ok = ch_list_push_back(&clients, c);
    pthread_mutex_unlock(&clients_lock);
    if (!ok) {
        ch_conn_destroy(c->conn);
        free(c);
        return NULL;
    }

    printf("pripojil sa %s\n", c->name);
    fflush(stdout);
    snprintf(out, sizeof out, "* %s sa pripojil(a)", c->name);
    broadcast(c, out);

    /* 3. Kazdy dalsi riadok je sprava pre ostatnych. */
    while (ch_conn_read_line(c->conn, line, sizeof line) == CH_OK) {
        snprintf(out, sizeof out, "%s: %s", c->name, line);
        broadcast(c, out);
    }

    /*
     * 4. Klient sa odpojil (alebo poslal prilis dlhy riadok). Najprv ho
     * vyradime zo zoznamu: po odomknuti uz don ziadne ine vlakno
     * nezapisuje, a az potom spojenie zatvorime a pamat uvolnime.
     */
    pthread_mutex_lock(&clients_lock);
    ch_list_remove(&clients, same_client, c);
    pthread_mutex_unlock(&clients_lock);

    printf("odpojil sa %s\n", c->name);
    fflush(stdout);
    snprintf(out, sizeof out, "* %s sa odpojil(a)", c->name);
    broadcast(c, out);

    ch_conn_destroy(c->conn);
    free(c);
    return NULL;
}

/* ---------------------------------------------------------- main */

int main(int argc, char **argv)
{
    uint16_t port = argc > 1 ? (uint16_t)atoi(argv[1]) : 5555;

    /*
     * Zapis do spojenia, ktore protistrana uz zavrela, vyvola signal
     * SIGPIPE, ktory by ukoncil cely server. Ignorujeme ho; write potom
     * vrati chybu EPIPE a ch_conn_write ju ohlasi ako CH_ERR_IO.
     */
    signal(SIGPIPE, SIG_IGN);

    int listen_fd = ch_net_listen(port);
    if (listen_fd < 0) {
        perror("ch_net_listen");
        return EXIT_FAILURE;
    }
    printf("server pocuva na porte %u\n", (unsigned)ch_net_port_of(listen_fd));
    fflush(stdout);

    ch_list_init(&clients);

    for (;;) {
        int fd = accept(listen_fd, NULL, NULL);
        if (fd < 0) {
            perror("accept");
            continue;
        }

        client *c = calloc(1, sizeof *c);
        if (c == NULL || (c->conn = ch_conn_create(fd)) == NULL) {
            close(fd);
            free(c);
            continue;
        }

        /* Odpojene vlakno: po skonceni uvolni prostriedky samo,
           netreba nanho cakat cez pthread_join. */
        pthread_t tid;
        if (pthread_create(&tid, NULL, client_thread, c) != 0) {
            ch_conn_destroy(c->conn);
            free(c);
            continue;
        }
        pthread_detach(tid);
    }
}
