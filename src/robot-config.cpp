#include "vex.h"
#include "main.h"
#include "other_function.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen
brain  Brain;

// VEXcode device constructors
controller con;

motor l1 = motor(PORT12, ratio6_1, 1);
motor l2 = motor(PORT11, ratio6_1, 0);
motor_group leftmo = motor_group(l1, l2);
motor r1 = motor(PORT20, ratio6_1, 1);
motor r2 = motor(PORT19, ratio6_1, 0);
motor_group rightmo = motor_group(r1, r2);
inertial bob = inertial(PORT14);
//chassis




//arm motor & sensor
rotation odomV = rotation(PORT17);
//intake
motor inta1 = motor(PORT13, ratio18_1, 1);
motor inta2 = motor(PORT18, ratio18_1, 0);
motor_group intas = motor_group(inta1,inta2);
motor cla1 = motor(PORT10, ratio18_1, 1);
motor cla2 = motor(PORT1, ratio18_1, 0);
motor_group clas = motor_group(inta1,inta2);
motor togl = motor(PORT2, ratio18_1, 0);
motor togr = motor(PORT9, ratio18_1, 0);
motor_group togs = motor_group(togl,togr);

// motor arm = motor(PORT17, ratio36_1, 1);
// rotation lb = rotation(PORT18);
// //pneumatics
// digital_out clamp = digital_out(Brain.ThreeWirePort.A);
// digital_out armbig = digital_out(Brain.ThreeWirePort.B);
// digital_out armsmall = digital_out(Brain.ThreeWirePort.C);
// //distance sensor
// distance aaasssddd = distance(PORT16);
// //color sensor
// optical colorseancor = optical(PORT20);
// //encoder
// encoder xEncoder = encoder(Brain.ThreeWirePort.D);
// encoder yEncoder = encoder(Brain.ThreeWirePort.E);





//other motors








// VEXcode generated  



/**
 * Used to initialize code/tasks/devices added using tools in VEXcode Pro.
 * 
 * This should be called at the start of your int main function.
 */
void vexcodeInit( void ) {
  // nothing to initialize
}