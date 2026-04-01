#ifndef SETTINGS_HANDLER_H
#define SETTINGS_HANDLER_H

#include <vector>
#include <string>

#include "Camera.h"
#include "Servo.h"
#include "Stepper.h"
#include "Trigger.h"
#include "Utilities.h"


class SettingHandler {
public:
// CONSTRUCTOR
    SettingHandler() = default;

// METHODS
    void set(std::string cmd);

// SETTERS
    void setCamera(Camera* camera) { this->camera = camera; };
    void setTrigger(Trigger* trigger) { this->trigger = trigger;};
    void addMotor(Motor* motor) { this->motors.push_back(motor); };

private:
    Camera* camera;
    Trigger* trigger;
    std::vector<Motor*> motors;
};

#endif //SETTINGS_HANDLER_H