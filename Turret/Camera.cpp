#include "Camera.h"

Camera::Camera() : width(CAM_WIDTH) , height(CAM_HEIGHT) , quality(90)
{
    this->cam.setFormat(raspicam::RASPICAM_FORMAT_RGB);
    this->cam.setWidth(this->width);
    this->cam.setHeight(this->height);
    this->cam.setISO(800);
    this->cam.setExposure(raspicam::RASPICAM_EXPOSURE_NIGHT);
    this->cam.setSharpness(100);

    this->cam.setVerticalFlip(true);
    this->cam.setHorizontalFlip(true);

    if(!this->cam.open()) { std::cerr << "Cant open camera !"; exit(1); }
}

void* Camera::cap_videoStatic(void* context)
{
    return ((Camera*)context)->cap_video();
}

void* Camera::cap_video() {
    raspicam::RASPICAM_FORMAT format = this->cam.getFormat();
    int img_size = this->cam.getImageTypeSize(format);

    std::cout << img_size << std::endl;

    std::vector<int> params = {cv::IMWRITE_JPEG_QUALITY, this->quality};

    while (shouldContinue()) {
        this->cam.grab();

        cv::imencode(".jpg", cv::Mat(height, width, CV_8UC3, this->cam.getImageBufferData()), this->img_buffer, params);

        notify();

        this->img_buffer.clear();
    }

    this->cam.release();
    pthread_exit(nullptr);
}