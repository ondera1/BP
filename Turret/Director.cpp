#include "Director.h"

void Director::buildMinimalTurret()
{
    this->builder->produceClient();
    this->builder->produceCamera();
    this->builder->produceServoMotor();
    this->builder->produceStepperMotor();
    this->builder->produceTrigger();
    this->builder->produceCommandHandler();
    this->builder->produceSettingHandler();
    this->builder->produceThreadsManager();
    this->builder->attachObservers();
}