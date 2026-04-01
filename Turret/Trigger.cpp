#include "Trigger.h"

Trigger::Trigger()
{
    if (gpioInitialise() < 0) 
    {
        perror("gpioInitialise");
        exit(1);
    }

    if (gpioSetMode(TRIGGER_PIN, PI_OUTPUT) < 0)
    {
        perror("gpioSetMode");
        exit(1);
    }

    gpioWrite(TRIGGER_PIN , 0);

    this->setSemiAuto();
}

void Trigger::fire()
{
    this->shouldFire = true;
}

void* Trigger::handleTriggerStatic(void* context)
{
    return ((Trigger*)context)->handleTrigger();
}

void* Trigger::handleTrigger()
{
    while(shouldContinue())
    {
        if (this->shouldFire)
        {
            gpioWrite(TRIGGER_PIN , 1);
            usleep(this->delay);
            gpioWrite(TRIGGER_PIN , 0);
            this->shouldFire = false;
        }
    }
    pthread_exit(nullptr);
}