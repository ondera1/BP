#ifndef TURRET_BUILDER_H
#define TURRET_BUILDER_H

#include <memory>

#include "Builder.h"
#include "Turret.h"
#include "Client.h"
#include "Camera.h"
#include "Servo.h"
#include "Stepper.h"
#include "Trigger.h"
#include "CommandHandler.h"
#include "ThreadsManager.h"
#include "CameraObserver.h"
#include "ClientObserver.h"
#include "ClientObserverSH.h"

/**
 * @brief Class representing a builder for constructing a turret system.
 * 
 * This class inherits from the Builder interface and provides methods
 * to construct various components of a turret system and assemble them
 * into a complete Turret object.
 */
class TurretBuilder : public Builder {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new TurretBuilder object.
     */
    TurretBuilder();

    // METHODS
    /**
     * @brief Produces a client for the turret system.
     */
    void produceClient() override;

    /**
     * @brief Produces a camera for the turret system.
     */
    void produceCamera() override;

    /**
     * @brief Produces a servo motor for the turret system.
     */
    void produceServoMotor() override;

    /**
     * @brief Produces a stepper motor for the turret system.
     */
    void produceStepperMotor() override;

    /**
     * @brief Produces a trigger mechanism for the turret system.
     */
    void produceTrigger() override;

    /**
     * @brief Produces a command handler for the turret system.
     */
    void produceCommandHandler() override;

    /**
     * @brief Produces a settings handler for the turret system.
     */
    void produceSettingHandler() override;

    /**
     * @brief Produces a threads manager for the turret system.
     */
    void produceThreadsManager() override;

    /**
     * @brief Attaches observers to the components of the turret system.
     */
    void attachObservers() override;

    /**
     * @brief Resets the builder to its initial state.
     */
    void reset();

    // GETTERS
    /**
     * @brief Gets the product constructed by the builder.
     * 
     * @return A unique pointer to the constructed Turret object.
     */
    std::unique_ptr<Turret> getProduct() { return std::move(this->turret); }

private:
    std::unique_ptr<Turret> turret; ///< Unique pointer to the constructed Turret object.
};

#endif // TURRET_BUILDER_H
