#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen.
// Radio in 4.
brain Brain;

controller Controller1 = controller(primary);

motor LM1 = motor(PORT11, ratio6_1, true);
motor LM2 = motor(PORT12, ratio6_1, false);
motor LM3 = motor(PORT13, ratio6_1, true);
motor LM4 = motor(PORT14, ratio6_1, false);
motor RM1 = motor(PORT17, ratio6_1, false);
motor RM2 = motor(PORT18, ratio6_1, true);
motor RM3 = motor(PORT19, ratio6_1, false);
motor RM4 = motor(PORT20, ratio6_1, true);

motor lowerLeftIntake = motor(PORT1, ratio36_1, false);
motor lowerRightIntake = motor(PORT2, ratio36_1, true);

motor conveyorFirstLeft = motor(PORT3, ratio6_1, false);
motor conveyorFirstRight = motor(PORT4, ratio6_1, true);

motor conveyorSecond = motor(PORT5, ratio18_1, true);
motor conveyorColorSort = motor(PORT6, ratio18_1, false);

digital_out lowerPneumatic = digital_out(Brain.ThreeWirePort.A);
digital_out upperPneumatic = digital_out(Brain.ThreeWirePort.B);

optical colorSort = optical(PORT7);

//The motor constructor takes motors as (port, ratio, reversed), so for example
//motor LeftFront = motor(PORT1, ratio6_1, false);

//The digital out constructor takes outputs as (TWPort),  so for example
// digital_out NameOfOuput = digital_out(Brain.ThreeWirePort.A);

//Add your devices below, and don't forget to do the same in robot-config.h:

void vexcodeInit( void ) {
  // nothing to initialize
  RM1.setVelocity(100, percent);
  RM2.setVelocity(100, percent);
  RM3.setVelocity(100, percent);
  RM4.setVelocity(100, percent);
  LM1.setVelocity(100, percent);
  LM2.setVelocity(100, percent);
  LM3.setVelocity(100, percent);
  LM4.setVelocity(100, percent);

  RM1.setStopping(hold);
  RM2.setStopping(hold);
  RM3.setStopping(hold);
  RM4.setStopping(hold);
  LM1.setStopping(hold);
  LM2.setStopping(hold);
  LM3.setStopping(hold);
  LM4.setStopping(hold);

  lowerLeftIntake.setVelocity(100, percent);
  lowerRightIntake.setVelocity(100, percent);

  conveyorFirstLeft.setVelocity(100, percent);
  conveyorFirstRight.setVelocity(100, percent);
  conveyorSecond.setVelocity(100, percent);
  conveyorColorSort.setVelocity(100, percent);
  
  lowerPneumatic.set(false);

  chassis.Gyro.calibrate();
  while (chassis.Gyro.isCalibrating()) wait(20, msec);
}