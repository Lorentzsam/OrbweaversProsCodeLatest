#include "main.h"

// Minimal test program to verify compilation
pros::Controller master(pros::E_CONTROLLER_MASTER);

void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(0, "TEST");
}

void autonomous() {
    // Simple test
}

void opcontrol() {
    while (true) {
        pros::delay(20);
    }
}
