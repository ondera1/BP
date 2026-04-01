#ifndef BUILDER_H
#define BUILDER_H

/**
 * @brief Abstract class for building components of a Turret using the Builder pattern.
 * 
 * This class defines a set of pure virtual functions for producing different
 * components of a system. Concrete implementations of this class should provide
 * implementations for these functions according to the specific requirements
 * of the system being built.
 */
class Builder {
public:
    /**
     * @brief Produces a client component.
     */
    virtual void produceClient() = 0;

    /**
     * @brief Produces a camera component.
     */
    virtual void produceCamera() = 0;

    /**
     * @brief Produces a servo motor component.
     */
    virtual void produceServoMotor() = 0;

    /**
     * @brief Produces a stepper motor component.
     */
    virtual void produceStepperMotor() = 0;

    /**
     * @brief Produces a trigger component.
     */
    virtual void produceTrigger() = 0;

    /**
     * @brief Produces a command handler component.
     */
    virtual void produceCommandHandler() = 0;

    /**
     * @brief Produces a settings handler component.
     */
    virtual void produceSettingHandler() = 0;

    /**
     * @brief Produces a threads manager component.
     */
    virtual void produceThreadsManager() = 0;

    /**
     * @brief Attaches observers to components.
     */
    virtual void attachObservers() = 0;

private:
};

#endif //BUILDER_H