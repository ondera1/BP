#ifndef BASE_STATION_H
#define BASE_STATION_H

#include <memory>

#include "Server.h"
#include "ThreadsManager.h"
#include "Joystick.h"
#include "Display.h"
#include "Dismissable.h"

/**
 * @brief The BaseStation class represents a base station for controlling a system.
 * 
 * This class encapsulates components such as a server, display, joystick, and thread manager
 * to create a complete base station.
 */
class BaseStation : public Dismissable {
public:
    //CONSTRUCTOR
    /**
     * @brief Constructs a new BaseStation object.
     */
    BaseStation() = default;

    //METHODS
    /**
     * @brief Runs the base station.
     * 
     * This function starts the operation of the base station.
     */
    void run();

    //SETTERS
    /**
     * @brief Sets the server component of the base station.
     * 
     * @param server A unique pointer to the Server object.
     */
    void setServer(std::unique_ptr<Server> server) { this->server = std::move(server); }
    /**
     * @brief Sets the display component of the base station.
     * 
     * @param diplay A unique pointer to the diplay object.
     */
    void setDisplay(std::unique_ptr<Display> display) { this->display = std::move(display); }
    /**
     * @brief Sets the joystick component of the base station.
     * 
     * @param joystick A unique pointer to the joystick object.
     */
    void setJoystick(std::unique_ptr<Joystick> joystick) { this->joystick = std::move(joystick); }
    /**
     * @brief Sets the threads manager component of the base station.
     * 
     * @param ThreadsManager A unique pointer to the ThreadsManager object.
     */
    void setThreadsManager(std::unique_ptr<ThreadsManager> manager) { this->tManager = std::move(manager); }

    //GETTERS
    /**
     * @brief Retrieves the server component of the base station.
     * 
     * @return A pointer to the Server object.
     */
    Server* getServer() { return this->server.get(); }
    /**
     * @brief Retrieves the display component of the base station.
     * 
     * @return A pointer to the Display object.
     */
    Display* getDisplay() { return this->display.get(); }
    /**
     * @brief Retrieves the joystick component of the base station.
     * 
     * @return A pointer to the Joystick object.
     */
    Joystick* getJoystick() { return this->joystick.get(); }

//DESTRUCTOR
    /**
     * @brief Destroys the BaseStation object and releases associated resources.
     */
    ~BaseStation();

private:
    std::unique_ptr<Server> server; ///< Unique pointer to server object.
    std::unique_ptr<Display> display; ///< Unique pointer to display object.
    std::unique_ptr<Joystick> joystick; ///< Unique pointer to joystick object.
    std::unique_ptr<ThreadsManager> tManager; ///< Unique pointer to ThreadsManager object.
};

#endif //BASE_STATION_H