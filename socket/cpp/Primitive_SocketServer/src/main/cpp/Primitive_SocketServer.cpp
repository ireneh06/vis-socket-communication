#include "../headers/Primitive_SocketServer.h"

/**
 *@brief initializes primitive socket
 * @param _port listening Port of server
 */
Primitive_SocketServer::Primitive_SocketServer(int _port) {
	cout << "Primitive_SocketServer::Primitive_SocketServer()" << endl;
	port = _port;

	passive_socket = socket(AF_INET, SOCK_STREAM, 0);
	if (passive_socket == -1) {
		perror("socket construction failed ...");
		exit(EXIT_FAILURE);
	}

	sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = INADDR_ANY;
	serverAddr.sin_port = htons(port);

	// Bind the socket to the specified port
	int res = bind(passive_socket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
	if (res == -1) {
		perror("bind failed ...");
		exit(EXIT_FAILURE);
	}
	res = listen(passive_socket, 5);
	if (res == -1) {
		perror("listen failed ...");
	}

}

/**
 *@brief Deconstructor: closes passive Socket
 */
Primitive_SocketServer::~Primitive_SocketServer() {
	cout << "Primitive_SocketServer::~Primitive_SocketServer()" << endl;
	close(passive_socket);
}

/**
 * @brief waits for clients and accepts
 */
void Primitive_SocketServer::Accept() {
	cout << "Primitive_SocketServer::Accept()" << endl;
	cout << "Server listening for clients on port " << port << endl;
	bool listening = true;
	while (listening) {
		int commSocket = accept(passive_socket, nullptr, nullptr);
		if (commSocket == -1) {
			perror("accept failed ...");
		}else {
			listening = Communicate(commSocket);
		}
	}
}

/**
 *@brief receives messages and sends echo
 * @param _socket socket to communicate with client
 * @return true if server listens
 * @return  flase if server should shut down
 */
bool Primitive_SocketServer::Communicate(int _socket) {
	cout << "Primitive_SocketServer::Communicate()" << endl;

	sockaddr_in peerAddr = {};
	int peerAddrLen = sizeof(peerAddr);
	getpeername(_socket, (struct sockaddr*)&peerAddr, &peerAddrLen);

	int port = ntohs(peerAddr.sin_port);

	char ipPeer[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &peerAddr.sin_addr, ipPeer, sizeof(ipPeer));

	cout << "Connection established with peer " << ipPeer << " on Port " << port << endl;

	int rVal = 0;
	bool listeningFlag = true;
	char buffer[BUFFER_SIZE]; //aus h.file

	while (true) {
		rVal = recv(_socket, buffer, BUFFER_SIZE, 0);
		if (rVal == -1) {
			perror("Recv failed ...");
			break;
		} else if (rVal == 0) {
			perror("connection closed ...");
			break;
		}
		string msg = string(buffer, rVal);
		cout << "message received: " << msg << endl;

		// Analyzing message
		if (msg == "drop") {
			break;
		}
		if (msg == "shutdown") {
			listeningFlag = false;
			break;
		}

		// Send reply
		string reply = "Echo: " + msg;
		rVal = send(_socket, reply.c_str(), reply.size(), 0);

		if (rVal == -1) {
			perror("send failed ...");
			break;
		}
	} //while true

	//communication ended, close the socket ...
	close(_socket);
	return listeningFlag;
}

/**
 *@brief entry point reads port, starts accepting clients
 * @param _argc number of Arguments
 * @param _argv  Arguments
 * @return 0 if server terminates normally
 * @return EXIT_FAILURE if argument is missing
 */
int main(int _argc, char** _argv) {
	cout << "Starting Primitive_SocketServer ..."  << endl;

	if (_argc != 2) {
		cout << "Usage: ./Primitive_SocketServer <port>"  << endl;
		exit(EXIT_FAILURE);
	}

	int port = atoi(_argv[1]);

	Primitive_SocketServer server(port);
	server.Accept();

	cout << "Shutting down Primitive_SocketServer ..." << endl;
	return 0;
}