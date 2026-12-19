#include "../headers/Environment_SocketServer.h"

#include <chrono>
#include <random>
#include <sstream>

/**
 *
 * @param _port
 */
Environment_SocketServer::Environment_SocketServer(int _port) {
	cout << "Environment_SocketServer::Environment_SocketServer()" << endl;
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
	int res = bind(passive_socket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
	if (res == -1) {
		perror("bind failed ...");
		exit(EXIT_FAILURE);
	}
	res = listen(passive_socket, 5);
	if (res == -1) {
		perror("listen failed ...");
		exit(EXIT_FAILURE);
	}

}

Environment_SocketServer::~Environment_SocketServer() {
	cout << "Environment_SocketServer::~Environment_SocketServer()" << endl;
	close(passive_socket);
}

/**
 *
 */
void Environment_SocketServer::Accept() {
	cout << "Environment_SocketServer::Accept()" << endl;
	cout << "Server listening for clients on port " << port << endl;

	while (serverRunning) {
		int commSocket = accept(passive_socket, nullptr, nullptr); //nullptr 0, NUL
		if (commSocket == -1) {
			if (!serverRunning) {
				break;
			}
			perror("accept failed ...");
			continue;
		}
		// Start a new thread for the client
		thread clientThread(
			&Environment_SocketServer::Communicate,
			this,
			commSocket
		);

		clientThread.detach();
	}
}

void Environment_SocketServer::Communicate(int _socket) {
	cout << "Environment_SocketServer::Communicate()" << endl;

	sockaddr_in peerAddr;
	int peerAddrLen = sizeof(peerAddr);
	getpeername(_socket, (struct sockaddr*)&peerAddr, &peerAddrLen);

	int port = ntohs(peerAddr.sin_port);

	char ipPeer[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &peerAddr.sin_addr, ipPeer, sizeof(ipPeer));

	cout << "Connection established with peer " << ipPeer << " on Port " << port << endl;

	int rVal = 0;
	char buffer[BUFFER_SIZE];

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

		//analyze message
		if (msg == "drop") {
			break;
		} else if (msg == "shutdown") {
			serverRunning = false;
			shutdown(passive_socket, SHUT_RDWR);
			break;
		}

		// send reply
		string reply = HandleRequest(msg);
		cout << "sending reply: " << reply << endl;
		rVal = send(_socket, reply.c_str(), reply.size(), 0);

		if (rVal == -1) {  //client weg
			perror("send failed ...");
			break;
		}
	}
	//communication ended, close the socket ...
	close(_socket);
}

string Environment_SocketServer::HandleRequest(
	const string& request) {

	if (request == "reqEnvDataTypes()#") {
		return GetSensorTypes();
	}

	if (request == "reqAll()#") {
		return GetAllSensorData();
	}

	const string prefix = "reqEnvData(";

	if (request.rfind(prefix, 0) == 0 &&
		request.size() > prefix.size() + 1 &&
		request.substr(request.size() - 2) == ")#") {

		string datatype = request.substr(
			prefix.size(),
			request.size() - prefix.size() - 2
		);

		return GetSensorData(datatype);
		}

	return "Unknown command#";
}

/**
 *
 * @return
 */
string Environment_SocketServer::GetSensorTypes() {
	return "light;noise;air#";
}

string Environment_SocketServer::GetSensorData(
	const string& datatype) {

	stringstream response;

	response << GetTimestamp() << "|";

	if (datatype == "light") {
		response << GenerateValue(0, 10000); //lux
	}
	else if (datatype == "noise") {
		response << GenerateValue(20, 110); //dB
	}
	else if (datatype == "air") {
		response << GenerateValue(400, 2000) << ";" //ppm (c02- concentration)
				 << GenerateValue(20, 90) << ";" //Humidity %
				 << GenerateValue(-5, 40); //Temperature °C
	}
	else {
		return "Unknown sensor#";
	}

	response << "#";

	return response.str();
}

string Environment_SocketServer::GetAllSensorData() {
	stringstream response;

	response << GetTimestamp() << "|";

	response << "light;" << GenerateValue(0, 10000) << "|";

	response << "noise;" << GenerateValue(20, 110) << "|";

	response << "air;"
			 << GenerateValue(400, 2000) << ";"
			 << GenerateValue(20, 90) << ";"
			 << GenerateValue(-5, 40);

	response << "#";

	return response.str();
}

int Environment_SocketServer::GenerateValue(int min, int max) {
	
	thread_local mt19937 generator(random_device{}());

	uniform_int_distribution<int> distribution(min, max);

	return distribution(generator);
}

long long Environment_SocketServer::GetTimestamp() {
	auto now = chrono::system_clock::now();

	return chrono::duration_cast<chrono::seconds>(
		now.time_since_epoch()
	).count();
}


int main(int _argc, char** _argv) {
	cout << "Starting Environment_SocketServer ..."  << endl;

	if (_argc != 2) {
		cout << "Usage: ./Environment_SocketServer <port>"  << endl;
		exit(EXIT_FAILURE);
	}

	int port = atoi(_argv[1]);


	Environment_SocketServer server(port);
	server.Accept();

	cout << "Shutting down Environment_SocketServer ..." << endl;
	return 0;
}

