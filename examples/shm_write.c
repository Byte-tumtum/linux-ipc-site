/* shm_write.c — publishes 20 messages into a shared-memory segment.
 * Build: gcc -Wall -Wextra -g -o shm_write shm_write.c -lrt
 *
 * NOTE: the ready flag is a teaching device for one writer/one reader and
 * a small payload. Real code should use a process-shared mutex, a POSIX
 * semaphore, or a seqlock. See section 4 of the companion page.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

struct shared {
    int  ready;          /* 1 = text holds a fresh message */
    char text[256];
};

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    int fd = shm_open("/demo_shm", O_CREAT | O_RDWR, 0600);
    if (fd < 0) { perror("shm_open"); exit(1); }
    if (ftruncate(fd, sizeof(struct shared)) < 0) { perror("ftruncate"); exit(1); }

    struct shared *s = mmap(NULL, sizeof *s, PROT_READ | PROT_WRITE,
                            MAP_SHARED, fd, 0);
    if (s == MAP_FAILED) { perror("mmap"); exit(1); }
    close(fd);

    memset(s, 0, sizeof *s);

    for (int i = 0; i < 20; i++) {
        while (__atomic_load_n(&s->ready, __ATOMIC_ACQUIRE))
            usleep(1000);                       /* wait until reader took the last one */

        snprintf(s->text, sizeof s->text, "update number %d", i);
        __atomic_store_n(&s->ready, 1, __ATOMIC_RELEASE);
        printf("published: %s\n", s->text);
        sleep(1);
    }

    munmap(s, sizeof *s);
    shm_unlink("/demo_shm");
    return 0;
}
