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

#define PROTOPORT 27015 // default protocol port number
#define MY_IP "127.0.0.1" // localhost
#define QLEN 6 // size of request queue

void ClearWinSock() {
	#if defined WIN32
		WSACleanup();
	#endif
}
void press_enter_to_continue() {
    printf("Press Enter to continue...");
    while (getchar() != '\n'); 
    (void)getchar();           // Waits for the actual Enter key press
}
void ErrorHandler(char *errorMessage) {
	puts(errorMessage);
	press_enter_to_continue();
}

int main () {
	#if defined WIN32
		WSADATA wsaData;
		if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
			ErrorHandler("WSAStartup failed\n");
			return -1;
		}
		puts("WinSock started successfully!\n");
	#endif

	int WelcomeSocket;
	WelcomeSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (WelcomeSocket < 0){
		ErrorHandler("Socket Creation Failed\n");
		return -1;
	}puts("Sock started successfully!\n");


	struct sockaddr_in sad;
	memset(&sad, 0, sizeof(sad));
	sad.sin_family = AF_INET;
	sad.sin_addr.s_addr = inet_addr(MY_IP);      // IP del server
	sad.sin_port = htons (PROTOPORT);            //Server port


	if (bind (WelcomeSocket, (struct sockaddr*) &sad, sizeof(sad)) < 0){
		ErrorHandler("bind() failed\n");
		return -1;
	}
	puts("bind() success\n");


	//SETTAGGIO SOCKET ALL'ASCOLTO
	if(listen(WelcomeSocket, QLEN) < 0){
		ErrorHandler("listen() failed.\n");
		return -1;
	}
	puts("Server listening...\n");

	struct sockaddr_in cad;
	int clientSocket;
	unsigned clientLen;
	fflush (stdout);

	while (1){
		puts("----------------------------------------------------\n");
		puts("\nWaiting for a connection...\n");

		clientLen = sizeof (cad);
		if ((clientSocket = accept (WelcomeSocket, (struct sockaddr*) &cad, &clientLen)) < 0){
			puts("accept() failed. Retrying...\n");
			continue;
		}
		printf("Connection from Client: [%s]\n", inet_ntoa(cad.sin_addr));
		fflush(stdout);

		//***QUI INIZIA LA GESTIONE DEL CLIENT***
		char buffer[512];
		memset(buffer, 0, sizeof(buffer));

		int bytesReceived = recv (clientSocket, buffer, sizeof(buffer) -1, 0);
		if (bytesReceived < 0) {
			puts("recv() failed\n");
		}
		else if (bytesReceived == 0) {
			puts("Client disconnected\n");
		}
		buffer[bytesReceived] = '\0'; // Null-terminate the received string

		printf("\nRecived from Client: [%s] \n[%d]bytes: %s\n",inet_ntoa(cad.sin_addr), bytesReceived, buffer);
		fflush(stdout);

		memset(buffer, 0, sizeof(buffer));

		send (clientSocket, "You are connected to the server.\nWelcome!\nPlease send string toConvert\n", 70, 0);
		fflush(stdout);
		memset(buffer, 0, sizeof(buffer));
		bytesReceived = recv (clientSocket, buffer, sizeof(buffer) -1, 0);
		if (bytesReceived < 0) {
			puts("recv() failed\n");
		}
		else if (bytesReceived == 0) {
			puts("Client disconnected\n");
		}
		buffer[bytesReceived] = '\0'; // Null-terminate the received string

		printf("\nRecived From client:[%s] ||| [%d]bytes  \t--->\n", inet_ntoa(cad.sin_addr), bytesReceived);
		puts(buffer);
		fflush(stdout);

		for (int i = 0; i < bytesReceived; i++) {
			if (i == 0){
				printf("\nConverting...\n");
			}
			if (buffer[i] == 'a' || buffer[i] == 'e' || buffer[i] == 'i' || buffer[i] == 'o' || buffer[i] == 'u' ||
				buffer[i] == 'A' || buffer[i] == 'E' || buffer[i] == 'I' || buffer[i] == 'O' || buffer[i] == 'U') {
				buffer[i] = ' ';
			}
		}

		send (clientSocket, buffer, strlen(buffer), 0);
		printf("\nResponse Sent.\n");

		printf("\n\nCONNECTION CLOSED\n");

	}
	
	closesocket(WelcomeSocket);
	ClearWinSock();
	return 0;
}	