#ifndef TRIGGER_H
#define TRIGGER_H

#include <iostream>
#include <pigpio.h>
#include <unistd.h>

#include "Dismissable.h"
#include "Config.h"

/**
 * @brief Class for handling trigger operations.
 * 
 * This class provides functionality for handling trigger operations such as firing shots.
 * It inherits from Dismissable class.
 */
class Trigger : public Dismissable {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Trigger object.
     */
    Trigger();

    // METHODS
    /**
     * @brief Handles trigger operations.
     * 
     * This method is the entry point for trigger handling functionality.
     * 
     * @return A pointer to void.
     */
    void* handleTrigger();

    /**
     * @brief Static method for handling trigger operations (to be used with threads).
     * 
     * @param context A pointer to the Trigger object.
     * @return A pointer to void.
     */
    static void* handleTriggerStatic(void* context);

    /**
     * @brief Fires the trigger.
     * 
     * This method triggers the firing action.
     */
    void fire();

    // SETTERS
    /**
     * @brief Sets the delay for semi-automatic firing mode.
     */
    void setSemiAuto() { this->delay = SEMI_AUTO_DELAY; }

    /**
     * @brief Sets the delay for fully automatic firing mode.
     */
    void setFullAuto() { this->delay = FULL_AUTO_DELAY; }

    /**
     * @brief Sets the delay for burst firing mode.
     * 
     * @param rounds Number of rounds per burst.
     */
    void setBurst() { this->delay = SEMI_AUTO_DELAY * RPB; }; // rpb = rounds per burst

    // GETTERS
    /**
     * @brief Gets the delay between shots.
     * 
     * @return Integer value representing the delay in microseconds.
     */
    int getDelay() { return this->delay; }

private:
    bool shouldFire; ///< Flag indicating whether the trigger should fire.
    int delay; ///< Delay between shots in microseconds.
};

#endif // TRIGGER_H
