/* mq_recv.c — creates the queue, prints messages, unlinks on exit.
 * Build: gcc -Wall -Wextra -g -o mq_recv mq_recv.c -lrt
 * Run:   ./mq_recv
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>

#define QNAME  "/demoq"
#define MSGSZ  128
#define MAXMSG 10

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    struct mq_attr attr;
    memset(&attr, 0, sizeof attr);
    attr.mq_maxmsg  = MAXMSG;
    attr.mq_msgsize = MSGSZ;

    mqd_t mq = mq_open(QNAME, O_CREAT | O_RDONLY, 0600, &attr);
    if (mq == (mqd_t)-1) { perror("mq_open"); exit(1); }

    char buf[MSGSZ];
    unsigned prio;

    printf("receiver ready, waiting on %s\n", QNAME);
    for (;;) {
        ssize_t n = mq_receive(mq, buf, sizeof buf, &prio);
        if (n < 0) {
            if (errno == EINTR) continue;
            perror("mq_receive");
            break;
        }

        printf("[prio %u] %.*s\n", prio, (int)n, buf);
        if (strncmp(buf, "quit", 4) == 0) break;
    }

    mq_close(mq);
    mq_unlink(QNAME);      /* remove the name; queue dies at last close */
    return 0;
}
