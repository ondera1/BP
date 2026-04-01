#ifndef THREAD_MANAGER_H
#define THREAD_MANAGER_H

#include <vector>
#include <pthread.h>
#include <stdio.h>
#include <cstdlib>

/**
 * @brief The ThreadsManager class manages multiple threads.
 * 
 * This class provides methods for creating threads and joining them.
 */
class ThreadsManager {
public:
    /**
     * @brief Constructs a new ThreadsManager object.
     */
    ThreadsManager() = default;

    /**
     * @brief Creates a new thread with the given function and argument.
     * 
     * @param threadFunction Pointer to the function that will be executed by the thread.
     * @param arg Argument to be passed to the thread function.
     */
    void createThread(void* (*threadFunction)(void*), void* arg);

    /**
     * @brief Joins all threads managed by the ThreadsManager.
     * 
     * This function waits for all threads to finish their execution.
     */
    void joinAllThreads();

private:
    std::vector<pthread_t> threads; ///< Vector to store thread identifiers.
};

#endif //THREAD_MANAGER_H
