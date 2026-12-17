/*
 * ch_net - zalozenie schranok
 *
 * Tenka vrstva nad rozhranim POSIX, aby sa volania getaddrinfo,
 * socket, bind, listen a connect nemuseli opakovat v serveri,
 * v klientovi aj pri priamom spojeni medzi klientmi.
 */
#ifndef CH_NET_H
#define CH_NET_H

#include <stddef.h>
#include <stdint.h>

/* Pocuvajuca schranka na zadanom porte; 0 znamena pridelenie systemom. */
int ch_net_listen(uint16_t port);

/* Spojenie na host:port; vracia popisovac alebo -1. */
int ch_net_connect(const char *host, uint16_t port);

/* Cislo portu, na ktorom schranka naozaj pocuva. */
uint16_t ch_net_port_of(int fd);

/* Textova adresa protistrany spojenia. */
void ch_net_peer_addr(int fd, char *out, size_t size);

#endif /* CH_NET_H */
