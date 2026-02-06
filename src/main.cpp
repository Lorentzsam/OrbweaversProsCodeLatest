#include "main.h"
#include "liblvgl/llemu.h"

// -------------------------------
// CONTROLLER
// -------------------------------
pros::Controller master(pros::E_CONTROLLER_MASTER);

// -------------------------------
// PNEUMATICS
// -------------------------------
pros::adi::Pneumatics tube_piston('G', false, false);
bool tubeExtended = false;

// -------------------------------
// DRIVE MOTOR GROUPS
// -------------------------------
pros::MotorGroup left_motors({3, -11, 12});

pros::MotorGroup right_motors({15, -16, 17});
pros::MotorGroup drivetrain({3, -11, 12, 15, -16, 17});

// -------------------------------
// MECHANISM MOTORS
// -------------------------------
pros::Motor motorIntake(18);
pros::Motor motorArm(20);
pros::Motor wing(14);
bool wingForward = false;
bool wingBackward = false;

// -------------------------------
// ARM CONTROL
// -------------------------------
const int ARM_UP_DURATION   = 25;
const int ARM_KEEP_DURATION = 10;
const int ARM_DOWN_DURATION = 25;
const int ARM_UP_POWER      = -127;
const int ARM_KEEP_POWER    = -15;
const int ARM_DOWN_POWER    = 64;

// -------------------------------
// MOTOR POWER CONSTANTS
// -------------------------------
const int MAX_POWER         = 127;
const int INTAKE_POWER      = 100;
const int DRIVE_POWER       = 80;
const double RIGHT_DRIVE_SCALE = 0.8;

// -------------------------------
// CONTROL LOOP
// -------------------------------
const int CONTROL_LOOP_DELAY_MS = 20;

// -------------------------------
// AUTON CONTROL 
// -------------------------------
const double PI = 3.141592653589793;
const double WHEEL_DIAMETER_IN = 4.0;
const double WHEEL_CIRCUMFERENCE = PI * WHEEL_DIAMETER_IN;


enum ArmState {
    UP,
    KEEP,
    DOWN,   
    IDLE
};

ArmState armState = IDLE;
int armCounter = 0;

// -------------------------------
// HELPER FUNCTIONS
// -------------------------------
void stopAllMotors() {
    left_motors.move(0);
    right_motors.move(0);
    motorIntake.move(0);
    motorArm.move(0);
    wing.move(0);
}

// -------------------------------
// INITIALIZE
// -------------------------------
void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(0, "READY");
}

// -------------------------------
// AUTON
// -------------------------------
void autonomous() {
    // Test autonomous routine - tests all major functions
    
    pros::lcd::set_text(0, "AUTON TEST START");
    
    // ===============================
    // TEST 1: Intake Test
    // ===============================
    pros::lcd::set_text(1, "Test 1: Intake");
    motorIntake.move(INTAKE_POWER);
    pros::delay(1000); // Run intake for 1 second
    motorIntake.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 2: Forward Drive
    // ===============================
    pros::lcd::set_text(1, "Test 2: Forward");
    drivetrain.move(DRIVE_POWER);
    pros::delay(2000); // Drive forward for 2 seconds
    drivetrain.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 3: Backward Drive
    // ===============================
    pros::lcd::set_text(1, "Test 3: Backward");
    drivetrain.move(-DRIVE_POWER);
    pros::delay(2000); // Drive backward for 2 seconds
    drivetrain.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 4: Turn Left
    // ===============================
    pros::lcd::set_text(1, "Test 4: Turn Left");
    left_motors.move(-DRIVE_POWER);
    right_motors.move(DRIVE_POWER);
    pros::delay(1000); // Turn left for 1 second
    drivetrain.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 5: Turn Right
    // ===============================
    pros::lcd::set_text(1, "Test 5: Turn Right");
    left_motors.move(DRIVE_POWER);
    right_motors.move(-DRIVE_POWER);
    pros::delay(1000); // Turn right for 1 second
    drivetrain.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 6: Pneumatics Test
    // ===============================
    pros::lcd::set_text(1, "Test 6: Pneumatics");
    tube_piston.set_value(true); // Extend
    pros::delay(1000);
    tube_piston.set_value(false); // Retract
    pros::delay(1000);
    
    // ===============================
    // TEST 7: Wing Test
    // ===============================
    pros::lcd::set_text(1, "Test 7: Wing");
    wing.move(MAX_POWER); // Forward
    pros::delay(1000);
    wing.move(0);
    pros::delay(500);
    wing.move(-MAX_POWER); // Backward
    pros::delay(1000);
    wing.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 8: Arm Test
    // ===============================
    pros::lcd::set_text(1, "Test 8: Arm");
    motorArm.move(ARM_UP_POWER); // Up
    pros::delay(1000);
    motorArm.move(0);
    pros::delay(500);
    motorArm.move(ARM_DOWN_POWER); // Down
    pros::delay(1000);
    motorArm.move(0);
    pros::delay(500);
    
    // ===============================
    // TEST 9: Combined Action
    // ===============================
    pros::lcd::set_text(1, "Test 9: Combined");
    motorIntake.move(INTAKE_POWER);
    drivetrain.move(DRIVE_POWER);
    pros::delay(1500);
    stopAllMotors();
    
    // ===============================
    // FINISH
    // ===============================
    pros::lcd::set_text(0, "AUTON TEST COMPLETE");
    pros::lcd::set_text(1, "All tests finished");
    stopAllMotors();
}


// -------------------------------
// OPCONTROL
// -------------------------------
void opcontrol() {

    // ===============================
    // WAIT FOR CONTROLLER (CRITICAL)
    // ===============================
    while (!master.is_connected()) {
        stopAllMotors();
        pros::lcd::set_text(0, "WAITING FOR CONTROLLER");
        pros::delay(CONTROL_LOOP_DELAY_MS);
    }

    pros::lcd::set_text(0, "CONTROLLER CONNECTED");

    while (true) {

        // ===============================
        // CONTROLLER FAILSAFE
        // ===============================
        if (!master.is_connected()) {
            stopAllMotors();
            pros::lcd::set_text(0, "CONTROLLER LOST");
            pros::delay(CONTROL_LOOP_DELAY_MS);
            continue;
        }

        // ===============================
        // DRIVE (TANK)
        // ===============================
        int leftPower  = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightPower = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

        left_motors.move(-leftPower);
        right_motors.move(static_cast<int>(rightPower * RIGHT_DRIVE_SCALE));

        // ===============================
        // INTAKE
        // ===============================
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            motorIntake.move(INTAKE_POWER);
        }
        else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
            motorIntake.move(-INTAKE_POWER);
        }
        else {
            motorIntake.move(0);
        }

        // ===============================
        // TUBE TOGGLE
        // ===============================
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
            tubeExtended = !tubeExtended;
        }
        tube_piston.set_value(tubeExtended);

        // ===============================
        // WING TOGGLE
        // ===============================
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
            wingForward = !wingForward;
            wingBackward = false; // Ensure only one direction is active
        }
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
            wingBackward = !wingBackward;
            wingForward = false; // Ensure only one direction is active
        }
        
        // Apply wing motor power based on state
        if (wingForward) {
            wing.move(MAX_POWER);
        }
        else if (wingBackward) {
            wing.move(-MAX_POWER);
        }
        else {
            wing.move(0);
        }

        // ===============================
        // ARM AUTO TRIGGER
        // ===============================
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
            armState = UP;
            armCounter = 0;
        }

        // ===============================
        // ARM CONTROL (SINGLE OWNER)
        // ===============================
        armCounter++;

        switch (armState) {

            case UP:
                motorArm.move(ARM_UP_POWER);
                if (armCounter > ARM_UP_DURATION) {
                    armState = KEEP;
                    armCounter = 0;
                }
                break;

            case KEEP:
                motorArm.move(ARM_KEEP_POWER);
                if (armCounter > ARM_KEEP_DURATION) {
                    armState = DOWN;
                    armCounter = 0;
                }
                break;

            case DOWN:
                motorArm.move(ARM_DOWN_POWER);
                if (armCounter > ARM_DOWN_DURATION) {
                    armState = IDLE;
                    armCounter = 0;
                }
                break;

            case IDLE:
                if (master.get_digital(pros::E_CONTROLLER_DIGITAL_X)) {
                    motorArm.move(ARM_UP_POWER);
                }
                else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_Y)
                      || master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
                    motorArm.move(ARM_DOWN_POWER);
                }
                else {
                    motorArm.move(0);
                }
                break;
        }

        pros::delay(CONTROL_LOOP_DELAY_MS);
    }
}
