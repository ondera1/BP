#include "Client.h"

Client::Client()
{
    createSocket(CAM_PORT);
    createSocket(COM_PORT);
    createSocket(SET_PORT);

    createServerAddress(CAM_PORT);
    createServerAddress(COM_PORT);
    createServerAddress(SET_PORT);
}

void Client::createSocket(int port)
{
    struct sockaddr_in client_address;
    int clientSocket = -1;

    if((clientSocket = socket(AF_INET , SOCK_DGRAM , 0)) < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    int flags = fcntl(clientSocket, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl");
        exit(EXIT_FAILURE);
    }

    flags |= O_NONBLOCK;
    if (fcntl(clientSocket, F_SETFL, flags) == -1) {
        perror("fcntl");
        exit(EXIT_FAILURE);
    }

    client_address.sin_family = AF_INET;
    client_address.sin_port = htons(port);
    client_address.sin_addr.s_addr = INADDR_ANY;

    if(bind(clientSocket , (struct sockaddr*)&client_address , sizeof(client_address)) < 0)
    {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    this->sockets.push_back(clientSocket);
}

void Client::createServerAddress(int port)
{
    struct sockaddr_in server_address;

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (inet_pton(AF_INET, SERVER_IP, &(server_address.sin_addr)) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    this->server_addresses.push_back(server_address);
}

void* Client::receiveDataStatic(void* context)
{
   std::pair<int , Client*>* args = static_cast<std::pair<int , Client*>*>(context);

    if (!args)
    {
        std::cerr << "Static cast was not sucessfull !" << std::endl;
        pthread_exit(nullptr);
    }

    int addressIndex = args->first;
    Client* client = args->second;

    return client->receiveData(addressIndex);
}

void* Client::receiveData(int addressIndex)
{
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in client_address;
    socklen_t addr_len = sizeof(client_address);

    while (shouldContinue())
    {
        socklen_t addr_len = sizeof(this->server_addresses[addressIndex]);
        
        ssize_t received_bytes = recvfrom(this->sockets[addressIndex], buffer, MAX_BUFFER_SIZE,
                                         0, (struct sockaddr *)&this->server_addresses[addressIndex], &addr_len);

        if (received_bytes < 0)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK) 
            { 
                continue; 
            } else {
                perror("recvfrom");
                break;
            }
        }

        switch(addressIndex)
        {
            case 1:
                this->com_buffer.insert(this->com_buffer.end() , buffer, buffer + received_bytes);
                notify(0);
                this->com_buffer.clear();
            break;

            case 2:
                this->set_buffer = buffer;
                notify(1);
            break;
        }
        memset(buffer , 0, sizeof(buffer));
    }
    pthread_exit(nullptr);
}

size_t Client::sendData(const char* data , int socketIndex) 
{
    size_t bytesSent{0};

    if ((bytesSent = sendto(this->sockets[socketIndex], data, strlen(data), 0, (struct sockaddr*)&this->server_addresses[socketIndex], sizeof(this->server_addresses[socketIndex]))) < 0) 
    {
        perror("sendto");
        exit(EXIT_FAILURE);
    }
    return bytesSent;
}

size_t Client::sendData(std::vector<char> data , int socketIndex) 
{
    size_t bytesSent{0};

    if ((bytesSent = sendto(this->sockets[socketIndex], data.data(), data.size(), 0, (struct sockaddr*)&this->server_addresses[socketIndex], sizeof(this->server_addresses[socketIndex]))) < 0) 
    {
        perror("sendto");
        exit(EXIT_FAILURE);
    }

    return bytesSent;
}

Client::~Client()
{
    this->dismiss();

    for(auto& socket : this->sockets)
    {
        close(socket);
    }
}