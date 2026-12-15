#pragma region VEXcode Generated Robot Configuration
// Make sure all required headers are included.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>


#include "vex.h"

using namespace vex;

// Brain should be defined by default
brain Brain;


// START V5 MACROS
#define waitUntil(condition)                                                   \
  do {                                                                         \
    wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)
// END V5 MACROS


// Robot configuration code.
controller Controller1 = controller(primary);
motor MotorGroupLeftMotorA = motor(PORT11, ratio18_1, false);
motor MotorGroupLeftMotorB = motor(PORT12, ratio18_1, true);
motor_group MotorGroupLeft = motor_group(MotorGroupLeftMotorA, MotorGroupLeftMotorB);

motor MotorGroupRightMotorA = motor(PORT19, ratio18_1, true);
motor MotorGroupRightMotorB = motor(PORT20, ratio18_1, false);
motor_group MotorGroupRight = motor_group(MotorGroupRightMotorA, MotorGroupRightMotorB);

motor MotorClawPosition = motor(PORT9, ratio18_1, false);

motor MotorClaw = motor(PORT8, ratio18_1, true);

motor MotorLiftMotorA = motor(PORT5, ratio18_1, false);
motor MotorLiftMotorB = motor(PORT6, ratio18_1, true);
motor_group MotorLift = motor_group(MotorLiftMotorA, MotorLiftMotorB);

digital_out DigitalOutToggle = digital_out(Brain.ThreeWirePort.H);


// generating and setting random seed
void initializeRandomSeed(){
  int systemTime = Brain.Timer.systemHighResolution();
  double batteryCurrent = Brain.Battery.current();
  double batteryVoltage = Brain.Battery.voltage(voltageUnits::mV);

  // Combine these values into a single integer
  int seed = int(batteryVoltage + batteryCurrent * 100) + systemTime;

  // Set the seed
  srand(seed);
}



void vexcodeInit() {

  //Initializing random seed.
  initializeRandomSeed(); 
}


// Helper to make playing sounds from the V5 in VEXcode easier and
// keeps the code cleaner by making it clear what is happening.
void playVexcodeSound(const char *soundName) {
  printf("VEXPlaySound:%s\n", soundName);
  wait(5, msec);
}



// define variable for remote controller enable/disable
bool RemoteControlCodeEnabled = true;

#pragma endregion VEXcode Generated Robot Configuration

// ----------------------------------------------------------------------------
//                                                                            
//    Project:                                               
//    Author:
//    Created:
//    Configuration:        
//                                                                            
// ----------------------------------------------------------------------------

// Include the V5 Library
#include "vex.h"

// Allows for easier use of the VEX Library
using namespace vex;

// Begin project code

int LeftSpeed, RightSpeed;
double LiftInchDegree = 360 / 3; 
double MaxLiftHeight = 45;
double WheelRadius = 2;
double TrackWidth = 13.5;
double CurrentLiftPosition = 0;
bool EnableToggle = false;
bool Team = false;
bool Side = false;
bool Take = true;
bool AutoTake = true;
bool Skills = false;
bool Holding = true;
bool Started = false;   // true khi da bam A (chay auto) hoac X (lai tay)
bool RunAuto = false;   // true neu bam A

void DriveDeclaration(){
  MotorGroupLeft.setStopping(brake);
  MotorGroupLeft.stop();
  MotorGroupRight.setStopping(brake);
  MotorGroupRight.stop();
}

void LiftDeclaration(){
  MotorLift.setStopping(hold);
  MotorLift.stop();
  MotorLift.setVelocity(100, percent);
  MotorLift.setMaxTorque(100, percent);
  MotorLift.resetPosition();  
}

void ClawDeclaration(){
  MotorClaw.setVelocity(80, percent);
  MotorClaw.setMaxTorque(100, percent);
  MotorClaw.setStopping(brake);
  MotorClaw.stop();
}

void ClawPositionDeclaration(){
  MotorClawPosition.setMaxTorque(100, percent);
  MotorClawPosition.setVelocity(90, percent);
  MotorClawPosition.setStopping(hold);
  MotorClawPosition.stop();
}

void Declaration(){
  RemoteControlCodeEnabled = false;
  DriveDeclaration();
  LiftDeclaration();
  ClawDeclaration();
  ClawPositionDeclaration();
}

void Display(){
  while(1){
    Controller1.Screen.setCursor(3, 3);
    Controller1.Screen.print("73314A      ");
    wait(500, msec);
  }
}

void PreAutonomousDisplay(){
  Brain.Screen.clearScreen();
  Brain.Screen.setCursor(1, 6);
  Brain.Screen.print("PreAutonomous");
  Brain.Screen.setCursor(2, 3);
  Brain.Screen.print("AUTO: BUTTON A  |  DRIVER: BUTTON X");
}

void Calculate(){
  LeftSpeed = Controller1.Axis3.position() + Controller1.Axis1.position();
  RightSpeed = Controller1.Axis3.position() - Controller1.Axis1.position();
}

void LeftMotorController(){
  if(abs(LeftSpeed) > 2){
      MotorGroupLeft.setVelocity(LeftSpeed * 0.9, percent);
      MotorGroupLeft.spin(forward);
    }
    else{
      MotorGroupLeft.stop();
    }
}

void RightMotorController(){
  if(abs(RightSpeed) > 2){
      MotorGroupRight.setVelocity(RightSpeed * 0.9, percent);
      MotorGroupRight.spin(forward);
    }
    else{
      MotorGroupRight.stop();
    }
}

void ToggleController(){
  DigitalOutToggle.set(!EnableToggle);
  EnableToggle = !EnableToggle;
}

void ClawController(){
  if(Controller1.ButtonR1.pressing()){
    MotorClaw.spin(reverse);
  }
  else if(Controller1.ButtonR2.pressing()){
    MotorClaw.spin(forward);
  }
  else{
    MotorClaw.stop();
  }
}

void LiftController(){
  if(Controller1.ButtonL1.pressing()){
    MotorLift.spin(forward);
  }
  else if(Controller1.ButtonL2.pressing()){
    MotorLift.spin(reverse);
  }
  else{
    MotorLift.stop();
  }
}

void ClawPositionController(){
  if(Take){
    MotorClawPosition.spinFor(reverse, 450, degrees, false);
  }
  else{
    MotorClawPosition.spinFor(forward, 450, degrees, false);
  }
  Take = !Take;
}

void Controller(){
  while(1){
    Calculate();
    LeftMotorController();
    RightMotorController();
    ClawController();
    LiftController();
    wait(1, msec);
  }
}

void AutoLift(double Height){
  if(Height >= MaxLiftHeight){
    Height = MaxLiftHeight - 1;
  }
  double MotorLiftDegree = (Height - CurrentLiftPosition) * LiftInchDegree;
  CurrentLiftPosition = Height;
  MotorLift.spinFor(forward, MotorLiftDegree, degrees, true);
}

void AutoDirection(double Number){
  double MotorDirectionDegree = ((Number > 0) ? (Number - 9) : (Number + 9)) * 360 / (2 * M_PI * WheelRadius);
  MotorGroupLeft.setVelocity(60, percent);
  MotorGroupRight.setVelocity(60, percent);
  MotorGroupLeft.spinFor(forward, MotorDirectionDegree, degrees, false);
  MotorGroupRight.spinFor(forward, MotorDirectionDegree, degrees, true);
  wait(0.2, seconds);
}

void AutoTurn(double Number){
  double MotorTurnDegree = Number * TrackWidth / (2 * WheelRadius);
  MotorGroupLeft.setVelocity(90, percent);
  MotorGroupRight.setVelocity(90, percent);
  MotorGroupLeft.spinFor(forward, MotorTurnDegree, degrees, false);
  MotorGroupRight.spinFor(reverse, MotorTurnDegree, degrees, true);
  wait(0.2, seconds);
}

void AutoClawPosition(){
  MotorClawPosition.resetPosition();
  if(AutoTake){
    MotorClawPosition.spinFor(forward, 450, degrees, false);
  }
  else if(!AutoTake){
    MotorClawPosition.spinFor(reverse, 450, degrees, false);
  }
}

void AutoClaw(){
  if(Holding){
    MotorClaw.spinFor(forward, 225, degrees, false);
    Holding = false;
  }
  else if(!Holding){
    MotorClaw.spinFor(reverse, 225, degrees, false);
    Holding = true;
  }
}

void AutoToggleBlue(){
  DigitalOutToggle.set(!EnableToggle);
  EnableToggle = !EnableToggle;
  wait(0.2, seconds);
}

void AutoToggleRed(){
  DigitalOutToggle.set(!EnableToggle);
  EnableToggle = !EnableToggle;
  wait(0.2, seconds);
}

void AutoLeft(){
  AutoLift(6);
  AutoDirection(24);
  AutoTurn(-90);
  AutoDirection(24);
  AutoLift(3);
  AutoClaw();
  AutoLift(6);
  AutoDirection(-24);
  AutoTurn(45);
  AutoDirection(34);
  AutoLift(6);
  AutoClaw();
  AutoLift(12);
  AutoTurn(-130);
  AutoDirection(24);
  AutoLift(3);
  AutoClaw();
}

void AutoRight(){
  AutoLift(6);
  AutoDirection(24);
  AutoTurn(90);
  AutoDirection(24);
  AutoLift(3);
  AutoClaw();
  AutoLift(6);
  AutoDirection(-24);
  AutoTurn(-45);
  AutoDirection(34);
  AutoLift(6);
  AutoClaw();
  AutoLift(12);
  AutoTurn(130);
  AutoDirection(24);
  AutoLift(3);
  AutoClaw();
}

void AutoLeftBlue(){
  AutoToggleBlue();
  AutoLeft();
}

void AutoRightBlue(){
  AutoToggleBlue();
  AutoRight();
}

void AutoLeftRed(){
  AutoToggleRed();
  AutoLeft();
}

void AutoRightRed(){
  AutoToggleRed();
  AutoRight();
}

void AutoMatch(){
  if(Team && Side){
    AutoRightBlue();
  }
  else if(!Team && Side){
    AutoRightRed();
  }
  else if(Team && !Side){
    AutoLeftBlue();
  }
  else if(!Team && !Side){
    AutoLeftRed();
  }
}

void AutoSkill(){
  if(Team){
    AutoToggleBlue();
  }
  else if(!Team){
    AutoToggleRed();
  }
  AutoRight();
}

void ControllerDisplay(){
  while(!Started){
    Controller1.Screen.setCursor(1, 3);
    Controller1.Screen.print((Team) ? "BLUE " : "RED  ");
    Controller1.Screen.setCursor(1, 9);
    Controller1.Screen.print((Side) ? "RIGHT  " : "LEFT  ");
    Controller1.Screen.setCursor(2, 3);
    Controller1.Screen.print((Skills) ? "SKILLS  " : "AUTO    ");
    wait(100, msec);
  }
}

void Up(){
  Team = !Team;
}

void Left(){
  Side = !Side;
}

void Right(){
  Skills = !Skills;
}

void StartAuto(){
  RunAuto = true;
  Started = true;
}

void StartDriver(){
  RunAuto = false;
  Started = true;
}

void preAutonomous(void){
  // actions to do when the program starts
  Declaration();
  thread PreAutonomousDisplayThread = thread(PreAutonomousDisplay);
  thread ControllerDisplayThread = thread(ControllerDisplay);
  Controller1.ButtonB.pressed(ToggleController);
  Controller1.ButtonY.pressed(ClawPositionController);
  Controller1.ButtonUp.pressed(Up);
  Controller1.ButtonLeft.pressed(Left);
  Controller1.ButtonRight.pressed(Right);
  Controller1.ButtonA.pressed(StartAuto);
  Controller1.ButtonX.pressed(StartDriver);
  // Cho den khi bam A (chay auto) hoac X (lai tay)
  while(!Started){
    wait(20, msec);
  }
}

void autonomous(void){
  // place automonous code here
  if(Skills){
    AutoSkill();
    return;
  }
  AutoMatch();
}

// DO LIFT: hien so do cua MotorLift len dong 2 tay cam (dong 3 la chu 73314A) (cap nhat moi 0.1 s).
// Moc 0 la vi tri cua lift luc bat chuong trinh (LiftDeclaration goi resetPosition),
// nen phai ha lift xuong sat day truoc khi bat robot.
void LiftPositionDisplay(){
  while(true){
    Controller1.Screen.setCursor(2, 1);
    Controller1.Screen.print("Lift: %.0f deg     ", MotorLift.position(degrees));
    wait(100, msec);
  }
}

void userControl(void){
  Brain.Screen.clearScreen();
  thread LiftPositionDisplayThread = thread(LiftPositionDisplay);
  // place driver control in this while loop
  Controller();
}

int main(){
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  thread DisplayThread = thread(Display);

  // Choose team/side/skills, then press A to run autonomous or X to go straight to driver control.
  preAutonomous();

  if(RunAuto){
    autonomous();
  }
  userControl();
}
