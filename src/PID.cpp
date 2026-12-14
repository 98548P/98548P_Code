#include "vex.h"

motor leftA(PORT6, ratio6_1, false);
motor leftB(PORT4, ratio6_1, false);
motor rightA(PORT10, ratio6_1, true);
motor rightB(PORT9, ratio6_1, true);

motor_group LeftDrive(leftA, leftB);
motor_group RightDrive(rightA, rightB);

inertial InertialSensor(PORT7);

float drive_kP = 0.048;
float drive_kI = 0.006;
float drive_kD = 0.01;
   
float turn_kP = 0.39;
float turn_kI = 0.0040;
float turn_kD = 0.00;

float prevDriveError = 0;
float driveIntegral = 0;
float driveDerivative = 0.0;
int uppies = 0;
float krisdeltaruneistheroaringknight;
float turningError = 0;
float turnIntegral = 0;
float turnDerivative = 0;
float turnPrevError = 0;

void resetMotors() {
  leftA.setPosition(0,degrees);
  leftB.setPosition(0,degrees);
  rightA.setPosition(0,degrees);
  rightB.setPosition(0,degrees);
}

float turnError(float target, float current) {
  float error = target - current;

  while (error > 180) error -= 360;
  while (error < -180) error += 360;

  return error;
}

float slew(float power, float prevPower, float error, float distance) {
  float bigdaddyvariable;
  if (power > prevPower + 100 && std::round(error) == distance) bigdaddyvariable = prevDriveError + 100;
  else if (power < prevPower - 100 && std::round(error) == distance) bigdaddyvariable = prevDriveError - 100;
  else bigdaddyvariable = power;





  /*
  if (fabs(prevPower - power) > 5 ) bigdaddyvariable = prevPower + (5 * signNumber(power));
  else bigdaddyvariable = power;
  */
  return bigdaddyvariable;
}

const float trackingWheelDiameter = 2.75; // inches

float inchesToTrackingDegrees(float inches) {
  float circumference = M_PI * trackingWheelDiameter;
  return (inches / circumference) * 360.0;
}


double drivePID(float input)
{
  if (uppies == 0) {
  uppies++;
  krisdeltaruneistheroaringknight = input;
  }
  float error = input;
  float power;
  float prevPower;

  driveIntegral += error;

  if (driveIntegral > 100) driveIntegral = 100;
  if (driveIntegral < -100) driveIntegral = -100;

  driveDerivative = (error - prevDriveError);
  prevDriveError = error;

  power = slew((error*drive_kP) + (driveIntegral*drive_kI) + (driveDerivative*drive_kD), prevPower, input, krisdeltaruneistheroaringknight);
  prevPower = power;

  if (power > 100) power = 100;
  if (power < -100) power = -100;


  return power;
}



double turnPID(float turnAngle) {
  float power;


  turningError = turnAngle;

  turnIntegral += turningError;

  if (turnIntegral > 100) turnIntegral = 100;
  if (turnIntegral < -100) turnIntegral = -100;

  turnDerivative = (turningError - turnPrevError);
  turnPrevError = turningError;

  power = (turningError*turn_kP) + (turnIntegral*turn_kI) + (turnDerivative*turn_kD);

  if (power > 100) power = 100;
  if (power < -100) power = -100;


  return power;
}

void resetPID(){
  prevDriveError = 0;
  driveIntegral = 0;
  turningError = 0;
  turnIntegral = 0;
  driveDerivative = 0;
  driveIntegral = 0;
  turnPrevError = 0;
}


void turnToHeading(float targetHeading) {
  float error, prevError, power;
  float integral = 0;
  integral = 0;
  prevError = 0;
  float derivative = 6;
  error = 6;
  while (fabs(error) > 0.5 or fabs(derivative) > 2) {
    error = turnError(targetHeading, InertialSensor.heading(degrees));
    if (fabs(error) < 20) {
      integral += error;
    } else {
      integral *= 0.9; // Slows down the integral rather than just resseting it 
    }
    if (integral > 300) integral = 300;
    if (integral < -300) integral = -300;
    derivative = (error - prevError);
    prevError = error;
    power = error*turn_kP + integral*turn_kI + derivative*turn_kD;
    if (power > 100) power = 100;
    if (power < -100) power = -100;
    // Minimum power to prevent stalling
    if (fabs(error) > 3 && fabs(power) < 5) {
      power = (power > 0) ? 5 : -5;
    }
    LeftDrive.spin(forward, power, percent);
    RightDrive.spin(reverse, power, percent);
    wait(15,msec);
  }
  Drivetrain.stop(brake);
}


void PIDturn(double goal) {
RemoteControlCodeEnabled = false;
  resetPID();
  double headingError;

  while(1){

  headingError = turnError(goal, InertialSensor.heading(degrees));


  double turnPower = turnPID(headingError);

  if( (fabs(turningError) <= 1) && (fabs(turnDerivative) < 0.1)) {
    Drivetrain.stop();
    break;
    return;
  }

  
  RightDrive.spin(vex::reverse, (turnPower), percent);
  LeftDrive.spin(vex::forward, (turnPower), percent);

wait(20, msec);
  }
  RemoteControlCodeEnabled = true;
}

void PIDdrive(double goal) {
  resetPID();
  RemoteControlCodeEnabled = false;
  resetPID();
  double absoluteHeading = InertialSensor.heading(degrees);
  double absoluteWheel = forwardWheel.position(deg);
  double headingError;
  




  while(1){

    double d = inchesToTrackingDegrees(goal - forwardWheel.position(deg));

    
    headingError = absoluteHeading - InertialSensor.heading(degrees);

    while (headingError > 180) headingError -= 360;
    while (headingError < -180) headingError += 360;

    




  

  double drivePower = drivePID(d);
  double turnPower = turnPID(headingError);

  if( (fabs(prevDriveError) < 0.5) && (fabs(driveDerivative) < 0.5)){
    LeftDrive.stop();
    RightDrive.stop();
    break;
    return;
  }

  RightDrive.spin(forward, (drivePower - turnPower), percent);
  LeftDrive.spin(forward, (drivePower + turnPower), percent);

  wait(20, msec);
  }
  RemoteControlCodeEnabled = true;
}

