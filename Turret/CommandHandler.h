#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <vector>
#include <algorithm>

#include "Subject.h"
#include "Servo.h"
#include "Stepper.h"
#include "Trigger.h"
#include "Utilities.h"

/**
 * @brief Class responsible for handling commands and managing motors.
 * 
 * This class inherits from Subject and provides functionality to handle
 * commands and manage motors such as Servo and Stepper motors.
 */
class CommandHandler : public Subject {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new CommandHandler object.
     */
    CommandHandler() = default;

    // METHODS
    /**
     * @brief Handles a command.
     * 
     * @param cmd The command to be handled.
     */
    void handle(std::string cmd);

    // SETTERS
    /**
     * @brief Sets the trigger for the CommandHandler.
     * 
     * @param trigger Pointer to the Trigger object.
     */
    void setTrigger(Trigger* trigger) { this->trigger = trigger; }

    /**
     * @brief Adds a motor to the CommandHandler.
     * 
     * @param m Pointer to the Motor object to be added.
     */
    void addMotor(Motor* m);

private:
    Trigger* trigger; ///< Pointer to the Trigger object.
    std::vector<Motor*> motors; ///< Vector of pointers to Motor objects.
};

#endif // COMMAND_HANDLER_H
