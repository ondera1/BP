#ifndef BUILDER_H
#define BUILDER_H

/**
 * @brief The Builder class is an abstract base class for building a complex system.
 * 
 * This class defines a set of pure virtual functions for producing various components
 * of the system.
 */
class Builder {
public:
    /**
     * @brief Virtual destructor for the Builder class.
     */
    virtual ~Builder() {}

    /**
     * @brief Produces the server component of the system.
     */
    virtual void produceServer() = 0;

    /**
     * @brief Produces the display component of the system.
     */
    virtual void produceDisplay() = 0;

    /**
     * @brief Produces the joystick component of the system.
     */
    virtual void produceJoystick() = 0;

    /**
     * @brief Produces the threads manager component of the system.
     */
    virtual void produceThreadsManager() = 0;

    /**
     * @brief Attaches observers to the components produced by the builder.
     * 
     * This function is responsible for attaching observers to the components
     * produced by the builder.
     */
    virtual void attachObservers() = 0;
};

#endif //BUILDER_H
