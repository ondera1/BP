#ifndef CAMERA_OBSERVER_H
#define CAMERA_OBSERVER_H

#include <iostream>
#include <math.h>
#include <mutex>
#include <string>

#include "Observer.h"
#include "Client.h"
#include "Camera.h"
#include "Config.h"

/**
 * @brief Class representing an observer for the Camera class.
 * 
 * This class implements the Observer interface and acts as an observer for
 * changes in the Camera class. It is responsible for updating the associated
 * client with information obtained from the camera.
 */
class CameraObserver : public Observer {
public:
    /**
     * @brief Constructs a new CameraObserver object.
     * 
     * @param client Pointer to the associated client.
     */
    explicit CameraObserver(Client* client) : client(client) {};

    /**
     * @brief Updates the observer with information from the subject.
     * 
     * @param subject Pointer to the subject being observed.
     */
    void update(Subject* subject) override;

private:
    Client* client; ///< Pointer to the associated client.
};

#endif // CAMERA_OBSERVER_H
