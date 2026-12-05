/* tcp_server.c — sums pairs of ints from any number of TCP clients.
 * Build: gcc -Wall -Wextra -g -o tcp_server tcp_server.c
 * Run:   ./tcp_server          (listens on 0.0.0.0:20000)
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>

#define PORT        20000
#define MAX_CLIENTS 64

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    int lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0) { perror("socket"); exit(1); }

    int one = 1;
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port        = htons(PORT);

    if (bind(lfd, (struct sockaddr *)&addr, sizeof addr) < 0) { perror("bind"); exit(1); }
    if (listen(lfd, 16) < 0) { perror("listen"); exit(1); }
    printf("listening on port %d\n", PORT);

    int cfd[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) cfd[i] = -1;

    for (;;) {
        fd_set rset;
        FD_ZERO(&rset);
        FD_SET(lfd, &rset);
        int maxfd = lfd;

        for (int i = 0; i < MAX_CLIENTS; i++)
            if (cfd[i] >= 0) { FD_SET(cfd[i], &rset); if (cfd[i] > maxfd) maxfd = cfd[i]; }

        if (select(maxfd + 1, &rset, NULL, NULL, NULL) < 0) {
            if (errno == EINTR) continue;
            perror("select");
            break;
        }

        if (FD_ISSET(lfd, &rset)) {
            struct sockaddr_in peer;
            socklen_t plen = sizeof peer;
            int fd = accept(lfd, (struct sockaddr *)&peer, &plen);
            if (fd >= 0) {
                printf("client %s:%d\n",
                       inet_ntoa(peer.sin_addr), ntohs(peer.sin_port));
                int i = 0;
                while (i < MAX_CLIENTS && cfd[i] >= 0) i++;
                if (i == MAX_CLIENTS) close(fd);
                else cfd[i] = fd;
            }
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (cfd[i] < 0 || !FD_ISSET(cfd[i], &rset)) continue;

            int pair[2];
            ssize_t n = read(cfd[i], pair, sizeof pair);
            if (n == 0) { close(cfd[i]); cfd[i] = -1; continue; }
            if (n != (ssize_t)sizeof pair) continue;   /* partial: see notes */

            int total = pair[0] + pair[1];
            write(cfd[i], &total, sizeof total);

            if (pair[0] == 0 && pair[1] == 0) { close(cfd[i]); cfd[i] = -1; }
        }
    }
    close(lfd);
    return 0;
}
