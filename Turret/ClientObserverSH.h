#ifndef CLIENT_OBSERVER_SH_H
#define CLIENT_OBSERVER_SH_H

#include "Observer.h"
#include "SettingHandler.h"
#include "Client.h"

/**
 * @brief Observer for managing client settings through SettingHandler.
 * 
 * This class acts as an observer to update settings.
 */
class ClientObserverSH : public Observer {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new ClientObserverSH object.
     * 
     * @param sh A pointer to the SettingHandler object.
     */
    ClientObserverSH(SettingHandler* sh) : sh(sh) {};

    //  METHODS
    /**
     * @brief Updates client settings.
     * 
     * This method is called when the subject notifies observers of a change.
     * It updates passes the recieved buffer to SettingsHandler.
     * 
     * @param subject A pointer to the Subject object.
     */
    void update(Subject* subject) override;

private:
    SettingHandler* sh; ///< Pointer to the SettingHandler object.
};

#endif //CLIENT_OBSERVER_SH_H
