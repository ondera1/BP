#ifndef BASE_STATION_BUILDER_H
#define BASE_STATION_BUILDER_H

#include <memory>

#include "Builder.h"
#include "BaseStation.h"
#include "Server.h"
#include "Display.h"
#include "Joystick.h"
#include "ThreadsManager.h"
#include "Config.h"
#include "ServerObserver.h"
#include "JoystickObserver.h"

/**
 * @brief The BaseStationBuilder class is responsible for building a base station.
 * 
 * This class inherits from the Builder class and implements its pure virtual functions
 * to construct a BaseStation object.
 */
class BaseStationBuilder : public Builder{
public:
    /**
     * @brief Constructs a new BaseStationBuilder object.
     */
    BaseStationBuilder();

    /**
     * @brief Produces the server component for the base station.
     */
    void produceServer() override;

    /**
     * @brief Produces the display component for the base station.
     */
    void produceDisplay() override;

    /**
     * @brief Produces the joystick component for the base station.
     */
    void produceJoystick() override;

    /**
     * @brief Produces the threads manager component for the base station.
     */
    void produceThreadsManager() override;

    /**
     * @brief Attaches observers to the components produced by the builder.
     * 
     * This function attaches server and joystick observers to the respective components
     * produced by the builder.
     */
    void attachObservers() override;

    /**
     * @brief Resets the builder to its initial state.
     * 
     * This function resets the builder by clearing any previously constructed components.
     */
    void reset();

    /**
     * @brief Retrieves the fully constructed base station.
     * 
     * @return A unique pointer to the constructed BaseStation object.
     */
    std::unique_ptr<BaseStation> getProduct() { return std::move(this->baseStation); }

private:
    std::unique_ptr<BaseStation> baseStation; ///< Pointer to the constructed base station.
};

#endif //BASE_STATION_BUILDER_H
