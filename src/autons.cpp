#include "vex.h"

/**
 * Resets the constants for auton movement.
 * Modify these to change the default behavior of functions like
 * drive_distance(). For explanations of the difference between
 * drive, heading, turning, and swinging, as well as the PID and
 * exit conditions, check the docs.
 */

void default_constants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.set_drive_constants(12, 1.5, 0, 10, 0);
  chassis.set_heading_constants(12, .4, 0, 1, 0);
  chassis.set_turn_constants(8, .4, .03, 3, 15);
  chassis.set_swing_constants(12, .3, .001, 2, 15);

  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1.5, 25, 2000);
  chassis.set_turn_exit_conditions(1, 25, 3000);
  chassis.set_swing_exit_conditions(1, 25, 3000);
}

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 10;
  chassis.drive_max_voltage = 8;
  chassis.drive_min_voltage = 0;
  chassis.turn_max_voltage = 6;
  chassis.drive_settle_error = 2.0;
  chassis.drive_settle_time = 250;
  chassis.turn_settle_error = 2;
  chassis.turn_settle_time = 250;
  chassis.drive_kp = 2.0;
  chassis.turn_kp= 0.6;
  chassis.turn_kd= 5;
  chassis.drive_kd=12;
}

void pivotSubprocess(int mode) {
  if (mode == 1) {
    lowerPneumatic.set(!lowerPneumatic.value());
  }
  if (mode == 2) {
    upperPneumatic.set(!upperPneumatic.value());
  }
}

void intakeSubprocess(int mode, bool lock) {
  if (mode == 1) {
    lowerLeftIntake.spin(forward);
    lowerRightIntake.spin(forward);
    conveyorFirstLeft.spin(forward);
    conveyorFirstRight.spin(forward);
    conveyorSecond.spin(forward);
    if (lock) conveyorColorSort.stop(hold);
    else conveyorColorSort.spin(forward);
  } else if (mode == -1) {
    lowerLeftIntake.spin(reverse);
    lowerRightIntake.spin(reverse);
    conveyorFirstLeft.spin(reverse);
    conveyorFirstRight.spin(reverse);
    conveyorSecond.spin(reverse);
    conveyorColorSort.spin(reverse);
  } else if (mode == 0) {
    lowerLeftIntake.stop(hold);
    lowerRightIntake.stop(hold);
    conveyorFirstLeft.stop(hold);
    conveyorFirstRight.stop(hold);
    conveyorSecond.stop(hold);
    conveyorColorSort.stop(hold);
  }
}

/**
 * The expected behavior is to return to the start position.
 */

void drive_test(){
  chassis.drive_distance(6);
  chassis.drive_distance(12);
  chassis.drive_distance(18);
  chassis.drive_distance(-36);
}

void my_test() {
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.drive_distance(24);
  chassis.turn_to_angle(270);
  chassis.drive_distance(24);
  chassis.turn_to_point(0, 0);
  chassis.drive_to_point(0, 0);
  chassis.turn_to_angle(0);
}

/**
 * Should swing in a fun S shape.
 */

void swing_test(){
  chassis.left_swing_to_angle(90);
  chassis.right_swing_to_angle(0);
}

void full_test(){
  chassis.drive_distance(24);
  chassis.turn_to_angle(-45);
  chassis.drive_distance(-36);
  chassis.right_swing_to_angle(-90);
  chassis.drive_distance(24);
  chassis.turn_to_angle(0);
}

void odom_test(){
  chassis.set_coordinates(0, 0, 0);
  while(1){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5,20, "X: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "ForwardTracker: %f", chassis.get_ForwardTracker_position());
    Brain.Screen.printAt(5,100, "SidewaysTracker: %f", chassis.get_SidewaysTracker_position());
    task::sleep(20);
  }
}

void tank_odom_test(){
  chassis.set_coordinates(0, 0, 0);
  chassis.turn_to_point(24, 24);
  chassis.drive_to_point(24,24);
  chassis.drive_to_point(0,0);
  chassis.turn_to_angle(0);
}

void back_up() {
  odom_constants();
  chassis.set_coordinates(0,0,0);
  chassis.drive_distance(24);
  chassis.drive_max_voltage = 16;
  wait(1,sec);
  chassis.drive_distance(-48);
}

void autonSkill() {
  odom_constants();
  chassis.set_coordinates(0,0,0);
  pivotSubprocess(2);
  pivotSubprocess(1);
  intakeSubprocess(1, true);
  chassis.drive_to_point(0, 27.35);
  //chassis.drive_distance(38);
  
  chassis.turn_to_angle(90);
  intakeSubprocess(1, true);
  chassis.drive_distance(3.75);
  //chassis.drive_distance(-4);
  //chassis.drive_distance(4);
  wait(2, sec);
  chassis.drive_distance(-3.5);
  intakeSubprocess(0, true);
  
  chassis.turn_to_angle(-86);
  pivotSubprocess(1);
  chassis.drive_distance(20);
  intakeSubprocess(1, false);
  wait(3, sec);
  chassis.drive_distance(-7);
  intakeSubprocess(0, true);
  //begins going for the second match load tube
  chassis.turn_to_angle(180);
  chassis.drive_distance(18.5);
  intakeSubprocess(-1, true);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(41);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(41);
  intakeSubprocess(0, true);
  chassis.turn_to_angle(0);
  pivotSubprocess(1);
  intakeSubprocess(1, true);
  chassis.drive_distance(23.75);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(11.5);
  wait(2, sec);
  chassis.drive_distance(-5);
  intakeSubprocess(0, true);
  chassis.turn_to_angle(90);
  pivotSubprocess(1);
  chassis.drive_distance(20);
  intakeSubprocess(1, false);
  wait(3, sec);
  chassis.drive_distance(-10);
  intakeSubprocess(0, true);
  //going for the third match load tube
  chassis.turn_to_angle(180);
  chassis.drive_distance(47.25);
  chassis.turn_to_angle(180);
  chassis.drive_distance(47.25);
  pivotSubprocess(1);
  intakeSubprocess(1, true);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(17);
  wait(2, sec);
  chassis.drive_distance(-5);
  intakeSubprocess(0, true);
  pivotSubprocess(1);
  chassis.turn_to_angle(93);
  chassis.drive_distance(18);
  intakeSubprocess(1, false);
  wait(3, sec);
  chassis.drive_distance(-5);
  intakeSubprocess(0, true);
  //going for the fourth match load tube
  chassis.turn_to_angle(0);
  chassis.drive_distance(15);
  chassis.turn_to_angle(90);
  chassis.drive_distance(80);
  chassis.turn_to_angle(180);
  chassis.drive_distance(19.5);
  pivotSubprocess(1);
  intakeSubprocess(1, true);
  chassis.turn_to_angle(90);
  chassis.drive_distance(15);
  wait(2, sec);
  chassis.drive_distance(-5);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(20);
  intakeSubprocess(1, false);
  wait(3, sec);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(-130);
  chassis.drive_distance(-20);
  chassis.turn_to_angle(-180);
  chassis.drive_distance(-50);
}

  //going for the fourth match load tube
  /*chassis.turn_to_angle(0);
  chassis.drive_distance(15);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(80);
  pivotSubprocess(1);
  intakeSubprocess(1, true);
  chassis.turn_to_angle(180);
  chassis.drive_distance(20);
  chassis.turn_to_angle(90);
  chassis.drive_distance(10);
  wait(2, sec);
  chassis.drive_distance(-5);



  /*chassis.turn_to_angle(-145);
  chassis.drive_distance(10);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(40);
  chassis.turn_to_angle(-45);
  chassis.drive_distance(7);
  intakeSubprocess(1, false);
  pivotSubprocess(1);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(10);
  wait(1, sec);
  intakeSubprocess(0, true);
  chassis.drive_distance(-5);
  pivotSubprocess(1);
  chassis.turn_to_angle(90);
  chassis.drive_distance(15);
  intakeSubprocess(1, false);
  wait(1, sec);*/


  /*odom_constants();
  chassis.set_coordinates(0,0,0);
  //pivotSubprocess(2);
  chassis.drive_to_point(0,29);
  chassis.turn_to_angle(90);
  
  chassis.drive_distance(25.5);
  chassis.turn_to_angle(90);
  chassis.drive_distance(1);
  pivotSubprocess(1);
  intakeSubprocess(1, true);
  wait(3, sec);
  intakeSubprocess(0, false);
  pivotSubprocess(1);
  chassis.drive_distance(-1);
  wait(0.5, sec);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(17.5);
  intakeSubprocess(1, false);
  wait(3, sec);
  intakeSubprocess(0, true);*/