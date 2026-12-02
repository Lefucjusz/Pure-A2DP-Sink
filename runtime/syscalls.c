#include <errno.h>
#include <stddef.h>
#include <sys/stat.h>
#include <system.h>
#include <fsl_common.h>

#include <SEGGER_RTT.h>

#define UNUSED_ARG(x) do { (void)(x); } while (0)

int _open(const char *file, int flags, int mode)
{
    UNUSED_ARG(file);
    UNUSED_ARG(flags);
    UNUSED_ARG(mode);

    errno = ENOSYS;

    return -1;
}

int _write(int fd, const char *buf, size_t len)
{
    // UNUSED_ARG(fd);
    // UNUSED_ARG(buf);
    // UNUSED_ARG(len);
    //
    // errno = ENOSYS;

    if ((fd == 1) || (fd == 2)) {
        SEGGER_RTT_Write(0, buf, len);
        return len;
    }

    errno = ENOTSUP;

    return -1;
}

int _read(int fd, char *buf, size_t len)
{
    UNUSED_ARG(fd);
    UNUSED_ARG(buf);
    UNUSED_ARG(len);

    errno = ENOSYS;

    return -1;
}

int _lseek(int fd, int pos, int dir)
{
    UNUSED_ARG(fd);
    UNUSED_ARG(pos);
    UNUSED_ARG(dir);

    errno = ENOSYS;

    return -1;
}

int _close(int fd)
{
    UNUSED_ARG(fd);

    errno = ENOSYS;

    return -1;
}

int _fstat(int fd, struct stat *st)
{
    UNUSED_ARG(fd);
    UNUSED_ARG(st);

    errno = ENOSYS;

    return -1;
}

int _isatty(int fd)
{
    UNUSED_ARG(fd);

    errno = ENOSYS;

    return 0;
}

void *_sbrk(int incr)
{
    /* Defined by the linker script */
    extern char _heap_start[];
    extern char _heap_limit[];

    static char *current_heap_end;
    char *current_block_address;

    if (current_heap_end == NULL) {
        current_heap_end = _heap_start;
    }

    current_block_address = current_heap_end;

    /* We need to align heap to word boundary to not get hard faults. We assume
     * that heap starts on word boundary, hence make sure we always add
     * a multiple of 4 to it. */
    incr = SDK_SIZEALIGN(incr, 4); // Align value to word boundary

    if ((current_heap_end + incr) > _heap_limit) {
        errno = ENOMEM; // Heap has overflown
        return (void *)-1;
    }
    current_heap_end += incr;

    return current_block_address;
}

void _exit(int code)
{
    UNUSED_ARG(code);
#if !defined(DEBUG)
    system_reset();
#else
    __asm__ __volatile__("bkpt #0\n");
    system_reset();
#endif
}

void abort(void)
{
#if !defined(DEBUG)
    system_reset();
#else
    __asm__ __volatile__("bkpt #0\n");
    system_reset();
#endif
}
