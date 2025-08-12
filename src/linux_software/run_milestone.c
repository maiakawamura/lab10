#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

#define GPIO_FIFO_ADDRESS 0x43c10000
#define PAGE_SIZE 4096

int main()
{
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        perror("Failed to open /dev/mem");
        return 1;
    }

    // map rgb address
    void *fifo_addr = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, GPIO_FIFO_ADDRESS);
    if (fifo_addr == MAP_FAILED) {
        perror("failed to map");
        close(fd);
        return 1;
    }
    int i;
    int word_cnt = 0;
    int count = 0;
    int temp = 0;
    printf("Reading 10 seconds worth of data: \n");
    // loop forever and update led values
    while (word_cnt < 480000) {
        count = *(uint32_t*)(fifo_addr + 0x1c); // receive occupancy reg offset is 0x1c
        if (count > 0) {
            temp = *(uint32_t*)(fifo_addr + 0x20);
            word_cnt++;
        }
    }
    printf("Finished reading\n");
    // unmap and close
    munmap(fifo_addr, PAGE_SIZE);
    close(fd);
    return 0;
}
