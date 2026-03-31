#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <ctype.h>

typedef struct {
    int fd;         
    int step;         
    char name[100];   
} ClientSession;


void generate_hust_email(char *name, char *mssv, char *output) {
    char *words[20];
    int count = 0;
    char temp_name[100];
    strcpy(temp_name, name);
    char *token = strtok(temp_name, " ");
    while (token != NULL) {
        words[count++] = token;
        token = strtok(NULL, " ");
    }

    if (count < 1) return; 
    char *ten = words[count - 1]; 
    char initials[20] = "";
    for (int i = 0; i < count - 1; i++) {
        int len = strlen(initials);
        initials[len] = toupper(words[i][0]);
        initials[len + 1] = '\0';
    }
    if (strlen(mssv) >= 8) {
        sprintf(output, "=> Email cua ban la: %s.%s%s@sis.hust.edu.vn\n\n", ten, initials, mssv + 2);
    }
}

int main() {
    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listener == -1) return 1;


    unsigned long ul = 1;
    ioctl(listener, FIONBIO, &ul);

    int opt = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(8080);

    bind(listener, (struct sockaddr *)&addr, sizeof(addr));
    listen(listener, 5);
    printf("Server dang cho o cong 8080...\n");
    ClientSession clients[64] = {0};

    char buf[256];
    char response[256];

    while (1) {
        int new_client = accept(listener, NULL, NULL);
        if (new_client != -1) {

            for (int i = 0; i < 64; i++) {
                if (clients[i].fd == 0) {

                    ioctl(new_client, FIONBIO, &ul);
                    clients[i].fd = new_client;
                    clients[i].step = 1;
                    char *msg = "Nhap Ho va Ten: ";
                    send(clients[i].fd, msg, strlen(msg), 0);
                    printf("Client %d ket noi. Da hoi Ten.\n", new_client);
                    break;
                }
            }
        }

        for (int i = 0; i < 64; i++) {
            if (clients[i].fd > 0) {
                int len = recv(clients[i].fd, buf, sizeof(buf) - 1, 0);
                
                if (len > 0) {
                    buf[len] = '\0';
                    buf[strcspn(buf, "\r\n")] = 0; 
                    
                    if (strlen(buf) == 0) continue;


                    if (clients[i].step == 1) {
                        strcpy(clients[i].name, buf);
                        clients[i].step = 2;
                        
                        char *msg = "Nhap MSSV: ";
                        send(clients[i].fd, msg, strlen(msg), 0);
                        printf("Client %d da nhap Ten: %s. Dang hoi MSSV.\n", clients[i].fd, buf);
                        
                    } else if (clients[i].step == 2) {
                        printf("Client %d da nhap MSSV: %s. Dang tao Email...\n", clients[i].fd, buf);
                        
                        generate_hust_email(clients[i].name, buf, response);
                        send(clients[i].fd, response, strlen(response), 0);
                        
                        close(clients[i].fd);
                        clients[i].fd = 0; 
                    }
                } 
                else if (len == 0) {
                    printf("Client %d da ngat ket noi.\n", clients[i].fd);
                    close(clients[i].fd);
                    clients[i].fd = 0;
                }
            }
        }
        
        usleep(10000); 
    }

    close(listener);
    return 0;
}