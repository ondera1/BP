#ifndef OBSERVER_H
#define OBSERVER_H

#include "Subject.h"

/**
 * @brief The Observer class represents an observer in the observer pattern.
 * 
 * This class defines an interface for objects that need to be notified of changes in a subject.
 */
class Observer {
public:
    /**
     * @brief Updates the observer with changes from the subject.
     * 
     * @param subject A pointer to the subject object.
     */
    virtual void update(Subject* subject) = 0;

    int id; ///< Identifier for the observer.
};

#endif //OBSERVER_H
