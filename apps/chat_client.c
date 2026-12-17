/*
 * chat_client - jednoduchy chatovaci klient
 *
 * Dve vlakna:
 *   hlavne vlakno    cita riadky z klavesnice a posiela ich serveru,
 *   vlakno prijimaca cita riadky zo servera a vypisuje ich.
 *
 * Prijimac pouziva iba citanie (prijimaci zasobnik ch_conn), hlavne
 * vlakno iba zapis (chraneny zamkom vo vnutri ch_conn), takze si
 * vlakna navzajom neprekazaju.
 *
 * Spustenie:  ./chat_client meno [host] [port]
 *             (predvolene localhost 5555; koniec: Ctrl+D)
 */
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#include "ch_conn.h"
#include "ch_frame.h"
#include "ch_net.h"

/* Vlakno prijimaca: vypisuje vsetko, co pride zo servera. */
static void *receiver_thread(void *arg)
{
    ch_conn *conn = arg;
    char     line[CH_LINE_MAX + 1];

    while (ch_conn_read_line(conn, line, sizeof line) == CH_OK) {
        printf("%s\n", line);
        fflush(stdout);
    }
    return NULL;                    /* server zavrel spojenie */
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "pouzitie: %s meno [host] [port]\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *name = argv[1];
    const char *host = argc > 2 ? argv[2] : "localhost";
    uint16_t    port = argc > 3 ? (uint16_t)atoi(argv[3]) : 5555;

    int fd = ch_net_connect(host, port);
    if (fd < 0) {
        fprintf(stderr, "nepodarilo sa pripojit na %s:%u\n", host, (unsigned)port);
        return EXIT_FAILURE;
    }

    ch_conn *conn = ch_conn_create(fd);
    if (conn == NULL) {
        fprintf(stderr, "nedostatok pamate\n");
        return EXIT_FAILURE;
    }

    signal(SIGPIPE, SIG_IGN);       /* odpojeny server nesmie zhodit klienta */

    /* Prvy riadok protokolu je meno. */
    if (ch_conn_writef(conn, "%s", name) != CH_OK) {
        fprintf(stderr, "odoslanie mena zlyhalo\n");
        ch_conn_destroy(conn);
        return EXIT_FAILURE;
    }

    pthread_t receiver;
    if (pthread_create(&receiver, NULL, receiver_thread, conn) != 0) {
        fprintf(stderr, "vlakno sa nepodarilo vytvorit\n");
        ch_conn_destroy(conn);
        return EXIT_FAILURE;
    }

    /* Hlavne vlakno: klavesnica -> server. */
    char text[CH_LINE_MAX];
    while (fgets(text, sizeof text, stdin) != NULL) {
        text[strcspn(text, "\r\n")] = '\0';     /* bez konca riadka */
        if (text[0] == '\0')
            continue;
        if (ch_conn_writef(conn, "%s", text) != CH_OK)
            break;                              /* server je prec */
    }

    /*
     * Koniec vstupu: serveru oznamime, ze uz nic neposleme (polovicne
     * zatvorenie). Server nas vyradi a spojenie zavrie, vlakno
     * prijimaca dostane koniec suboru a skonci; potom ho pripojime.
     */
    shutdown(fd, SHUT_WR);
    pthread_join(receiver, NULL);

    ch_conn_destroy(conn);
    return EXIT_SUCCESS;
}
