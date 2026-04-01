#ifndef DIRECTOR_H
#define DIRECTOR_H

#include "Builder.h"

/**
 * @brief Class responsible for directing the construction process using a Builder.
 * 
 * This class coordinates the building process by invoking methods of a Builder
 * object to construct a complex object step by step.
 */
class Director {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Director object.
     */
    Director() : builder(nullptr) {};

    // METHODS
    /**
     * @brief Builds a minimal turret using the assigned Builder.
     */
    void buildMinimalTurret();

    // SETTERS
    /**
     * @brief Sets the Builder to be used by the Director.
     * 
     * @param builder Pointer to the Builder object.
     */
    void setBuilder(Builder* builder) { this->builder = builder; }

private:
    Builder* builder; ///< Pointer to the Builder object.
};

#endif // DIRECTOR_H
