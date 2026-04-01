#ifndef DISMISSABLE_H
#define DISMISSABLE_H

#include <mutex>

/**
 * @brief The Dismissable class provides functionality for controlling a loop termination condition.
 * 
 * This class allows the loop termination condition to be controlled safely across threads
 * by providing methods to dismiss the loop and check if it should continue.
 */
class Dismissable {
public:
    /**
     * @brief Constructs a new Dismissable object with the loop condition set to true.
     */
    explicit Dismissable() : loop(true) {}

    /**
     * @brief Dismisses the loop by setting the loop condition to false.
     */
    virtual void dismiss() {
        std::lock_guard<std::mutex> lock(mutex);
        loop = false;
    }

    /**
     * @brief Checks if the loop should continue running.
     * 
     * @return true if the loop should continue, false otherwise.
     */
    bool shouldContinue() const {
        std::lock_guard<std::mutex> lock(mutex);
        return loop;
    }

    bool loop; ///< Flag indicating whether the loop should continue.
    mutable std::mutex mutex; ///< Mutex for thread-safe access to the loop condition.
};

#endif //DISMISSABLE_H
