// server.c - كود السيرفر (مع إضافة عرض الباينري)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>
#include <time.h> 

#pragma comment(lib,"ws2_32.lib")
#define MY_PORT 8080        
#define RECEIVER_PORT 8081  
#define BUFFER_SIZE 1024

void setup_window() {
    system("title SERVER - Man In The Middle");
    system("mode con: cols=65 lines=30");
    system("color 0D"); // لون بنفسجي
}

// دالة لطباعة الباينري
void print_byte_visual(char c) {
    for (int i = 7; i >= 0; i--) printf("%d", (c >> i) & 1);
}

// دالة التخريب (تمت إضافة عرض الباينري هنا)
void corrupt_data_readable(char *packet) {
    char *separator = strchr(packet, '|'); 
    if (separator != NULL) {
        int data_len = separator - packet; 
        if (data_len > 0) {
            int random_index = rand() % data_len;
            char old_char = packet[random_index]; 
            int bit_to_flip = rand() % 8;
            
            packet[random_index] ^= (1 << bit_to_flip);
            char new_char = packet[random_index]; 

            printf("\n[!] INJECTING ERROR (CORRUPTION)...\n");
            printf("Target Position: Index [%d]\n", random_index);
            
            // عرض الحرف الأصلي مع الباينري
            printf("Original Char:   '%c'  (Binary: ", old_char);
            print_byte_visual(old_char);
            printf(")\n");
            
            // عرض الحرف المخرب مع الباينري (بالأحمر)
            printf("Corrupted Char:  '%c'  (Binary: ", new_char);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12); // لون أحمر
            print_byte_visual(new_char);
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 13); // عودة للبنفسجي
            printf(")\n");
            
            printf("Action: Flipped Bit #%d\n", bit_to_flip);
        }
    }
}

int main() {
    setup_window();
    WSADATA wsa;
    SOCKET server_fd, client_sock, receiver_sock;
    struct sockaddr_in address, receiver_addr;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    srand(time(0)); 
    WSAStartup(MAKEWORD(2,2), &wsa);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(MY_PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3); 

    printf("\n>>> SERVER LISTENING...\n");

    while(1) {
        client_sock = accept(server_fd, (struct sockaddr *)&address, &addrlen);
        
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_sock, buffer, BUFFER_SIZE, 0);
        
        system("cls");
        printf("\n[+] PACKET CAPTURED\n");
        printf("    Content: %s\n", buffer);

        // استخراج اسم الطريقة
        char temp_buffer[BUFFER_SIZE];
        strcpy(temp_buffer, buffer); 
        
        char *p1 = strchr(temp_buffer, '|');
        char *p2 = strrchr(temp_buffer, '|');
        char method_found[20] = {0};

        if (p1 && p2) {
            strncpy(method_found, p1 + 1, p2 - p1 - 1); 
        }

        printf("\n[?] DECISION MODE for: %s\n", method_found);

        // المنطق: (الأول عشوائي، الثاني خطأ، الثالث صح)
        if (strcmp(method_found, "Parity") == 0) {
            // Parity: عشوائي
            if (rand() % 2 == 0) {
                printf("[!!] Mode: RANDOM -> decided to CORRUPT.\n");
                corrupt_data_readable(buffer);
            } else {
                printf("[OK] Mode: RANDOM -> decided to PASS.\n");
            }
        
        } else if (strcmp(method_found, "CRC16") == 0) {
            // CRC16: ديما خطأ
            printf("[!!] Mode: ALWAYS CORRUPT (Forcing Error).\n");
            corrupt_data_readable(buffer);
            
        } else {
            // Checksum: ديما صح
            printf("[OK] Mode: ALWAYS SAFE (No Corruption Applied).\n");
        }

        // الإرسال للمستقبل
        receiver_sock = socket(AF_INET, SOCK_STREAM, 0);
        receiver_addr.sin_family = AF_INET;
        receiver_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        receiver_addr.sin_port = htons(RECEIVER_PORT);

        if (connect(receiver_sock, (struct sockaddr *)&receiver_addr, sizeof(receiver_addr)) >= 0) {
            send(receiver_sock, buffer, strlen(buffer), 0);
            printf("\n[>>] Sent to Receiver.\n");
        }
        
        closesocket(client_sock);
        closesocket(receiver_sock);
        printf("\nWaiting for next packet...\n");
    }
    
    closesocket(server_fd);
    WSACleanup();
    return 0;
}