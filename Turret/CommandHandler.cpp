#include "CommandHandler.h"

void CommandHandler::addMotor(Motor* m)
{ 
    this->motors.push_back(m);

    std::sort(motors.begin(), motors.end(), [](const Motor* a, const Motor* b) {
        return a->motorType < b->motorType;
    }); 
}

void CommandHandler::handle(std::string cmd)
{
    std::vector<std::string> parsedCmd = parseString(cmd , ':');

    if (parsedCmd[0] == "T")
    {
        this->trigger->fire();
    }

    int motorType = -1;
    int rotation = -1; // CW = 0 , CCW = 1
    int speed = -1;

    if (parsedCmd[0] == "M")
    {
        if (parsedCmd[1] == "SE") { motorType = SERVO; }
        else if (parsedCmd[1] == "ST") { motorType = STEPPER; }

        if (parsedCmd[2] == "CW") { rotation = 0; }
        else if (parsedCmd[2] == "CCW") { rotation = 1; }

        if (parsedCmd[3] == "L") { speed = M_LOW; }
        else if (parsedCmd[3] == "M") { speed = M_MEDIUM; }
        else if (parsedCmd[3] == "H") { speed = M_HIGH; }

        if (motorType >= 0 && rotation >= 0 && speed >= 0)
        {
            for (auto motor : motors)
            {
                if (motorType == motor->motorType)
                {
                    motor->set_sensitivity(speed);
                    
                    if (rotation == 0) { motor->move_cw(); }
                    else if (rotation == 1) { motor->move_ccw(); }
                }
            }
        }
    }
}