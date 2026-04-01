#include "SettingHandler.h"

void SettingHandler::set(std::string cmd)
{
    std::vector<std::string> parsedCmd = parseString(cmd , ':');

    if(parsedCmd[0] == "SET")
    {
        if(parsedCmd[1] == "T")
        {
            switch (this->trigger->getDelay())
            {
                case SEMI_AUTO_DELAY:
                    this->trigger->setFullAuto();
                break;
                case FULL_AUTO_DELAY:
                    this->trigger->setBurst();
                break;
                default:
                    this->trigger->setSemiAuto();
                break;
            }
            std::cout << this->trigger->getDelay() << std::endl;
        }
    }
}