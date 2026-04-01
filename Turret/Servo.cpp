#include "Servo.h"

Servo::Servo() : pulseWidth(SERVO_CENTER) , sensitivity(M_LOW)
{
    this->motorType = SERVO;

    if (gpioInitialise() < 0) 
    {
        perror("gpioInitialise");
        exit(1);
    }

    if (gpioSetMode(SERVO_PIN, PI_OUTPUT) < 0)
    {
        perror("gpioSetMode");
        exit(1);
    }
}

void* Servo::move_handlerStatic(void* context)
{
    return ((Servo*)(context))->move_handler();
}

void* Servo::move_handler()
{
    while(shouldContinue())
    {
        gpioServo(SERVO_PIN, this->pulseWidth);
    }

    pthread_exit(0);
}

void Servo::move_cw()
{
    if (this->pulseWidth + this->sensitivity <= SERVO_RANGE_MAX)
    {
        this->pulseWidth += this->sensitivity;

    } else {
        //log invalid range
    }
}

void Servo::move_ccw()
{
    if (this->pulseWidth - this->sensitivity >= SERVO_RANGE_MIN)
    {
        this->pulseWidth -= this->sensitivity;

    } else {
        //log invalid range
    }
}

void Servo::reset()
{
    this->pulseWidth = SERVO_CENTER;
}

Servo::~Servo()
{
    dismiss();
    gpioTerminate(); 
}