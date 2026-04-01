#ifndef CLIENT_OBSERVER_H
#define CLIENT_OBSERVER_H

#include "Observer.h"
#include "CommandHandler.h"
#include "Client.h"

/**
 * @brief Class representing an observer for the Client class.
 * 
 * This class implements the Observer interface and acts as an observer for
 * changes in the Client class. It is responsible for updating the associated
 * CommandHandler with information obtained from the client.
 */
class ClientObserver : public Observer {
public:
    /**
     * @brief Constructs a new ClientObserver object.
     * 
     * @param ch Pointer to the associated CommandHandler.
     */
    ClientObserver(CommandHandler* ch) : ch(ch) {}

    /**
     * @brief Updates the observer with information from the subject.
     * 
     * @param subject Pointer to the subject being observed.
     */
    void update(Subject* subject) override;

private:
    CommandHandler* ch; ///< Pointer to the associated CommandHandler.
};

#endif // CLIENT_OBSERVER_H
