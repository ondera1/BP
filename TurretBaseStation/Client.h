#ifndef BASESTATION_CLIENT_H
#define BASESTATION_CLIENT_H

#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <cerrno>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>

#include "Subject.h"
#include "Dismissable.h"
#include "Config.h"

/**
 * @brief Client pro BaseStation (UDP).
 */
class Client : public Subject, public Dismissable {
public:
    Client();

    void createSocket(int port);
    void createAddress(int port); // vektoru "addresses"

    size_t sendData(const char* data, int socketIndex);
    size_t sendData(std::vector<char> data, int socketIndex);

    void* receiveData(int addressIndex);
    static void* receiveDataStatic(void* context);

    ~Client();

    std::vector<char> getComBuffer() const { return this->com_buffer; }
    std::string getSetBuffer() const { return this->set_buffer; }

    // DŮLEŽITÉ: Server.cpp podle logu očekává "addresses"
    std::vector<struct sockaddr_in> addresses;

private:
    std::vector<int> sockets;
    std::vector<char> com_buffer;
    std::string set_buffer;
};

#endif // BASESTATION_CLIENT_H