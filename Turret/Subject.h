#ifndef SUBJECT_H
#define SUBJECT_H

#include <vector>
#include <memory>

class Observer;

/**
 * @brief Abstract class representing a subject observed by observers.
 * 
 * This class defines methods for attaching observers and notifying them of changes.
 */
class Subject {
public:
    /**
     * @brief Attaches an observer to the subject.
     * 
     * @param o Pointer to the observer to be attached.
     */
    virtual void attach(std::shared_ptr<Observer> o);

    /**
     * @brief Notifies all attached observers of changes in the subject.
     */
    virtual void notify();

    /**
     * @brief Notifies specified attached observer of changes in the subject.
     */
    virtual void notify(int observerId);
    
private:
    std::vector<std::shared_ptr<Observer>> observers; ///< Vector of shared pointers to observers.
};

#endif // SUBJECT_H
