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
#include <string.h> /* for memset() */

#define ECHOMAX 255
#define PORT 48000

void ClearWinSock() {
    #if defined WIN32
        WSACleanup();
    #endif
}

void press_enter_to_continue() {
    printf("Press Enter to continue...");
     // Clears the input buffer up to the newline
    (void)getchar();           // Waits for the actual Enter key press
}

void ErrorHandler(char *errorMessage) {
	puts(errorMessage);
	press_enter_to_continue();
	ClearWinSock();
}

int main () {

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
	struct sockaddr_in fromAddr;
	unsigned int fromSize = sizeof(fromAddr);
	char echoString [ECHOMAX];
	char echoBuffer [ECHOMAX];
	int echoStringLen;
	int respStringLen;


	sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (sock < 0){
        ErrorHandler("Socket Creation Failed\n");
        return -1;
    }
    printf("Socket Creation Success UDP\n");

	char serverName[100];
	int port;

	printf("Please enter the name of host server you want to connect to\n[default:127.0.0.1, localhost]:");
	scanf("%99s", serverName);
	printf("Enter server port (enter 0 for default)\n[default: 48000]:");
	scanf("%d", &port);
	getchar();

	if ((strlen(serverName) == 0) || (strcmp(serverName, "localhost") == 0)){
		strcpy(serverName, "127.0.0.1");
	}
	if (port == 0){
		port = PORT;
	}

	struct hostent *host;
	host = gethostbyname(serverName);



	memset(&echoServAddr, 0, sizeof(echoServAddr));
	echoServAddr.sin_family = AF_INET;
	echoServAddr.sin_port = htons(port);
	echoServAddr.sin_addr.s_addr = inet_addr(serverName);

	printf("\n\nA connection to server [%s]: %s on port: %d will be attempted.\n",serverName, inet_ntoa(echoServAddr.sin_addr), ntohs(echoServAddr.sin_port));
    printf ("want to continue? \t (press 1 to continue o 0 to exit execution)\n");
    int input = 0;
    fflush(stdout);
	scanf("%d", &input);
	// Clear input buffer
	// **********************************************

	int c;
    while ((c = getchar()) != '\n' && c != EOF); 
    // **********************************************
    if (input == 0){
        closesocket(sock);
        ClearWinSock();
        return 0;
    }
	

	char hi[] = "Hello!";
	if (sendto(sock, hi, strlen(hi), 0, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr)) != strlen(hi)){
		ErrorHandler("sendto() sent different number of bytes than expected");
		return -1;
	}
		

	memset(echoBuffer, 0, ECHOMAX);
	respStringLen = recvfrom(sock, echoBuffer, ECHOMAX, 0, (struct sockaddr *) &fromAddr, &fromSize);

	echoBuffer[respStringLen] = '\0';
	puts(echoBuffer);
	
	
	

	if (fgets(echoString, ECHOMAX, stdin) != NULL) {
        // fgets includes the trailing newline character, so you often need to remove it
        // Find the newline character
        size_t len = strlen(echoString);
        if (len > 0 && echoString[len - 1] == '\n') {
            echoString[len - 1] = '\0'; // Replace newline with null terminator
        }
        
        // Now you can safely use inputString
        printf("You entered: %s\n", echoString);
    } else {
        // Handle error or EOF
    }
    echoStringLen = strlen(echoString);


	// INVIO DELLA STRINGA ECHO AL SERVER
	if (sendto(sock, echoString, echoStringLen, 0, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr)) != echoStringLen){
		ErrorHandler("sendto() sent different number of bytes than expected");
		return -1;
	}

	// RITORNO DELLA STRINGA ECHO
	memset(echoBuffer, 0, ECHOMAX);
	fromSize = sizeof(fromAddr);
	respStringLen = recvfrom(sock, echoBuffer, ECHOMAX, 0, (struct sockaddr *) &fromAddr, &fromSize);
	if (respStringLen != echoStringLen){
		ErrorHandler("recieved different string size");
	}

	

	if (echoServAddr.sin_addr.s_addr != fromAddr.sin_addr.s_addr){
		fprintf(stderr, "Error: received a packet from unknown source.\n");
		return -1;
	}
	echoBuffer[respStringLen] = '\0';
	
	printf("Received: %s\n", echoBuffer);
	press_enter_to_continue();
	closesocket(sock);
	ClearWinSock();
	return -1;
}
