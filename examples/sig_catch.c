/* sig_catch.c — installs sigaction handlers and exits cleanly on Ctrl-C.
 * Build: gcc -Wall -Wextra -g -o sig_catch sig_catch.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

static volatile sig_atomic_t stop = 0;

static void on_term(int sig)
{
    (void)sig;
    stop = 1;                 /* the ONLY kind of thing to do here */
}

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    struct sigaction sa;
    sa.sa_handler = on_term;
    sigemptyset(&sa.sa_mask);       /* signals to block while handling */
    sa.sa_flags = 0;                /* no SA_RESTART: interrupt syscalls */

    if (sigaction(SIGINT, &sa, NULL) < 0 ||
        sigaction(SIGTERM, &sa, NULL) < 0) {
        perror("sigaction");
        exit(1);
    }

    printf("pid %d: waiting (try Ctrl-C, or kill %d)\n", getpid(), getpid());
    while (!stop) {
        pause();                    /* sleep until ANY signal arrives */
    }
    printf("\nshutting down cleanly\n");
    return 0;
}
