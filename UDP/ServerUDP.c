/*
 * ServerUDP.c
 *
 * Created on: 27 nov 2025
 * Author: vince
 */

#if defined WIN32
    #include <winsock2.h>
#else
#define closesocket close
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netdb.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define ECHOMAX 255
#define PORT 48000
#define MYIP "127.0.0.1"

void ClearWinSock() {
    #if defined WIN32
        WSACleanup();
    #endif
}

void press_enter_to_continue() {
    printf("Press Enter to continue...");
    while (getchar() != '\n'); // Clears the input buffer up to the newline
    (void)getchar();           // Waits for the actual Enter key press
}


void ErrorHandler(char *errorMessage) {
    puts( errorMessage); // Added format specifier
    // In a production server, you would not typically pause the system.
    press_enter_to_continue();
    ClearWinSock();
}

int main (void){
    #if defined WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
            ErrorHandler("WSAStartup failed\n");
            return EXIT_FAILURE;
        }
        puts("WinSock started successfully!\n");
    #endif

    int sock;
    struct sockaddr_in echoServAddr;
    struct sockaddr_in echoClientAddr;

    unsigned int clientAddrLen;
    char echoBuffer[ECHOMAX];
    int recvMsgSize;

    sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock < 0){
        ErrorHandler("Socket Creation Failed\n");
        return EXIT_FAILURE;
    }
    puts("Socket Creation Success [UDP]\n");

    memset(&echoServAddr, 0, sizeof(echoServAddr));
    echoServAddr.sin_family = AF_INET;
    echoServAddr.sin_port = htons(PORT);
    echoServAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if((bind(sock, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr))) < 0){
        ErrorHandler("error binding\n");
        closesocket(sock);
        return EXIT_FAILURE;
    }
    puts("binding succesful\n");
    

    while(1){
        printf("\nWaiting for client connection...\n\n\n");
        clientAddrLen = sizeof(echoClientAddr);
        recvMsgSize = recvfrom(sock, echoBuffer, ECHOMAX - 1, 0, (struct sockaddr*) &echoClientAddr, &clientAddrLen);
        echoBuffer[recvMsgSize] = '\0';

        //Ciclo salta/continua se messaggio msg<=0
        if (recvMsgSize <= 0){
            continue;
        }

        struct hostent *remHost;
        remHost = gethostbyaddr((char *)&echoClientAddr.sin_addr, 4, AF_INET);

        char *cName;
        if (remHost != NULL) {
            cName = remHost->h_name; //
        } else {
            cName = "resolution failed [Unknown]";
        }


        printf("-----------------------------------------------------------------------\n");
        printf("Received from client [%s]: %s on port: %d\n----> %s\n", cName, inet_ntoa(echoClientAddr.sin_addr), ntohs(echoClientAddr.sin_port), echoBuffer);
        printf("-----------------------------------------------------------------------\n\n");


        memset(echoBuffer, 0, sizeof(echoBuffer));
        char respStr[] = "You are connected to the server.\nWelcome!\nPlease send string toConvert\n";
        int sizeResp = strlen(respStr);
        if (sendto(sock, respStr, sizeResp, 0, (struct sockaddr *) &echoClientAddr, clientAddrLen) != sizeResp){
            ErrorHandler("sendto() sent different number of bytes than expected");
        }


        memset(echoBuffer, 0, sizeof(echoBuffer));
        recvMsgSize = recvfrom(sock, echoBuffer, ECHOMAX - 1, 0, (struct sockaddr*) &echoClientAddr, &clientAddrLen);
        echoBuffer[recvMsgSize] = '\0';
        printf("-----------------------------------------------------------------------\n");
        printf("Received from client[%s]: %s on port: %d\n----> %s\n", cName, inet_ntoa(echoClientAddr.sin_addr), ntohs(echoClientAddr.sin_port), echoBuffer);
        for (int i = 0; i < recvMsgSize; i++) {
            if (i == 0){
				printf("\nConverting...\n");
			}
			if (echoBuffer[i] == 'a' || echoBuffer[i] == 'e' || echoBuffer[i] == 'i' || echoBuffer[i] == 'o' || echoBuffer[i] == 'u' ||
				echoBuffer[i] == 'A' || echoBuffer[i] == 'E' || echoBuffer[i] == 'I' || echoBuffer[i] == 'O' || echoBuffer[i] == 'U') {
				echoBuffer[i] = ' ';
			}
		}
        printf("-----------------------------------------------------------------------\n\n");
        if (sendto(sock, echoBuffer, recvMsgSize, 0, (struct sockaddr *) &echoClientAddr, clientAddrLen) != recvMsgSize){
            ErrorHandler("sendto() sent different number of bytes than expected");
        }
        printf("-----------------------------------------------------------------------\n");
        printf("Response sent to[%s] %s on port:%d ----> %s\n", cName, inet_ntoa(echoClientAddr.sin_addr), ntohs(echoClientAddr.sin_port), echoBuffer);
        printf("-----------------------------------------------------------------------\n\n");   
    }

    
    



    // *** BEST PRACTICE: Add a closesocket call outside the loop, though it's unreachable here ***
    closesocket(sock);
    ClearWinSock();
    return 0;
}
