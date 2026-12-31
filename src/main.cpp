#include "vex.h"
#include "botcontrol.h"
#include "basic_control.h"
#include "robot-config.h"
#include "main.h"
#include "autons/auton.h"
#include "autons/auton_functions.h"
#include "pneumatics.h"
#include "utility/buttons.h"
#include "other_function.h"
#include <vector>
#include <iostream>
#include "botcontrol.h"


using namespace vex;
using namespace auton;
competition Competition;

bool autonSelector = true;


void updateButtonPos() {

}

void pre_auton(void) {

  vexcodeInit();
  intas.setPosition(0,deg);
  cla2.setPosition(0,deg);

  // Brain.Screen.print(123);

  // Brain.Screen.clearScreen();

  calibob();


  // vex::thread updatePosForButton(updateButtonPos);



}

void autonomous(void) {
  // don't start moving until the inertial sensor is ready
  while (bob.isCalibrating()) {
    wait(20, msec);
  }
  // switch(1){
  //   case 1:
  //     redl();
  //     break;
  //   case 2:
  //     redr();
  //     break;
  //   case 3:
  //     bluel();
  //     break;
  //   case 4:
  //     bluer();
  //     break;
  //   default:
      // test();
    // initializeArmAuto();
    // nextState();
    // nextState();
    // wait(1,sec);

    // test();
    overrideSkill();
  // driverSkillStart();

      // skill();.


      // bluel();


      // test();
      // auton::turnToAngle(90);
    
  // }
}

void usercontrol(void) {
  // driverSkillStart();
  // initializeArm();
  // Brain.Screen.clearScreen();
  // autonSelector = false;

  // con.ButtonRight.pressed(asdr);
  // con.ButtonL1.pressed(mogo_clamp);
  // con.ButtonDown.pressed(nextState);
  // con.ButtonRight.pressed(intake);
  // con.ButtonL2.pressed(idlePos);
  // con.ButtonY.pressed(nextRing);
    // test();

  driver(); 

}




int main() {
  // clamp.set(1);
    // colorseancor.setLightPower(100,pct);
        // Brain.Screen.clearScreen();
    // Brain.Screen.print("sb");
    // con.Screen.print("sb");
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);
  pre_auton();

  // inertial sensor (bob): rotation is what the PIDs use, heading wraps 0-360.
  // printed to the computer terminal (USB cable to the brain or controller) every 250ms.
  while (true) {
    if (bob.isCalibrating()) {
      printf("inertial: CALIBRATING...\n");
    } else {
      printf("inertial: rot=%.1f head=%.1f\n", bob.rotation(deg), bob.heading(deg));
    }
    fflush(stdout);

    // also on the brain, so you can tell the loop is running
    Brain.Screen.clearScreen();
    Brain.Screen.setCursor(1, 1);
    Brain.Screen.print("rot: %.1f  head: %.1f", bob.rotation(deg), bob.heading(deg));

    wait(250, msec);
  }

} 
