#include <iostream> // cout, cin
#include <sys/socket.h> // socket, bind, listen, accept
#include <netinet/in.h> // IPPROTO_TCP, sockaddr_in,
                        // htons/ntohs, INADDR_ANY
#include <unistd.h> // close
#include <arpa/inet.h> // inet_ntop/inet_atop
#include <string.h> // strerror
#include <semaphore.h> // sem_init
#include <pthread.h>

#define BUFFER_SIZE 1024

using namespace std;

/**
 * @brief starts TCP socket and waits for client
 * @param _argc number of command line arguments
 * @param _argv command line arguments
 * @return 0 if program ends normal
 * @EXIT_FAILURE if socket creation or binding fails
 */
int main(int _argc, char** _argv) {
	cout << "Starting Demo_SocketServer ..."  << endl;

	if (_argc != 2) {
		cout << "Usage: ./Demo_SocketServer <port>"  << endl;
		exit(EXIT_FAILURE);
	}

	int port = atoi(_argv[1]);

	int passiveSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (passiveSocket == -1) {
		perror("socket construction failed ...");
		exit(EXIT_FAILURE);
	}

	sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	serverAddr.sin_port = htons(port);

	// Bind the socket to the specified port.
	int res = bind(passiveSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
	if (res == -1) {
		perror("bind failed ...");
		exit(EXIT_FAILURE);
	}
	res = listen(passiveSocket, 5);
	if (res == -1) {
		perror("listen failed ...");
	}

	cout << "Server listening for clients on port " << port << endl;
	// Wait for a client and accept its connection.
	int commSocket = accept(passiveSocket, nullptr, nullptr);
	if (commSocket == -1) {
		perror("accept failed ...");
	}else {
		sockaddr_in peerAddr;
		int peerAddrLen = sizeof(peerAddr);
		getpeername(commSocket, (struct sockaddr*)&peerAddr, &peerAddrLen);

		int port = ntohs(peerAddr.sin_port);

		// Convert the client's IP address into a readable string.
		char ipPeer[INET_ADDRSTRLEN];
		inet_ntop(AF_INET, &peerAddr.sin_addr, ipPeer, sizeof(ipPeer));

		cout << "Client connected with peer " << ipPeer << " on Port " << port << endl;
	}

	cout << "Stopping Demo_SocketServer ..."  << endl;
    return 0;
}