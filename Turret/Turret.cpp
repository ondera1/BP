#include "Turret.h"

void Turret::run()
{
    this->cmdHandler->setTrigger(this->trigger.get());

    this->setHandler->setCamera(this->camera.get());
    this->setHandler->setTrigger(this->trigger.get());
    
    for(auto& motor : this->motors)
    {
        this->cmdHandler->addMotor(motor.get());
        this->setHandler->addMotor(motor.get());
    }

    std::pair<int , Client*> COMargs;

    COMargs.first = 1;
    COMargs.second = this->client.get();

    std::pair<int , Client*> SETargs;

    SETargs.first = 2;
    SETargs.second = this->client.get();


    this->tManager->createThread(this->client->receiveDataStatic , &COMargs);
    this->tManager->createThread(this->client->receiveDataStatic , &SETargs);

    this->tManager->createThread(this->camera->cap_videoStatic , this->camera.get());
    this->tManager->createThread(this->trigger->handleTriggerStatic , this->trigger.get());

    this->tManager->createThread(((Stepper*)(this->motors[1].get()))->move_handlerStatic , this->motors[1].get());
    this->tManager->createThread(((Servo*)(this->motors[0].get()))->move_handlerStatic , this->motors[0].get());

    while(1) { if(std::cin.get() == 'q'){ break; }}
}

void Turret::goIdle()
{
    int steps{0};

    this->motors[1]->set_sensitivity(M_LOW);

    while(1)
    {
        if(steps < 50)
        {
            this->motors[1]->move_ccw();
        } else {
            this->motors[1]->move_cw();
        }

        usleep(100000);

        if(steps >= 100) { steps = 0; }
        steps++;
    }
}

Turret::~Turret()
{
    this->camera->dismiss();
    this->client->dismiss();
    this->trigger->dismiss();

    for(auto& motor : this->motors)
    {
        motor->dismiss();
    }

    this->tManager->joinAllThreads();
}