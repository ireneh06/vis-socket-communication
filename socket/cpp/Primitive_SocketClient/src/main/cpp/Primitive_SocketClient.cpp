#include <iostream> // cout, cin
#include <iostream> // cout, cin
#include <sys/socket.h> // socket, bind, listen, accept
#include <netinet/in.h> // IPPROTO_TCP, sockaddr_in,
                        // htons/ntohs, INADDR_ANY
#include <unistd.h> // close
#include <arpa/inet.h> // inet_ntop/inet_atop
#include <string.h> // strlen
#include <semaphore.h> // sem_init
#include <pthread.h>

#define BUFFER_SIZE 1024

using namespace std;

/**
 * @brief starts Primitive_Client
 * @param _argc number of passed argument
 * @param _argv passed arguments
 * @return 0 if termination is normal
 * @return  EXIT_FAILURE if socket creation or IP transformation doesn't work
 */
int main(int _argc, char** _argv) {

	cout << "Starting Primitive_SocketClient ..."  << endl;

	if (_argc != 3) {
		cout << "Usage: Primitive_SocketClient <IP> <port>" << endl;
		exit(EXIT_FAILURE);
	}

	int commSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (commSocket == -1) {
		perror("socket creation failed ... ");
		exit(EXIT_FAILURE);
	}

	sockaddr_in serverAddr = {};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(atoi(_argv[2]));

	// Convert the IP address into network address format.
	int res = inet_pton(AF_INET, _argv[1], &serverAddr.sin_addr); //ip adress
	if (res == -1) {
		perror("inet_pton failed, IP could not be converted");
		exit(EXIT_FAILURE);
	}

	res = connect(commSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
	if (res == -1) {
		perror("connect failed ... ");
	}else {
		cout << "Connected!" << endl;
		char buffer[BUFFER_SIZE];
		int rVal = 0;

		// Continuously read user messages and exchange data with the server.
		while (true) {
			cout << "Type Message: ";
			cin.getline(buffer, BUFFER_SIZE);//read
			string message(buffer);
			if (message.size() == 0) {
				cout << "empty message not allowed ... try again" << endl;
				continue;
			}

			if (message == "quit") {
				break;
			}

			rVal = send(commSocket, message.c_str(), message.size(), 0);
			if (rVal == -1) {
				perror("send failed ... server died :'(");
				break;
			}

			//response from server
			rVal = recv(commSocket, buffer, BUFFER_SIZE, 0);
			if (rVal == -1) {
				perror("Recv failed ...");
				break;
			} else if (rVal == 0) { //rVal == 0
				perror("Server disconnected");
				break;
			}
			string reply(buffer, rVal);
			cout << "Reply from server: " << reply << endl;
		}
	}

	close(commSocket);

	cout << "Shutting down Primitive_SocketClient ..." << endl;
	return 0;
}