#ifndef DIRECTOR_H
#define DIRECTOR_H

#include "Builder.h"

/**
 * @brief The Director class is responsible for managing the construction process using a builder.
 * 
 * This class coordinates the construction process by invoking the appropriate methods on the builder.
 */
class Director {
public:
    /**
     * @brief Constructs a new Director object.
     */
    Director() : builder(nullptr) {};

    /**
     * @brief Builds a minimal base station using the current builder.
     * 
     * This function instructs the builder to construct a minimal base station
     * by calling specific methods in the correct order.
     */
    void buildMinimalBaseStation();

    /**
     * @brief Sets the builder to be used by the director.
     * 
     * @param builder A pointer to the builder object.
     */
    void setBuilder(Builder* builder) { this->builder = builder; }
    
private:
    Builder* builder; ///< Pointer to the builder object.
};

#endif //DIRECTOR_H
