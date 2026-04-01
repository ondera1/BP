#ifndef CAMERA_H
#define CAMERA_H

#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
#include <raspicam/raspicam.h>
#include <opencv2/opencv.hpp>

#include "Config.h"
#include "Dismissable.h"
#include "Subject.h"

/**
 * @brief Class for controlling the Raspberry Pi camera module.
 * 
 * This class provides functionality to capture video using the Raspberry Pi camera module.
 * It inherits from Subject and Dismissable classes.
 */
class Camera : public Subject, public Dismissable {
public:
    // CONSTRUCTOR
    /**
     * @brief Constructs a new Camera object.
     */
    Camera();

    // METHODS
    /**
     * @brief Captures video using the camera.
     * 
     * @return A pointer to void.
     */
    void* cap_video();

    /**
     * @brief Static method for capturing video (to be used with threads).
     * 
     * @param context A pointer to the Camera object.
     * @return A pointer to void.
     */
    static void* cap_videoStatic(void* context);

    // GETTERS
    /**
     * @brief Gets the image buffer captured by the camera.
     * 
     * @return A vector containing the image buffer.
     */
    std::vector<unsigned char> get_img_buffer() { return this->img_buffer; }

    /**
     * @brief Gets the width of image captured by the camera.
     * 
     * @return uint16_t value of image width.
     */
    uint16_t getWidth() { return this->width; }
    /**
     * @brief Gets the height of image captured by the camera.
     * 
     * @return uint16_t value of image height.
     */
    uint16_t getHeight() { return this->height; }

private:
    uint16_t width; ///< Width of the captured image.
    uint16_t height; ///< Height of the captured image.
    int quality; ///< Quality of the captured image that will be transfered.

    std::vector<unsigned char> img_buffer; ///< Buffer to store the captured image.

    raspicam::RaspiCam cam; ///< Instance of the RaspiCam class for camera control.
};

#endif // CAMERA_H
