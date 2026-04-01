#include "ClientObserverSH.h"

void ClientObserverSH::update(Subject* subject)
{
    if (Client* cl = dynamic_cast<Client*>(subject))
    {
        this->sh->set(cl->getSetBuffer());
    }
}