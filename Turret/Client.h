#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <vector>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#include "Subject.h"
#include "Dismissable.h"
#include "Config.h"

/**
 * @brief Class representing a client for sending and receiving data over sockets.
 * 
 * This class inherits from Subject and Dismissable classes.
 */
class Client : public Subject, public Dismissable {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Client object.
     */
    Client();

    void createSocket(int port);

    /**
     * @brief Creates server addresses based on the given port.
     * 
     * @param port Port number for the server.
     */
    void createServerAddress(int port);

    // METHODS
    /**
     * @brief Sends data over a socket to the specified socket index.
     * 
     * @param data Pointer to the data to be sent.
     * @param socketIndex Index of the socket to which data is to be sent.
     * @return The number of bytes sent.
     */
    size_t sendData(const char* data, int socketIndex);

    /**
     * @brief Sends data over a socket to the specified socket index.
     * 
     * @param data Vector containing the data to be sent.
     * @param socketIndex Index of the socket to which data is to be sent.
     * @return The number of bytes sent.
     */
    size_t sendData(std::vector<char> data, int socketIndex);

    /**
     * @brief Receives data from the specified address index.
     * 
     * @param addressIndex Index of the address from which data is to be received.
     * @return A pointer to the received data.
     */
    void* receiveData(int addressIndex);

    /**
     * @brief Static method for receiving data (to be used with threads).
     * 
     * @param context A pointer to the Client object.
     * @return A pointer to void.
     */
    static void* receiveDataStatic(void* context);

    // DESTRUCTOR
    /**
     * @brief Destroys the Client object and closes the client socket.
     */
    ~Client();

    // GETTERS
    std::vector<char> getComBuffer() { return this->com_buffer; }
    std::string getSetBuffer() { return this->set_buffer; }

private:
    std::vector<int> sockets; ///< Socket descriptors for the client.
    std::vector<char> com_buffer; ///< Buffer for communication data.
    std::string set_buffer; ///< Variable for communication data.
    std::vector<struct sockaddr_in> server_addresses; ///< Vector of server addresses.
};

#endif // CLIENT_H
