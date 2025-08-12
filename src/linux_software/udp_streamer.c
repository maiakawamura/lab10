#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT_NUMBER 25344
#define IP_ADDRESS_STRING "192.168.1.4"
#define GPIO_FIFO_ADDRESS 0x43c10000
#define PAGE_SIZE 4096

int main(int argc, char *argv[]) {
    char* ip_address = argv[1];
    int sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd == -1) {
        perror("socket failed\n");
        return 1;
    }
    
    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_port = htons(PORT_NUMBER);

    if (inet_pton(AF_INET, ip_address, &dest_addr.sin_addr) == 0) {
        fprintf(stderr, "inet_aton() failed\n");
        return 1;
    }
    
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        perror("Failed to open /dev/mem");
        return 1;
    }

    void *fifo_addr = mmap(NULL, PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, GPIO_FIFO_ADDRESS);
    if (fifo_addr == MAP_FAILED) {
        perror("failed to map");
        close(fd);
        return 1;
    }

    int i = 0;
    int udp_cnt = 0;
    int count = 0;
    int data = 0;
    char message[1028];
    int max_cnt = 256;
    while(1) {
        count = *(uint32_t*)(fifo_addr + 0x1c); // receive occupancy offset
        if(count > max_cnt) {
            i++;
            udp_cnt++;
            message[0] = udp_cnt;
            message[1] = udp_cnt>>8;
            message[2] = udp_cnt>>16;
            message[3] = udp_cnt>>24;
            for (int j = 0; j < max_cnt; j++) {
                data = *(uint32_t*)(fifo_addr + 0x20);
                message[4*(j + 1)] = data;
                message[4*(j + 1) + 1] = data>>8;
                message[4*(j + 1) + 2] = data>>16;
                message[4*(j + 1) + 3] = data>>24;
            }
        
        ssize_t sent_bytes = sendto(sockfd, message, 1028, 0,
                                (const struct sockaddr *)&dest_addr, sizeof(dest_addr));

        if (sent_bytes < 0) {
            perror("error sending data\n");
            exit(EXIT_FAILURE);
        }
        }
    }

    munmap(fifo_addr, PAGE_SIZE);
    close(sockfd);
    return 0;
}
