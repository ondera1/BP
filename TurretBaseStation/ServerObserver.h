#ifndef DISPLAY_OBSERVER_H
#define DISPLAY_OBSERVER_H

#include "Display.h"
#include "Server.h"
#include "Observer.h"

/**
 * @brief The ServerObserver class observes server events and updates the display accordingly.
 * 
 * This class implements the Observer interface to receive notifications about server events
 * and updates the display based on those events.
 */
class ServerObserver : public Observer {
public:
    /**
     * @brief Constructs a new ServerObserver object.
     * 
     * @param display A pointer to the Display object.
     */
    ServerObserver(Display* display) : display(display) {}
    
    /**
     * @brief Updates the display based on changes observed in the server.
     * 
     * @param subject A pointer to the Subject object (Server).
     */
    void update(Subject* subject) override;

private:
    Display* display; ///< Pointer to the Display object.
};

#endif //DISPLAY_OBSERVER_H
