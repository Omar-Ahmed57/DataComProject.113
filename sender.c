// sender.c - كود المرسل (تحديث القائمة: عشوائي - خطأ - صح)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib,"ws2_32.lib") 
#define SERVER_PORT 8080   
#define BUFFER_SIZE 1024   

void setup_window() {
    system("title SENDER - Client 1"); 
    system("mode con: cols=60 lines=25"); 
    system("color 0A"); 
}

// --- دوال التشفير ---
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
    SOCKET sock;
    struct sockaddr_in serv_addr;
    char message[256], packet[BUFFER_SIZE], control_info[64], method_name[20];
    int choice;

    WSAStartup(MAKEWORD(2,2), &wsa);

    while(1) {
        system("cls"); 
        printf("\n=== SENDER DASHBOARD ===\n");
        printf("[1] Send New Message\n[2] Exit\n>> ");
        
        int action; scanf("%d", &action); getchar();
        if (action == 2) break; 

        printf("Enter Text: ");
        fgets(message, 256, stdin);
        message[strcspn(message, "\n")] = 0; 

        // --- الترتيب الجديد حسب طلبك ---
        printf("\nChoose Protection Method:\n");
        printf(" 1. Parity    (Random Mode    - 50/50)\n");     // الأول: عشوائي
        printf(" 2. CRC-16    (Always Error   - Corrupted)\n"); // الثاني: ديما غلط
        printf(" 3. Checksum  (Always Correct - Safe)\n");     // الأخير: ديما صح
        printf(">> Choice: ");
        scanf("%d", &choice);

        sock = socket(AF_INET, SOCK_STREAM, 0);
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); 
        serv_addr.sin_port = htons(SERVER_PORT); 

        if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            printf("\n[!] Connection Failed! Is Server Open?\n");
            Sleep(2000); continue; 
        }

        if (choice == 1) {
            strcpy(method_name, "Parity");
            sprintf(control_info, "%d", calculate_parity(message));
        } else if (choice == 2) {
            strcpy(method_name, "CRC16");
            sprintf(control_info, "%X", calculate_crc16(message));
        } else {
            strcpy(method_name, "Checksum");
            sprintf(control_info, "%d", calculate_checksum(message));
        }

        sprintf(packet, "%s|%s|%s", message, method_name, control_info);
        
        send(sock, packet, strlen(packet), 0);
        
        printf("\n[>>] Packet Sent: %s\n", packet);
        Sleep(1500); 
        closesocket(sock); 
    }
    
    WSACleanup(); 
    return 0;
}