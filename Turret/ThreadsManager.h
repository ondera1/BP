#ifndef THREAD_MANAGER_H
#define THREAD_MANAGER_H

#include <vector>
#include <pthread.h>
#include <stdio.h>
#include <cstdlib>

/**
 * @brief Class responsible for managing threads.
 * 
 * This class provides functionality to create and join threads.
 */
class ThreadsManager {
public:
    /**
     * @brief Constructs a new ThreadsManager object.
     */
    ThreadsManager() = default;

    /**
     * @brief Creates a new thread with the specified thread function and argument.
     * 
     * @param threadFunction Pointer to the function to be executed by the thread.
     * @param arg Pointer to the argument to be passed to the thread function.
     */
    void createThread(void* (*threadFunction)(void*), void* arg);

    /**
     * @brief Joins all created threads.
     */
    void joinAllThreads();

private:
    std::vector<pthread_t> threads; ///< Vector of thread identifiers.
};

#endif // THREAD_MANAGER_H
