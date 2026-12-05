# Linux IPC — study site

A single-file website explaining the mechanisms of inter-process
communication on Linux, written as a companion to a hands-on IPC course.
Open it directly in a browser:

    xdg-open index.html          # or: firefox index.html

No server, no build step, no network access required. The sidebar is an
index; the self-check questions at the end are the fastest way to test
yourself.

## What's covered

- Why processes are isolated and what the kernel does instead
- Foundations: virtual memory/pages, file descriptors, blocking I/O, `errno`
- Unix domain sockets (stream/datagram, lifecycle, peer credentials)
- Multiplexing: `select`, `poll`, `epoll`, level vs edge triggering
- POSIX message queues (and how they differ from System V)
- Shared memory: `mmap`, `shm_open`, `MAP_SHARED`, synchronisation pitfalls
- Signals: dispositions, `sigaction`, masks, async-signal safety, `signalfd`
- Pipes and FIFOs (framing, EOF, `SIGPIPE`)
- TCP/UDP sockets: addressing, byte order, framing, a multiplexed server
- One event loop over several kinds of IPC at once
- A comparison table and a decision procedure
- The ring-topology "distributed memory" project design
- Cheat sheet, debugging tools, a table of classic failure modes

## Examples

The `examples/` directory holds the C programs from the listings. They
need only gcc and glibc:

    cd examples
    make            # builds everything
    make clean      # removes binaries and the Unix socket file

### Unix domain sockets

    ./uds_server            # terminal 1
    ./uds_client            # terminal 2 (start two or three)

Each client has its own running total; none blocks the others. That is
multiplexing working. A zero ends the conversation.

### Message queues

    ./mq_recv               # terminal 1 (creates /dev/mqueue/demoq)
    ./mq_send "hello" 1     # terminal 2
    ./mq_send "urgent" 9    # arrives before lower-priority backlog
    ./mq_send "quit" 1

### Shared memory

    ./shm_write             # terminal 1 (creates /dev/shm/demo_shm)
    ./shm_read              # terminal 2

The reader start order matters: the writer creates and truncates the
object. Watch the updates appear with no copying between the processes.

### Signals

    ./sig_catch             # then Ctrl-C, or: kill <pid>

### TCP

    ./tcp_server            # terminal 1
    ./tcp_client            # terminal 2 (run several)
    # input: "3 4" then "0 0" to end

## Reading order

Read the page top to bottom once. Afterwards, use the sidebar as an
index and the cheat sheet when you are at a keyboard.

## Note

The explanations and code here are original study notes on standard
Linux interfaces, not a reproduction of any course's material. Man pages
are the authority; where this page and a man page disagree, trust the
man page.
