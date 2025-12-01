#include "vex.h"

using namespace vex;
competition Competition;

/*---------------------------------------------------------------------------*/
/*                             VEXcode Config                                */
/*                                                                           */
/*  Before you do anything else, start by configuring your motors and        */
/*  sensors. In VEXcode Pro V5, you can do this using the graphical          */
/*  configurer port icon at the top right. In the VSCode extension, you'll   */
/*  need to go to robot-config.cpp and robot-config.h and create the         */
/*  motors yourself by following the style shown. All motors must be         */
/*  properly reversed, meaning the drive should drive forward when all       */
/*  motors spin forward.                                                     */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                             JAR-Template Config                           */
/*                                                                           */
/*  Where all the magic happens. Follow the instructions below to input      */
/*  all the physical constants and values for your robot. You should         */
/*  already have configured your motors.                                     */
/*---------------------------------------------------------------------------*/

Drive chassis(

//Pick your drive setup from the list below:
//ZERO_TRACKER_NO_ODOM
//ZERO_TRACKER_ODOM
//TANK_ONE_FORWARD_ENCODER
//TANK_ONE_FORWARD_ROTATION
//TANK_ONE_SIDEWAYS_ENCODER
//TANK_ONE_SIDEWAYS_ROTATION
//TANK_TWO_ENCODER
//TANK_TWO_ROTATION
//HOLONOMIC_TWO_ENCODER
//HOLONOMIC_TWO_ROTATION
//
//Write it here:
ZERO_TRACKER_ODOM,

//Add the names of your Drive motors into the motor groups below, separated by commas, i.e. motor_group(Motor1,Motor2,Motor3).
//You will input whatever motor names you chose when you configured your robot using the sidebar configurer, they don't have to be "Motor1" and "Motor2".

//Left Motors:
motor_group(LM1,LM2,LM3,LM4),

//Right Motors:
motor_group(RM1,RM2,RM3,RM4),

//Specify the PORT NUMBER of your inertial sensor, in PORT format (i.e. "PORT1", not simply "1"):
PORT15,

//Input your wheel diameter. (4" omnis are actually closer to 4.125"):
3.3125,

//External ratio, must be in decimal, in the format of input teeth/output teeth.
//If your motor has an 84-tooth gear and your wheel has a 60-tooth gear, this value will be 1.4.
//If the motor drives the wheel directly, this value is 1:
0.8,

//Gyro scale, this is what your gyro reads when you spin the robot 360 degrees.
//For most cases 360 will do fine here, but this scale factor can be very helpful when precision is necessary.
360,

/*---------------------------------------------------------------------------*/
/*                                  PAUSE!                                   */
/*                                                                           */
/*  The rest of the drive constructor is for robots using POSITION TRACKING. */
/*  If you are not using position tracking, leave the rest of the values as  */
/*  they are.                                                                */
/*---------------------------------------------------------------------------*/

//If you are using ZERO_TRACKER_ODOM, you ONLY need to adjust the FORWARD TRACKER CENTER DISTANCE.

//FOR HOLONOMIC DRIVES ONLY: Input your drive motors by position. This is only necessary for holonomic drives, otherwise this section can be left alone.
//LF:      //RF:    
PORT1,     -PORT2,

//LB:      //RB: 
PORT3,     -PORT4,

//If you are using position tracking, this is the Forward Tracker port (the tracker which runs parallel to the direction of the chassis).
//If this is a rotation sensor, enter it in "PORT1" format, inputting the port below.
//If this is an encoder, enter the port as an integer. Triport A will be a "1", Triport B will be a "2", etc.
PORT16,

//Input the Forward Tracker diameter (reverse it to make the direction switch):
2.2125,

//Input Forward Tracker center distance (a positive distance corresponds to a tracker on the right side of the robot, negative is left.)
//For a zero tracker tank drive with odom, put the positive distance from the center of the robot to the right side of the drive.
//This distance is in inches:
-0.5,

//Input the Sideways Tracker Port, following the same steps as the Forward Tracker Port:
1,

//Sideways tracker diameter (reverse to make the direction switch):
-2.75,

//Sideways tracker center distance (positive distance is behind the center of the robot, negative is in front):
5.5
);

int current_auton_selection = 0;
bool lock = false;
bool auto_started = false;

/**
 * Function before autonomous. It prints the current auton number on the screen
 * and tapping the screen cycles the selected auton by 1. Add anything else you
 * may need, like resetting pneumatic components. You can rename these autons to
 * be more descriptive, if you like.
 */

void pre_auton() {
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  default_constants();
}

int printAll(void) {
  while(!auto_started){
    if (colorSort.color() == red) {
      Brain.Screen.setPenColor(red);
    } else if (colorSort.color() == blue || colorSort.color() == cyan) {
      Brain.Screen.setPenColor(blue);
    } else {
      Brain.Screen.setPenColor(white);
    }
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5, 20, "JAR Template v1.2.0");
    Brain.Screen.printAt(5, 40, "Battery Percentage:");
    Brain.Screen.printAt(5, 60, "%d", Brain.Battery.capacity());
    Brain.Screen.printAt(5, 80, "Chassis Heading Reading:");
    Brain.Screen.printAt(5, 100, "%f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5, 120, "Selected Auton:");
    switch(current_auton_selection){
      case 0:
        Brain.Screen.printAt(5, 140, "My_Test");
        break;
      case 1:
        Brain.Screen.printAt(5, 140, "Back_Up");
        break;
      case 2:
        Brain.Screen.printAt(5, 140, "Tank_Odom_Test");
        break;
    }
    if(Brain.Screen.pressing()){
      while(Brain.Screen.pressing()) {}
      current_auton_selection ++;
    } else if (current_auton_selection == 3){
      current_auton_selection = 0;
    }
    task::sleep(10);
  }
  return 0;
}

/**
 * Auton function, which runs the selected auton. Case 0 is the default,
 * and will run in the brain screen goes untouched during preauton. Replace
 * drive_test(), for example, with your own auton function you created in
 * autons.cpp and declared in autons.h.
 */

void autonomous(void) {
  auto_started = true;
  switch(current_auton_selection) { 
    case 0:
      autonSkill();
      break;
    case 1:         
      back_up();
      break;
    case 2:         
      tank_odom_test();
      break;
  }
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void changeLock() {
  lock = !lock;
}

int lockSubprocess() {
  while (true) {
    if (Controller1.ButtonL1.pressing()) {
      lock = !lock;
      wait(150, msec);
    }
    wait(20, msec);
  }
  return 0;
}

void intakeSubprocess() {
  if (Controller1.ButtonR1.pressing()) {
    lowerLeftIntake.spin(forward, 100, pct);
    lowerRightIntake.spin(forward,100, pct);
    conveyorFirstLeft.spin(forward);
    conveyorFirstRight.spin(forward);
    conveyorSecond.spin(forward);
    if (lock) conveyorColorSort.stop(hold);
    else if (current_auton_selection%2 == 0) {
      if (colorSort.color() != blue && colorSort.color() != cyan) conveyorColorSort.spin(forward);
      else conveyorColorSort.spin(reverse);
    } else if (current_auton_selection%2 == 1) {
      if (colorSort.color() != red) conveyorColorSort.spin(forward);
      else conveyorColorSort.spin(reverse);
    }
  } else if (Controller1.ButtonR2.pressing()) {
    lowerLeftIntake.spin(reverse);
    lowerRightIntake.spin(reverse);
    conveyorFirstLeft.spin(reverse);
    conveyorFirstRight.spin(reverse);
    conveyorSecond.spin(reverse);
    conveyorColorSort.spin(reverse);
  } else {
    lowerLeftIntake.stop(hold);
    lowerRightIntake.stop(hold);
    conveyorFirstLeft.stop(hold);
    conveyorFirstRight.stop(hold);
    conveyorSecond.stop(hold);
    conveyorColorSort.stop(hold);
  }
  wait(20, msec);
}

void pivotSubprocess( void ) {
  if (Controller1.ButtonA.pressing()) {
    lowerPneumatic.set(!lowerPneumatic.value());
    wait(300, msec);
  }
  if (Controller1.ButtonB.pressing()) {
    upperPneumatic.set(!upperPneumatic.value());
    wait(300, msec);
  }
}

void usercontrol(void) {
  // User control code here, inside the loop
  while (1) {
    chassis.control_arcade();
    intakeSubprocess();
    pivotSubprocess();
    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

int compMain() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    //usercontrol();
    wait(100, msec);
  }
}

int main() {
  vex::task ws1(printAll);
  vex::task ws2(compMain);
  vex::task ws3(lockSubprocess);
}