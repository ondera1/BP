#ifndef OBSERVER_H
#define OBSERVER_H

// Forward declaration of Subject class to avoid circular dependency
class Subject;

/**
 * @brief Interface for observer objects.
 * 
 * This interface defines a method for updating observers with changes in the subject.
 */
class Observer {
public:
    /**
     * @brief Updates the observer with changes in the subject.
     * 
     * @param subject Pointer to the subject object.
     */
    virtual void update(Subject* subject) = 0;
    int id; ///< Unique identifier for the observer.
};

#endif // OBSERVER_H
