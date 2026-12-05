/* tcp_client.c — sends pairs of ints to tcp_server and prints the sum.
 * Build: gcc -Wall -Wextra -g -o tcp_client tcp_client.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT "20000"
#define HOST "127.0.0.1"

int main(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); exit(1); }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(atoi(PORT));
    if (inet_pton(AF_INET, HOST, &addr.sin_addr) != 1) { perror("inet_pton"); exit(1); }

    if (connect(fd, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("connect");
        exit(1);
    }

    int pair[2];
    while (printf("two ints: "), fflush(stdout),
           scanf("%d %d", &pair[0], &pair[1]) == 2) {
        if (write(fd, pair, sizeof pair) != sizeof pair) { perror("write"); break; }

        int total;
        if (read(fd, &total, sizeof total) != sizeof total) break;
        printf("sum = %d\n", total);

        if (pair[0] == 0 && pair[1] == 0) break;
    }
    close(fd);
    return 0;
}
