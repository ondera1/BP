#ifndef DISPLAY_H
#define DISPLAY_H

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include "Config.h"

/**
 * @brief The Display class represents a display for showing images.
 * 
 * This class provides methods for displaying images using OpenCV.
 */
class Display {
public:
    /**
     * @brief Constructs a new Display object.
     */
    Display();

    /**
     * @brief Displays the current image frame.
     */
    void show();

    /**
     * @brief Refreshes the image frame with new image data.
     * 
     * @param img_buffer A vector containing the image data.
     */
    void refreshImgFrame(std::vector<char> img_buffer);

    /**
     * @brief Destroys the display object and releases associated resources.
     */
    ~Display();

private:
    int width; ///< Width of the display window.
    int height; ///< Height of the display window.
    std::string windowName; ///< Name of the display window.
    cv::Mat img_frame; ///< OpenCV matrix representing the image frame.
};

#endif //DISPLAY_H
