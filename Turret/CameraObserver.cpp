#include "CameraObserver.h"

void CameraObserver::update(Subject* subject)
{
    if (Camera* cam = dynamic_cast<Camera*>(subject))
    {
        std::vector<unsigned char> buffer = cam->get_img_buffer();

        if (buffer.size() > 0)
        {
            int chunkSize = MAX_BUFFER_SIZE;

            int chunkCount = std::ceil(static_cast<double>(buffer.size()) / chunkSize);

            for (int i = 0; i < chunkCount; ++i)
            {
                int start = i * chunkSize;
                int end = std::min((i + 1) * chunkSize, static_cast<int>(buffer.size()));

                // Get a slice (chunk) of the buffer
                std::vector<char> chunk(buffer.begin() + start, buffer.begin() + end);

                size_t bytesSent = this->client->sendData(chunk , 0);

//------------- DEBUG ------------- 
                //std::cout << "sent chunk: " << bytesSent << std::endl;
                //std::cout << "sent chunk: " << i + 1 << "/"  << chunkCount << ", size: " << chunk.size() << std::endl;
            }
        }
    }
}
