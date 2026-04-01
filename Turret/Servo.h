#ifndef SERVO_H
#define SERVO_H

#include <iostream>
#include <pigpio.h>
#include <unistd.h>

#include "Motor.h"
#include "Config.h"

/**
 * @brief Class representing a servo motor.
 * 
 * This class inherits from the Motor class and provides functionality to control
 * a servo motor, including movement and sensitivity adjustment.
 */
class Servo : public Motor {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Servo object.
     */
    Servo();

    // MOVEMENT
    /**
     * @brief Static method for handling servo movement (to be used with threads).
     * 
     * @param context A pointer to the Servo object.
     * @return A pointer to void.
     */
    static void* move_handlerStatic(void* context);
    void* move_handler();

    /**
     * @brief Moves the servo motor clockwise.
     */
    void move_cw() override;

    /**
     * @brief Moves the servo motor counter-clockwise.
     */
    void move_ccw() override;

    /**
     * @brief Resets the servo motor to its initial state.
     */
    void reset();

    // SETTERS
    /**
     * @brief Sets the pulse width of the servo motor.
     * 
     * @param pulseWidth The pulse width to be set.
     */
    void set_pulseWidth(int pulseWidth) { this->pulseWidth = pulseWidth; }

    /**
     * @brief Sets the sensitivity of the servo motor.
     * 
     * @param sensitivity The sensitivity value to be set.
     */
    void set_sensitivity(int sensitivity) override { this->sensitivity = sensitivity; }

    // GETTERS
    /**
     * @brief Gets the pulse width of the servo motor.
     * 
     * @return The pulse width of the servo motor.
     */
    int get_pulseWidth() { return this->pulseWidth; }

    /**
     * @brief Gets the sensitivity of the servo motor.
     * 
     * @return The sensitivity of the servo motor.
     */
    int get_sensitivity() { return this->sensitivity; }

    // DESTRUCTOR
    /**
     * @brief Destroys the Servo object.
     */
    ~Servo() override;

private:
    int pulseWidth; ///< Pulse width of the servo motor.
    int sensitivity; ///< Sensitivity of the servo motor.
};

#endif // SERVO_H
