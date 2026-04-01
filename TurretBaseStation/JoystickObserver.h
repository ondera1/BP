#ifndef JOYSTICK_OBSERVER_H
#define JOYSTICK_OBSERVER_H

#include <iostream>
#include <linux/joystick.h>
#include <utility>
#include <string>
#include <cmath>

#include "Joystick.h"
#include "Observer.h"
#include "Server.h"

/**
 * @brief The JoystickObserver class observes joystick events and pass commands to  the server accordingly.
 * 
 * This class implements the Observer interface to receive notifications about joystick events
 * and updates the server based on those events.
 */
class JoystickObserver : public Observer {
public:
    /**
     * @brief Constructs a new JoystickObserver object.
     * 
     * @param server A pointer to the Server object.
     */
    JoystickObserver(Server* server) : server(server) {};

    /**
     * @brief Updates the server based on the changes observed in the joystick.
     * 
     * @param subject A pointer to the Subject object (Joystick).
     */
    void update(Subject* subject) override;

private:
    Server* server; ///< Pointer to the Server object.
};

#endif //JOYSTICK_OBSERVER_H
