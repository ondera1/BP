#ifndef STEPPER_H
#define STEPPER_H

#include <pigpio.h>
#include <string>
#include <vector>
#include <unistd.h>
#include <iostream>

#include "Motor.h"
#include "Config.h"

/**
 * @brief Class representing a stepper motor.
 * 
 * This class inherits from the Motor class and provides functionality to control
 * a stepper motor, including movement and sensitivity adjustment.
 */
class Stepper : public Motor {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Stepper object.
     */
    Stepper();

    // MOVEMENT
    /**
     * @brief Static method for handling stepper movement (to be used with threads).
     * 
     * @param context A pointer to the Stepper object.
     * @return A pointer to void.
     */
    static void* move_handlerStatic(void* context);
    void* move_handler();

    /**
     * @brief Moves the stepper motor clockwise.
     */
    void move_cw() override;

    /**
     * @brief Moves the stepper motor counter-clockwise.
     */
    void move_ccw() override;

    /**
     * @brief Stops the stepper motor.
     */
    void stop();

    // SETTERS
    /**
     * @brief Sets the sensitivity of the stepper motor.
     * 
     * @param sensitivity The sensitivity value to be set.
     */
    void set_sensitivity(int sensitivity) override { this->sensitivity = sensitivity; }

    // DESTRUCTOR
    /**
     * @brief Destroys the Stepper object.
     */
    ~Stepper() override;

private:
    std::vector<std::vector<int>> sequence; ///< Sequence of steps for the stepper motor.
    bool defaultSequence; ///< Flag indicating whether the default sequence should be used.
    int sensitivity; ///< Sensitivity of the stepper motor.
    int stepperDelay; ///< Delay between steps of the stepper motor.
};

#endif // STEPPER_H
