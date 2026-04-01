#include "TurretBuilder.h"

TurretBuilder::TurretBuilder()
{
    this->reset();
}

void TurretBuilder::reset()
{
    this->turret = std::make_unique<Turret>();
}

void TurretBuilder::produceClient()
{
    this->turret->setClient(std::make_unique<Client>());
}

void TurretBuilder::produceCamera()
{
    this->turret->setCamera(std::make_unique<Camera>());
}

void TurretBuilder::produceServoMotor()
{
    this->turret->addMotor(std::make_unique<Servo>());
}

void TurretBuilder::produceStepperMotor()
{
    this->turret->addMotor(std::make_unique<Stepper>());
}

void TurretBuilder::produceTrigger()
{
    this->turret->setTrigger(std::make_unique<Trigger>());
}

void TurretBuilder::produceCommandHandler()
{
    this->turret->setCommandHandler(std::make_unique<CommandHandler>());
}

void TurretBuilder::produceSettingHandler()
{
    this->turret->setSettingHandler(std::make_unique<SettingHandler>());
}

void TurretBuilder::produceThreadsManager()
{
    this->turret->setThreadsManager(std::make_unique<ThreadsManager>());
}

void TurretBuilder::attachObservers()
{
    std::shared_ptr<Observer> cO = std::make_shared<CameraObserver>(this->turret->getClient()); //Camera observer
    std::shared_ptr<Observer> clO = std::make_shared<ClientObserver>(this->turret->getCmdHandler()); //Client observer for commandHandler
    std::shared_ptr<Observer> clOSH = std::make_shared<ClientObserverSH>(this->turret->getSetHandler()); //Client observer for settingHandler

    this->turret->getCamera()->attach(cO);
    this->turret->getClient()->attach(clO);
    this->turret->getClient()->attach(clOSH);
}