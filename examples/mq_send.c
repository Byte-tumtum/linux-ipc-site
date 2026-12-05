/* mq_send.c — sends argv[1] at priority argv[2].
 * Build: gcc -Wall -Wextra -g -o mq_send mq_send.c -lrt
 * Usage: ./mq_send "text" [priority]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <fcntl.h>
#include <unistd.h>

#define QNAME "/demoq"

int main(int argc, char **argv)
{
    unsigned prio = (argc > 2) ? (unsigned)atoi(argv[2]) : 1;

    mqd_t mq = mq_open(QNAME, O_WRONLY);      /* receiver creates it */
    if (mq == (mqd_t)-1) { perror("mq_open"); exit(1); }

    const char *msg = (argc > 1) ? argv[1] : "hello";
    if (mq_send(mq, msg, strlen(msg) + 1, prio) < 0) {
        perror("mq_send");
        exit(1);
    }
    mq_close(mq);
    return 0;
}
