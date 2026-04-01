#ifndef SUBJECT_H
#define SUBJECT_H

#include <vector>
#include <memory>

class Observer;
/**
 * @brief The Subject class represents a subject in the observer pattern.
 * 
 * This class maintains a list of observers and provides methods for attaching
 * observers and notifying them of changes.
 */
class Subject {
public:
    /**
     * @brief Attaches an observer to the subject.
     * 
     * @param o A shared pointer to the observer object.
     */
    virtual void attach(std::shared_ptr<Observer> o);
    /**
     * @brief Notifies all attached observers of changes.
     */
    virtual void notify();
    /**
     * @brief Notifies the observer with the specified ID of changes.
     * 
     * @param observerId The ID of the observer to notify.
     */
    virtual void notify(int observerId);
    
private:
    std::vector<std::shared_ptr<Observer>> observers; ///< Dynamic array of shared pointers, pointing to observers.
};

#endif //SUBJECT_H