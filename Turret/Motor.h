#ifndef MOTOR_H
#define MOTOR_H

#include "Dismissable.h"

enum MotorType {
    SERVO,
    STEPPER
};

/**
 * @brief Abstract class representing a motor.
 * 
 * This class defines common interface for motor operations.
 * Subclasses must implement specific movement and sensitivity adjustment methods.
 */
class Motor : public Dismissable {
public:
    /**
     * @brief Moves the motor clockwise.
     */
    virtual void move_cw() = 0;

    /**
     * @brief Moves the motor counter-clockwise.
     */
    virtual void move_ccw() = 0;

    /**
     * @brief Sets the sensitivity of the motor.
     * 
     * @param sensitivity The sensitivity value to be set.
     */
    virtual void set_sensitivity(int sensitivity) = 0;

    /**
     * @brief Virtual destructor for Motor class.
     */
    virtual ~Motor() {}

    int motorType; ///< Type of the motor (Servo or Stepper).
};

#endif // MOTOR_H
