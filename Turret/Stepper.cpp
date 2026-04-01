#include "Stepper.h"

Stepper::Stepper() : sequence(STOP_SEQUENCE) , defaultSequence(1) , sensitivity(M_MEDIUM) , stepperDelay(ST_D_MEDIUM)
{
    this->motorType = STEPPER;

    if (gpioInitialise() < 0) 
    {
        perror("gpioInitialise");
        exit(1);
    }

    int pins[] = {L298N_PIN_1 , L298N_PIN_2 , L298N_PIN_3 , L298N_PIN_4};

    for(auto& pin : pins)
    {
        if (gpioSetMode(pin, PI_OUTPUT) < 0)
        {
            perror("gpioSetMode");
            exit(1);
        }
    }
}

void* Stepper::move_handlerStatic(void* context)
{
    return ((Stepper*)(context))->move_handler();
}

void step(int statePin1 , int statePin2 , int statePin3 , int statePin4)
{
    gpioWrite(L298N_PIN_1 , statePin1);
    gpioWrite(L298N_PIN_2 , statePin2);
    gpioWrite(L298N_PIN_3 , statePin3);
    gpioWrite(L298N_PIN_4 , statePin4);
}

void* Stepper::move_handler()
{
    while(shouldContinue())
    {
        for(int i{0}; i < this->sensitivity; i++)
        {
            for (int j{0}; j < 4; j++)
            {
                step(this->sequence[j][0] , this->sequence[j][1],
                     this->sequence[j][2] , this->sequence[j][3]);

                usleep(this->stepperDelay);
            }
            
        }

        if (!this->defaultSequence)
        {
            stop();
        }
    }

    pthread_exit(nullptr);
}

void Stepper::stop()
{
    this->sequence = STOP_SEQUENCE;
    this->defaultSequence = 1;
}

void Stepper::move_cw()
{
    this->sequence = CW_SEQUENCE;
    this->defaultSequence = 0;
}

void Stepper::move_ccw()
{
    this->sequence = CCW_SEQUENCE;
    this->defaultSequence = 0;
}

Stepper::~Stepper()
{
    dismiss();
    gpioTerminate(); 
}
