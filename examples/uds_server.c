/* uds_server.c — sums integers per client, several clients at once.
 * Build:  gcc -Wall -Wextra -g -o uds_server uds_server.c
 * Run:    ./uds_server          (in one terminal)
 *         ./uds_client ...      (in others)
 *
 * Protocol: client writes native-endian ints; server replies with the
 * running total after each one. A zero means "I am done".
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/select.h>

#define SOCK_PATH   "/tmp/uds_sum.sock"
#define MAX_CLIENTS 64

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    int lfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (lfd < 0) { perror("socket"); exit(1); }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof addr);
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCK_PATH, sizeof addr.sun_path - 1);

    unlink(SOCK_PATH);                 /* stale file from an earlier crash */
    if (bind(lfd, (struct sockaddr *)&addr, sizeof addr) < 0) { perror("bind"); exit(1); }
    if (listen(lfd, 8) < 0) { perror("listen"); exit(1); }

    printf("listening on %s\n", SOCK_PATH);

    int  cfd[MAX_CLIENTS], sum[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) { cfd[i] = -1; sum[i] = 0; }

    for (;;) {
        fd_set rset;
        FD_ZERO(&rset);
        FD_SET(lfd, &rset);
        int maxfd = lfd;

        for (int i = 0; i < MAX_CLIENTS; i++)
            if (cfd[i] >= 0) { FD_SET(cfd[i], &rset); if (cfd[i] > maxfd) maxfd = cfd[i]; }

        if (select(maxfd + 1, &rset, NULL, NULL, NULL) < 0) {
            if (errno == EINTR) continue;      /* a signal interrupted us */
            perror("select");
            break;
        }

        if (FD_ISSET(lfd, &rset)) {           /* new client */
            int fd = accept(lfd, NULL, NULL);
            if (fd >= 0) {
                int i = 0;
                while (i < MAX_CLIENTS && cfd[i] >= 0) i++;
                if (i == MAX_CLIENTS) close(fd);           /* table full: reject */
                else { cfd[i] = fd; sum[i] = 0; printf("slot %d connected\n", i); }
            }
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {           /* readable clients */
            if (cfd[i] < 0 || !FD_ISSET(cfd[i], &rset)) continue;

            int v;
            ssize_t n = read(cfd[i], &v, sizeof v);
            if (n == 0) {                                  /* peer closed */
                printf("slot %d disconnected\n", i);
                close(cfd[i]); cfd[i] = -1;
                continue;
            }
            if (n != (ssize_t)sizeof v) continue;          /* partial read: see notes */

            sum[i] += v;
            write(cfd[i], &sum[i], sizeof sum[i]);
            if (v == 0) { close(cfd[i]); cfd[i] = -1; }
        }
    }
    close(lfd);
    unlink(SOCK_PATH);
    return 0;
}
