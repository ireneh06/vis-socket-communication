#pragma once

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
 * @brief implements a simple TCP socket
 */
class Primitive_SocketServer {
public:
    /**
     * @brief Creates and initializes the server
     * @param _port Port number on which the server listens
     */
    Primitive_SocketServer(int _port);
    /**
     * @brief Closes the server socket and releases resources
     */
    ~Primitive_SocketServer();
    /**
     * @brief waits for clients and starts communicating
     */
    void Accept();
private:
    int passive_socket;
    int port;
    /**
     * @brief Handles communication with a connected client
     * @param _socket Socket descriptor of the connected client
     * @return True if the server should continue accepting clients,
     *         false otherwise
     */
    bool Communicate(int _socket);
};