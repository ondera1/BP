#ifndef TURRET_H
#define TURRET_H

#include <vector>
#include <memory>

#include "Client.h"
#include "Camera.h"
#include "Motor.h"
#include "Trigger.h"
#include "CommandHandler.h"
#include "SettingHandler.h"
#include "ThreadsManager.h"

#include <sys/time.h>
#include <ctime>

/**
 * @brief Class representing a turret system.
 * 
 * This class orchestrates the operation of a turret system, including controlling
 * the client, camera, motors, trigger, command handler, and threads manager.
 */
class Turret {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Turret object.
     */
    Turret() = default;

    // METHODS
    /**
     * @brief Runs the turret system.
     */
    void run();

    /**
     * @brief Puts the turret system into idle state.
     */
    void goIdle();
    
    // SETTERS
    /**
     * @brief Sets the client of the turret system.
     * 
     * @param client Pointer to the client object.
     */
    void setClient(std::unique_ptr<Client> client) { this->client = std::move(client); }

    /**
     * @brief Sets the camera of the turret system.
     * 
     * @param camera Pointer to the camera object.
     */
    void setCamera(std::unique_ptr<Camera> camera) { this->camera = std::move(camera); }

    /**
     * @brief Adds a motor to the turret system.
     * 
     * @param motor Pointer to the motor object to be added.
     */
    void addMotor(std::unique_ptr<Motor> motor) { this->motors.push_back(std::move(motor)); }

    /**
     * @brief Sets the trigger of the turret system.
     * 
     * @param trigger Pointer to the trigger object.
     */
    void setTrigger(std::unique_ptr<Trigger> trigger) { this->trigger = std::move(trigger); }

    /**
     * @brief Sets the command handler of the turret system.
     * 
     * @param cmdHandler Pointer to the command handler object.
     */
    void setCommandHandler(std::unique_ptr<CommandHandler> cmdHandler) { this->cmdHandler = std::move(cmdHandler); }

    /**
     * @brief Sets the settings handler of the turret system.
     * 
     * @param cmdHandler Pointer to the command handler object.
     */
    void setSettingHandler(std::unique_ptr<SettingHandler> setHandler) { this->setHandler = std::move(setHandler); }

    /**
     * @brief Sets the threads manager of the turret system.
     * 
     * @param tManager Pointer to the threads manager object.
     */
    void setThreadsManager(std::unique_ptr<ThreadsManager> tManager) { this->tManager = std::move(tManager); }

    // GETTERS
    /**
     * @brief Gets the client of the turret system.
     * 
     * @return Pointer to the client object.
     */
    Client* getClient() { return this->client.get(); }

    /**
     * @brief Gets the camera of the turret system.
     * 
     * @return Pointer to the camera object.
     */
    Camera* getCamera() { return this->camera.get(); }

    /**
     * @brief Gets the command handler of the turret system.
     * 
     * @return Pointer to the command handler object.
     */
    CommandHandler* getCmdHandler() { return this->cmdHandler.get(); }

    /**
     * @brief Gets the command handler of the turret system.
     * 
     * @return Pointer to the command handler object.
     */
    SettingHandler* getSetHandler() { return this->setHandler.get(); }

    // DESTRUCTOR
    /**
     * @brief Destroys the Turret object.
     */
    ~Turret();

private:
    std::unique_ptr<Client> client; ///< Pointer to the client object.
    std::unique_ptr<Camera> camera; ///< Pointer to the camera object.
    std::vector<std::unique_ptr<Motor>> motors; ///< Vector of pointers to motor objects.
    std::unique_ptr<Trigger> trigger; ///< Pointer to the trigger object.
    std::unique_ptr<CommandHandler> cmdHandler; ///< Pointer to the command handler object.
    std::unique_ptr<SettingHandler> setHandler; ///< Pointer to the command handler object.
    std::unique_ptr<ThreadsManager> tManager; ///< Pointer to the threads manager object.
};

#endif // TURRET_H
