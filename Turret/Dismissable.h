#ifndef DISMISSABLE_H
#define DISMISSABLE_H

#include <mutex>

/**
 * @brief Interface representing an object that can be dismissed.
 * 
 * This interface provides functionality to control the dismissal state of an object.
 * It includes methods for dismissing the object and checking whether it should continue.
 */
class Dismissable {
public:
    /**
     * @brief Constructs a new Dismissable object with the loop flag set to true.
     */
    explicit Dismissable() : loop(true) {}

    /**
     * @brief Dismisses the object by setting the loop flag to false.
     */
    virtual void dismiss() {
        std::lock_guard<std::mutex> lock(mutex);
        loop = false;
    }

    /**
     * @brief Checks if the object should continue its operation.
     * 
     * @return True if the object should continue, false otherwise.
     */
    bool shouldContinue() const {
        std::lock_guard<std::mutex> lock(mutex);
        return loop;
    }

    bool loop; ///< Flag indicating whether the object should continue.
    mutable std::mutex mutex; ///< Mutex to ensure thread safety.
};

#endif // DISMISSABLE_H
