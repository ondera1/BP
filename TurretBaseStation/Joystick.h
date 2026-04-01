#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <iostream>
#include <fcntl.h>
#include <linux/joystick.h>

#include "Subject.h"
#include "Dismissable.h"
#include "Config.h"

/**
 * @brief The Joystick class represents a joystick input device.
 * 
 * This class monitors joystick events and notifies observers when changes occur.
 */
class Joystick : public Subject, public Dismissable {
public:
    /**
     * @brief Constructs a new Joystick object.
     */
    Joystick();

    /**
     * @brief Static function for monitoring joystick events.
     * 
     * @param context A pointer to the Joystick object.
     * @return void* 
     */
    static void* monitorJoystickStatic(void* context);

    /**
     * @brief Monitors joystick events.
     * 
     * @return void* 
     */
    void* monitorJoystick();

    /**
     * @brief Retrieves the last joystick event.
     * 
     * @return The last joystick event structure.
     */
    struct js_event get_joystick() { return this->joystick; }

private:
    int fd; ///< File descriptor for the joystick device.
    struct js_event joystick; ///< Last joystick event.
};

#endif //JOYSTICK_H
