#ifndef SERVER_H
#define SERVER_H

#include <iostream>
#include <vector>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>

#include "Subject.h"
#include "Config.h"
#include "Dismissable.h"

#include <sys/time.h>
#include <ctime>
#include "Client.h"


/**
 * @brief The Server class represents a socket server.
 * 
 * This class provides methods for creating and managing network sockets,
 * sending and receiving data, and handling client connections.
 */
class Server : public Subject, public Dismissable {
public:
    /**
     * @brief Constructs a new Server object.
     */
    Server();

    /**
     * @brief Creates a socket for communication on the specified port.
     * 
     * @param port The port number to listen on.
     */
    void createSocket(int port);

    /**
     * @brief Creates a client with the specified IP address.
     * 
     * @param clientIP The IP address of the client to create.
     */
    void createClient(std::string clientIP);

    /**
     * @brief Sends data to a client through the specified socket.
     * 
     * @param data The data to send.
     * @param clientIndex The index of the client.
     * @param socketIndex The index of the socket.
     * @return The number of bytes sent.
     */
    size_t sendData(const char* data, int clientIndex, int socketIndex);

    /**
     * @brief Sends data to a client through the specified socket.
     * 
     * @param data The data to send.
     * @param clientIndex The index of the client.
     * @param socketIndex The index of the socket.
     * @return The number of bytes sent.
     */
    size_t sendData(std::vector<char> data, int clientIndex, int socketIndex);

    /**
     * @brief Receives data from the specified socket.
     * 
     * @param socketIndex The index of the socket to receive data from.
     * @return A pointer to the received data.
     */
    void* receiveData(int socketIndex);

    /**
     * @brief Static function for receiving data from the specified socket.
     * 
     * @param context A pointer to the Server object.
     * @return A pointer to the received data.
     */
    static void* receiveDataStatic(void* context);

    /**
     * @brief Retrieves the camera buffer.
     * 
     * @return A reference to the camera buffer.
     */
    std::vector<char>& getCamBuffer() { return this->cam_buffer; }

    /**
     * @brief Destroys the Server object and releases associated resources.
     */
    ~Server();

private:
    std::vector<int> sockets; ///< Vector of socket file descriptors.
    std::vector<char> cam_buffer; ///< Camera buffer for storing received data.
    std::vector<char> com_buffer; ///< Communication buffer for sending data.
    std::vector<char> set_buffer; ///< Set buffer for receiving settings data.
    std::vector<std::unique_ptr<Client>> clients; ///< Vector of client structures.
};

#endif //SERVER_H
