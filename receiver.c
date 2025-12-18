// receiver.c - كود المستقبل (يعرض أرقام المقارنة)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib,"ws2_32.lib")
#define MY_PORT 8081      
#define BUFFER_SIZE 1024

void setup_window() {
    system("title RECEIVER - Client 2");
    system("mode con: cols=50 lines=25");
    system("color 09"); // أزرق ثابت
}

void SetConsoleColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int calculate_parity(const char *data) {
    int parity = 0;
    for (int i = 0; data[i] != '\0'; i++) parity ^= data[i];
    return parity;
}
unsigned short calculate_crc16(const char *data) {
    unsigned short crc = 0xFFFF;
    for (int i = 0; data[i] != '\0'; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) crc = (crc >> 1) ^ 0xA001;
            else crc = crc >> 1;
        }
    }
    return crc;
}
int calculate_checksum(const char *data) {
    unsigned int sum = 0;
    for (int i = 0; data[i] != '\0'; i++) sum += data[i];
    return sum % 256;
}

int main() {
    setup_window();
    WSADATA wsa;
    SOCKET server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    
    WSAStartup(MAKEWORD(2,2), &wsa);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(MY_PORT);
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);

    printf("Receiver is ready. Waiting for data...\n");

    while(1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        
        memset(buffer, 0, BUFFER_SIZE);
        int valread = recv(new_socket, buffer, BUFFER_SIZE, 0);
        
        if (valread > 0) {
            char data[BUFFER_SIZE]={0}, method[20]={0}, r_code[64]={0}, c_code[64]={0};
            
            char *p1 = strchr(buffer, '|');
            char *p2 = strrchr(buffer, '|');

            if (p1 && p2) {
                strncpy(data, buffer, p1 - buffer);
                strncpy(method, p1 + 1, p2 - p1 - 1);
                strcpy(r_code, p2 + 1);
                
                system("cls");
                printf("\n=== RECEIVED PACKET ===\n");
                printf("Method: %s\n", method);
                printf("Data:   %s\n", data);
                printf("-----------------------\n");

                // إعادة الحساب
                if (strcmp(method, "Parity") == 0) sprintf(c_code, "%d", calculate_parity(data));
                else if (strcmp(method, "CRC16") == 0) sprintf(c_code, "%X", calculate_crc16(data));
                else sprintf(c_code, "%d", calculate_checksum(data));

                // --- عرض المقارنة (الدليل) ---
                printf("Check Codes:\n");
                printf(" > Sent Code:  %s\n", r_code);
                printf(" > Calc Code:  %s\n", c_code);
                printf("-----------------------\n");

                printf("Status: ");
                if (strcmp(r_code, c_code) == 0) {
                    SetConsoleColor(10); // أخضر فاتح
                    printf("[ DATA IS CORRECT ]\n");
                } else {
                    SetConsoleColor(12); // أحمر فاتح
                    printf("[ DATA IS NOT CORRECT ]\n");
                }
                
                SetConsoleColor(9); // العودة للأزرق
                printf("\nWaiting for next packet...\n");
            }
        }
        closesocket(new_socket);
    }
    
    closesocket(server_fd);
    WSACleanup();
    return 0;
}