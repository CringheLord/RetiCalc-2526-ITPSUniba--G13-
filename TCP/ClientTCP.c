#if defined WIN32
#include <winsock2.h>
#else 
#define closesocket close
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFERSIZE 512
#define PROTOPORT 5193 // Numero di porta di default
#define SERVER_IP "127.0.0.1" // Indirizzo IP del server localhost
#define SERVER_PORT 27015 // Porta del server

void ClearWinSock() {
	#if defined WIN32
		WSACleanup();
	#endif
}
void press_enter_to_continue() {
    printf("Press Enter to continue...");
     
    (void)getchar();           // Waits for the actual Enter key press
}
void ErrorHandler(char *errorMessage) {
	puts(errorMessage);
	press_enter_to_continue();
}

int main (){
    #if defined WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            ErrorHandler("WSAStartup failed\n");
            return -1;
        }
        puts("WinSock started successfully!\n");
    #endif

    int ClientSocket;
    ClientSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (ClientSocket < 0){
        ErrorHandler("Socket Creation Failed\n");
        return -1;
    }
    puts("Sock started successfully!\n");


    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = inet_addr(SERVER_IP);      // IP del server
    sad.sin_port = htons (SERVER_PORT);            //Server port

    printf("A connection to server: %s on port: %d will be attempted.\n", inet_ntoa(sad.sin_addr), ntohs(sad.sin_port));
    printf ("want to continue? \t (press 1 to continue o 0 to exit execution)\n");
    int input = 0;
    fflush(stdout);
    scanf("%d", &input);

    // *** FIX: Clear the input buffer after scanf ***
    // Consume the leftover newline character from the scanf input
    int c;
    while ((c = getchar()) != '\n' && c != EOF); 
    // **********************************************
    if (input == 0){
        closesocket(ClientSocket);
        ClearWinSock();
        return 0;
    }

    // CONNESSIONE AL SERVER
    if (connect(ClientSocket, (struct sockaddr*) &sad, sizeof(sad)) < 0) {
        closesocket(ClientSocket);
        ErrorHandler("failed to connect");
        return -1;
    }


    if (send(ClientSocket, "Hello_Server!!!", strlen("Hello_Server!!!"), 0) != strlen("Hello_Server!!!")){
        closesocket(ClientSocket);
        ErrorHandler("send() sent a different number of bytes than expected");
        return -1;
    }

    char buffer[BUFFERSIZE];
    int bytesReceived = recv(ClientSocket, buffer, BUFFERSIZE - 1, 0);
    if (bytesReceived < 0){
        closesocket(ClientSocket);
        ErrorHandler("recv() failed");
        return -1;
    }
    buffer[bytesReceived] = '\0'; // Null-terminate the received string
    
    printf("--------------\nData received from server:\n %s\n----------\n", buffer);
    fflush(stdout);
    
    char inputString[50] = "";
    printf("Which string do you want to convert? (spaces allowed)\n");

// Use fgets to read up to MAX_SIZE characters from stdin, storing them in inputString
    if (fgets(inputString, 50, stdin) != NULL) {
        // fgets includes the trailing newline character, so you often need to remove it
        // Find the newline character
        size_t len = strlen(inputString);
        if (len > 0 && inputString[len - 1] == '\n') {
            inputString[len - 1] = '\0'; // Replace newline with null terminator
        }
        
        // Now you can safely use inputString
        printf("You entered: %s\n", inputString);
    } else {
        // Handle error or EOF
    }
    size_t stringLen = strlen(inputString);

    // INVIARE DATI AL SERVER
    if (send(ClientSocket, inputString, stringLen, 0) != stringLen) {
        printf("send() sent a different number of bytes than expected");
    }
    
    memset(buffer, 0, sizeof(buffer));
    bytesReceived = recv(ClientSocket, buffer, BUFFERSIZE - 1, 0);
    printf("\n------------\nData received from server:\n");
    puts(buffer);
    printf("\n---------------\n");
    fflush(stdout);

    press_enter_to_continue();

    closesocket(ClientSocket);
    ClearWinSock();
    return 0;
}



