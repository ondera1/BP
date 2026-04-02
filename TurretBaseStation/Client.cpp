#include "Client.h"

Client::Client()
{
    createSocket(SERVER_CAM_PORT);
    createSocket(SERVER_COM_PORT);
    createSocket(SERVER_SET_PORT);

    createAddress(SERVER_CAM_PORT);
    createAddress(SERVER_COM_PORT);
    createAddress(SERVER_SET_PORT);
}

void Client::createSocket(int port)
{
    struct sockaddr_in client_address{};
    int clientSocket = -1;

    if ((clientSocket = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    int flags = fcntl(clientSocket, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl(F_GETFL)");
        exit(EXIT_FAILURE);
    }

    flags |= O_NONBLOCK;
    if (fcntl(clientSocket, F_SETFL, flags) == -1) {
        perror("fcntl(F_SETFL)");
        exit(EXIT_FAILURE);
    }

    client_address.sin_family = AF_INET;
    client_address.sin_port = htons(port);
    client_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(clientSocket, (struct sockaddr*)&client_address, sizeof(client_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    this->sockets.push_back(clientSocket);
}

void Client::createAddress(int port)
{
    struct sockaddr_in addr{};
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, TURRET_1_IP, &(addr.sin_addr)) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    this->addresses.push_back(addr);
}

void* Client::receiveDataStatic(void* context)
{
    auto* args = static_cast<std::pair<int, Client*>*>(context);
    if (!args) {
        std::cerr << "Static cast failed in receiveDataStatic" << std::endl;
        pthread_exit(nullptr);
    }

    int addressIndex = args->first;
    Client* client = args->second;
    return client->receiveData(addressIndex);
}

void* Client::receiveData(int addressIndex)
{
    char buffer[MAX_BUFFER_SIZE]{};
    socklen_t addr_len = sizeof(this->addresses[addressIndex]);

    while (shouldContinue()) {
        ssize_t received_bytes = recvfrom(
            this->sockets[addressIndex],
            buffer,
            MAX_BUFFER_SIZE,
            0,
            (struct sockaddr*)&this->addresses[addressIndex],
            &addr_len
        );

        if (received_bytes < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                continue;
            }
            perror("recvfrom");
            break;
        }

        switch (addressIndex) {
            case 1:
                this->com_buffer.insert(this->com_buffer.end(), buffer, buffer + received_bytes);
                notify(0);
                this->com_buffer.clear();
                break;
            case 2:
                this->set_buffer.assign(buffer, buffer + received_bytes);
                notify(1);
                break;
            default:
                break;
        }

        memset(buffer, 0, sizeof(buffer));
    }

    pthread_exit(nullptr);
}

size_t Client::sendData(const char* data, int socketIndex)
{
    ssize_t bytesSent = sendto(
        this->sockets[socketIndex],
        data,
        strlen(data),
        0,
        (struct sockaddr*)&this->addresses[socketIndex],
        sizeof(this->addresses[socketIndex])
    );

    if (bytesSent < 0) {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    return static_cast<size_t>(bytesSent);
}

size_t Client::sendData(std::vector<char> data, int socketIndex)
{
    ssize_t bytesSent = sendto(
        this->sockets[socketIndex],
        data.data(),
        data.size(),
        0,
        (struct sockaddr*)&this->addresses[socketIndex],
        sizeof(this->addresses[socketIndex])
    );

    if (bytesSent < 0) {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    return static_cast<size_t>(bytesSent);
}

Client::~Client()
{
    this->dismiss();
    for (auto& s : this->sockets) {
        close(s);
    }
}