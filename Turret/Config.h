#ifndef CONFIG_H
#define CONFIG_H

//--------------------- CAMERA ---------------------

#define CAM_WIDTH 640
#define CAM_HEIGHT 480

//---------------------------------------------------

//--------------------- TRIGGER ---------------------

#define TRIGGER_PIN 21
#define SEMI_AUTO_DELAY 45000 //μs
#define FULL_AUTO_DELAY 1000000 //μs
#define RPB 3

//---------------------------------------------------

//---------------------- MOTOR ----------------------

enum MotorSensitivity {
    M_LOW = 10,
    M_MEDIUM = 50,
    M_HIGH = 100,
};

//---------------------------------------------------

//---------------------- SERVO ----------------------

#define SERVO_PIN 18                        //pmw pin

#define SERVO_RANGE_MIN 1400
#define SERVO_CENTER 1600              //home position           
#define SERVO_RANGE_MAX 2500

//---------------------------------------------------

//--------------------- STEPPER ---------------------

#define L298N_PIN_1 4
#define L298N_PIN_2 17
#define L298N_PIN_3 27
#define L298N_PIN_4 22

#define CW_SEQUENCE {{1 , 0 , 0 , 0}, \
                     {0 , 0 , 1 , 0}, \
                     {0 , 1 , 0 , 0}, \
                     {0 , 0 , 0 , 1}} \

#define CCW_SEQUENCE {{0 , 0 , 0 , 1}, \
                      {0 , 1 , 0 , 0}, \
                      {0 , 0 , 1 , 0}, \
                      {1 , 0 , 0 , 0}} \

#define STOP_SEQUENCE {{1 , 1 , 1 , 1}, \
                       {1 , 1 , 1 , 1}, \
                       {1 , 1 , 1 , 1}, \
                       {1 , 1 , 1 , 1}} \

enum StepperDelay {
    ST_D_SHORT = 500,
    ST_D_MEDIUM = 1000,
    ST_D_LONG = 2000,
};

//---------------------------------------------------

//---------------------- CLIENT ---------------------

#define MY_IP "192.168.2.2" //"10.42.0.175"
#define SERVER_IP "192.168.2.3"

#define CAM_PORT 1025
#define COM_PORT 1026
#define SET_PORT 1027

#define MAX_BUFFER_SIZE 65000

//---------------------------------------------------



#endif //CONFIG_H
