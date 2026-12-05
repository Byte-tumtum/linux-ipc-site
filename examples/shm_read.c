/* shm_read.c — prints what shm_write publishes, then exits.
 * Build: gcc -Wall -Wextra -g -o shm_read shm_read.c -lrt
 * Start shm_write first (it creates the object), then run this.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

struct shared {
    int  ready;
    char text[256];
};

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    int fd = shm_open("/demo_shm", O_RDWR, 0600);
    if (fd < 0) { perror("shm_open"); exit(1); }

    struct shared *s = mmap(NULL, sizeof *s, PROT_READ | PROT_WRITE,
                            MAP_SHARED, fd, 0);
    if (s == MAP_FAILED) { perror("mmap"); exit(1); }
    close(fd);

    for (;;) {
        if (__atomic_load_n(&s->ready, __ATOMIC_ACQUIRE)) {
            printf("read: %s\n", s->text);
            if (strstr(s->text, "19")) break;
            __atomic_store_n(&s->ready, 0, __ATOMIC_RELEASE);
        } else {
            usleep(1000);
        }
    }

    munmap(s, sizeof *s);
    return 0;
}
