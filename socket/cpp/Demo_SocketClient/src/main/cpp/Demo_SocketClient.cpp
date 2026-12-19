#include <iostream> // cout, cin
#include <sys/socket.h> // socket, bind, listen, accept
#include <netinet/in.h> // IPPROTO_TCP, sockaddr_in,
						// htons/ntohs, INADDR_ANY
#include <unistd.h> // close socket
#include <arpa/inet.h> // inet_ntop/inet_atop, converting ip
#include <string.h> // strerror

#define BUFFER_SIZE 1024

//allows usage of functions without st:: prefix
using namespace std;

/**
 * @brief creates server and connects to a certain server
 * @param _argc length of Arguments
 * @param _argv Arguments (IP address & port)
 * @return 0 no error -> successful
 * @return EXIT_FAILURE if socket creation or IP conversion fails
 */
int main(int _argc, char** _argv) {
	cout << "Starting Demo_SocketClient ..."  << endl;

	if (_argc != 3) { //checks if IP address and ports are given
		cout << "Usage: Demo_SocketClient <IP> <port>" << endl;
		exit(EXIT_FAILURE);
	}

	int commSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (commSocket == -1) {
		perror("socket creation failed ... ");
		exit(EXIT_FAILURE);
	}

	sockaddr_in serverAddr = {};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(atoi(_argv[2])); //port
	int res = inet_pton(AF_INET, _argv[1], &serverAddr.sin_addr); //ip adress conversion
	if (res == -1) {
		perror("inet_pton failed, IP could not be converted");
		exit(EXIT_FAILURE);
	}

	res = connect(commSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
	if (res == -1) {
		perror("connect failed ... ");
	}else {
		cout << "Connected!" << endl;
	}

	close(commSocket);

	cout << "Stopping Demo_SocketClient ..."  << endl;

	return 0;
}