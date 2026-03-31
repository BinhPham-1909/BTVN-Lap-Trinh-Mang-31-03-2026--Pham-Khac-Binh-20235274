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
    if (argc != 3) {
        printf("Sai cu phap");
        return 1;
    }

    int client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == -1) {
        perror("socket error");
        return 1;
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(atoi(argv[2]));
    if (connect(client, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Server error");
        return 1;
    }
    unsigned long ul = 1;
    ioctl(client, FIONBIO, &ul);
    ioctl(STDIN_FILENO, FIONBIO, &ul);

    printf("Server connected\n");

    char buf[256];

    
    while (1) {
        
        int n_recv = recv(client, buf, sizeof(buf) - 1, 0);
        if (n_recv > 0) {
            buf[n_recv] = '\0';
            printf("%s", buf);
            fflush(stdout); 
        } 
        else if (n_recv == 0) {
            
            printf("\n=> Server Disconnected\n");
            break;
        } 
        else if (n_recv == -1 && errno != EWOULDBLOCK) {
           
            perror("\nLoi nhan du lieu");
            break;
        }
        int n_read = read(STDIN_FILENO, buf, sizeof(buf) - 1);
        if (n_read > 0) {
            buf[n_read] = '\0';
            send(client, buf, strlen(buf), 0);
        } 
        else if (n_read == -1 && errno != EWOULDBLOCK) {
            
            perror("\nLoi ban phim");
            break;
        }

        usleep(10000);
    }

    close(client);
    return 0;
}