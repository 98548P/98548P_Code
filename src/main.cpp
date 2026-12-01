

// ---- START VEXCODE CONFIGURED DEVICES ----
// Robot Configuration:
// [Name]               [Type]        [Port(s)]
// Controller1          controller                    
// Drivetrain           drivetrain    1, 2, 3, 4, 5   
// ---- END VEXCODE CONFIGURED DEVICES ----
#include "odom.h"
#include "UI.h"
#include "functions.h"
#include "Pidbetter.h"

using namespace vex;

#include "vex.h"
#include <iostream>

using namespace std;

competition Competition;

////////////////////////////////////////////
//
//
//        MORE ROBOT CONFIGURATION
//
//                                                     
//////////////////////////////////////////// 

bool Goal = true, pnum2 = false, pnum1 = false, pnum3 = false;



int Brain_precision = 0, Console_precision = 0, Controller1_precision = 0;


////////////////////////////////////////////
//
//
//             AUTON SELECTOR
//
//                                                      
////////////////////////////////////////////


void onevent_Brain_screen_pressed_0() {
 // enterScreen(screen);
}


int onauton_autonomous_0() {
  runAuton();
  return 0;
}



////////////////////////////////////////////
//
//
//             CONTROLLER INPUT
//
//                                                      
////////////////////////////////////////////

void onevent_Controller1ButtonY_pressed_0() {
    pnum1 = !pnum1;
  Pin_lifter.set(pnum1);
}

void onevent_Controller1ButtonX_pressed_0() {
 // lookAtPoint(0,30,true);
 runFullAutoTune();
}


void onevent_Controller1ButtonR2_pressed_0() {

}


void onevent_Controller1ButtonR1_pressed_0() {

}


void onevent_Controller1ButtonR2_released_0() {

}

void onevent_Controller1ButtonA_pressed_0() {
  pnum2 = !pnum2;
  Pin_grabber.set(pnum2);
}

void onevent_Controller1ButtonB_pressed_0() {
  pnum3 = !pnum3;
  Pin_claw.set(pnum3);
}

////////////////////////////////////////////
//
//
//           MATCH CONFIGURATION
//
//                                                      
////////////////////////////////////////////


void VEXcode_driver_task() {
  // Start the driver control tasks....

RemoteControlCodeEnabled = true;



  while(Competition.isDriverControl() && Competition.isEnabled()) {this_thread::sleep_for(10);}

  return;
}

void VEXcode_auton_task() {
  // Start the auton control tasks....

  vex::task auto0(onauton_autonomous_0);
  
  while(Competition.isAutonomous() && Competition.isEnabled()) {this_thread::sleep_for(10);}
  auto0.stop();
  return;
}
 

int main() {
  vex::competition::bStopTasksBetweenModes = false;
  Competition.autonomous(VEXcode_auton_task);
  Competition.drivercontrol(VEXcode_driver_task);

  wait(15, msec);


      

  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();

  // register event handlers
  Brain.Screen.pressed(onevent_Brain_screen_pressed_0);

  Controller1.ButtonA.pressed(onevent_Controller1ButtonA_pressed_0);
  Controller1.ButtonB.pressed(onevent_Controller1ButtonB_pressed_0);
  //Drivetrain.setDriveVelocity();
  Controller1.ButtonX.pressed(onevent_Controller1ButtonX_pressed_0);
  //Controller1.ButtonUp.pressed();
  //Controller1.ButtonDown.pressed();
  //Controller1.ButtonX.pressed(PIcount);
  Controller1.ButtonY.pressed(onevent_Controller1ButtonY_pressed_0);
  randSeed();
  OUTIN.setVelocity(100,percent);
  Cascade.setVelocity(100,percent);
  //task startObom = task(startOdom);
 // enterScreen(0);
}        