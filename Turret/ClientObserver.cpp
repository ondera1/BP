#include "ClientObserver.h"

void ClientObserver::update(Subject* subject)
{
    if (Client* cl = dynamic_cast<Client*>(subject))
    {
        std::vector<char> com_buffer = cl->getComBuffer();
        this->ch->handle(std::string(com_buffer.begin() , com_buffer.end()));
    }
}