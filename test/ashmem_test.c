#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <string.h>
#include <errno.h>

#define ASHMEM_NAME_LEN 256
#define ASHMEM_NAME_DEF "dev/ashmem"
#define ASHMEM_NOT_PURGED 0
#define ASHMEM_WAS_PURGED 1
#define ASHMEM_IS_UNPINNED 0
#define ASHMEM_IS_PINNED 1

#define __ASHMEMIOC 0x77
#define ASHMEM_SET_NAME _IOW(__ASHMEMIOC, 1, char[ASHMEM_NAME_LEN])
#define ASHMEM_GET_NAME _IOR(__ASHMEMIOC, 2, char[ASHMEM_NAME_LEN])
#define ASHMEM_SET_SIZE _IOW(__ASHMEMIOC, 3, size_t)
#define ASHMEM_GET_SIZE _IO(__ASHMEMIOC, 4)
#define ASHMEM_SET_PROT_MASK _IOW(__ASHMEMIOC, 5, unsigned long)
#define ASHMEM_GET_PROT_MASK _IO(__ASHMEMIOC, 6)
#define ASHMEM_PIN _IOW(__ASHMEMIOC, 7, struct ashmem_pin)
#define ASHMEM_UNPIN _IOW(__ASHMEMIOC, 8, struct ashmem_pin)
#define ASHMEM_GET_PIN_STATUS _IO(__ASHMEMIOC, 9)
#define ASHMEM_PURGE_ALL_CACHES _IO(__ASHMEMIOC, 10)

struct ashmem_pin {
    unsigned int offset;
    unsigned int len;
};

int main() {
    int fd;
    const char *name = "my_ashmem_test";
    const size_t size = 4096;
    void *ptr;

    printf("Opening /dev/ashmem...\n");
    fd = open("/dev/ashmem", O_RDWR);
    if (fd < 0) {
        perror("Failed to open /dev/ashmem");
        return 1;
    }
    printf("Successfully opened /dev/ashmem (fd=%d)\n", fd);

    if (ioctl(fd, ASHMEM_SET_NAME, name) < 0) {
        perror("ASHMEM_SET_NAME failed");
        close(fd);
        return 1;
    }
    printf("Set ashmem name to '%s'\n", name);

    if (ioctl(fd, ASHMEM_SET_SIZE, size) < 0) {
        perror("ASHMEM_SET_SIZE failed");
        close(fd);
        return 1;
    }
    printf("Set ashmem size to %zu bytes\n", size);

    ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap failed");
        close(fd);
        return 1;
    }
    printf("Successfully mmapped ashmem region at %p\n", ptr);

    sprintf((char*)ptr, "Hello Ashmem!");
    printf("Wrote to ashmem: '%s'\n", (char*)ptr);

    munmap(ptr, size);
    close(fd);
    printf("Test passed!\n");

    return 0;
}
