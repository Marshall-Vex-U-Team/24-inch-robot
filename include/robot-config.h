using namespace vex;

extern brain Brain;

extern controller Controller1;

extern motor RM1;
extern motor RM2;
extern motor RM3;
extern motor RM4;
extern motor LM1;
extern motor LM2;
extern motor LM3;
extern motor LM4;

extern motor lowerLeftIntake;
extern motor lowerRightIntake;

extern motor conveyorFirstLeft;
extern motor conveyorFirstRight;

extern motor conveyorSecond;
extern motor conveyorColorSort;

extern digital_out lowerPneumatic;
extern digital_out upperPneumatic;

extern optical colorSort;


//To set up a motor called LeftFront here, you'd use
//extern motor LeftFront;

//To set up a digital out called NameOfOutput here, you'd use
//extern digital_out NameOfOutput;

//Add your devices below, and don't forget to do the same in robot-config.cpp:

void  vexcodeInit( void );