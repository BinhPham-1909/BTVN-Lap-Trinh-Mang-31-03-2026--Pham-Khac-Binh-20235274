#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    
    if (argc != 4) {
        printf("Sai cu phap!\n");
        return 1;
    }

    int port_s = atoi(argv[1]);
    char *ip_d = argv[2];
    int port_d = atoi(argv[3]);

    
    int sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == -1) {
        perror("socket() failed");
        return 1;
    }

    
    unsigned long ul = 1;
    ioctl(sock, FIONBIO, &ul);           
    ioctl(STDIN_FILENO, FIONBIO, &ul);   

    
    struct sockaddr_in my_addr = {0};
    my_addr.sin_family = AF_INET;
    my_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    my_addr.sin_port = htons(port_s);

    if (bind(sock, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0) {
        perror("Loi bind");
        close(sock);
        return 1;
    }

    
    struct sockaddr_in dest_addr = {0};
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_addr.s_addr = inet_addr(ip_d);
    dest_addr.sin_port = htons(port_d);

    printf("- Lang nghe tin nhan den o cong : %d\n", port_s);
    printf("- San sang gui tin nhan den   : %s:%d\n", ip_d, port_d);
    printf("Nhap tin nhan...\n\n");

    char buf[1024];

    
    while (1) {
        
        struct sockaddr_in sender_addr;
        socklen_t sender_len = sizeof(sender_addr);
        
        
        int n_recv = recvfrom(sock, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&sender_addr, &sender_len);
        
        if (n_recv > 0) {
            buf[n_recv] = '\0';
            
            
            printf("\r[Nhan]: %s", buf);
            fflush(stdout);
        }

        
        int n_read = read(STDIN_FILENO, buf, sizeof(buf) - 1);
        if (n_read > 0) {
            buf[n_read] = '\0';
            
            
            sendto(sock, buf, strlen(buf), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
            
            
            printf("\033[A\33[2K\r");
            printf("[Gui] : %s", buf);
            fflush(stdout);
        }

        
        usleep(10000);
    }

    close(sock);
    return 0;
}