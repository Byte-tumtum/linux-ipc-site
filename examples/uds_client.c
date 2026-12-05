/* uds_client.c — talks to uds_server.
 * Build: gcc -Wall -Wextra -g -o uds_client uds_client.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCK_PATH "/tmp/uds_sum.sock"

int main(void)
{
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); exit(1); }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof addr);
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCK_PATH, sizeof addr.sun_path - 1);

    if (connect(fd, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("connect");            /* ENOENT: server not running */
        exit(1);
    }

    int v;
    while (printf("number (0 to quit): "), fflush(stdout), scanf("%d", &v) == 1) {
        if (write(fd, &v, sizeof v) != sizeof v) { perror("write"); break; }
        if (v == 0) break;

        int total;
        if (read(fd, &total, sizeof total) != sizeof total) { perror("read"); break; }
        printf("running total: %d\n", total);
    }
    close(fd);
    return 0;
}
