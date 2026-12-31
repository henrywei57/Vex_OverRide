#pragma once

#include "utility/pid_control.h"
#include "robot-config.h"
#include "main.h"
#include "iostream"
#include "botcontrol.h"
#include "autons/auton_functions.h"

double newTurnVelocity;

namespace auton {

    void driveVelocity(double leftPct, double rightPct) {
        double scale = 100.0 / fmax(100.0, fmax(fabs(leftPct), fabs(rightPct)));
        leftPct *= scale;
        rightPct *= scale;
        leftmo.spin(fwd, to_volt(leftPct), volt);
        rightmo.spin(fwd, to_volt(rightPct), volt);
    }
    


    // tracking wheel (odomV) diameter in inches: change this if your wheel isn't 2"
    const double trackingWheelDiameter = 2.0;
    // inches the tracking wheel reads per radian of turning (wheel is off-center).
    // run measureTrackingOffset() and paste its number here.
    const double trackingWheelOffset = 0.0;

    // spin in place one full turn and report how much the tracking wheel "drove"
    void measureTrackingOffset(){
        double startDeg = odomV.position(degrees);
        double startHeading = bob.rotation(degrees);
        turnToAngle(startHeading + 360, 100, 4000);
        wait(300, msec);
        double wheelIn = (odomV.position(degrees) - startDeg) * M_PI * trackingWheelDiameter / 360.0;
        double turnedRad = (bob.rotation(degrees) - startHeading) * M_PI / 180.0;
        printf("tracking wheel read %.2fin during %.1fdeg turn -> trackingWheelOffset = %.3f\n",
               wheelIn, turnedRad * 180.0 / M_PI, wheelIn / turnedRad);
    }

    // set true to print what the PID is doing every 50ms (for tuning only)
    bool traceDrive = false;

    void driveAndTurn(double tiles, double angle, double linearMaxVelocity, double turnMaxVelocity, double timeoutMs, double MOE){
        double targetInches = tiles * 24.0;
        double inchesPerDegree = M_PI * trackingWheelDiameter / 360.0;
        double initDegree = odomV.position(degrees);
        double initHeadingRad = bob.rotation(degrees) * M_PI / 180.0;

        // everything in inches now: kP = % power per inch of error
        // kP, kI, kD, margin(in), settle loops, kI only within this many in, timeout
        PIDControl drivePID(5.0, 0.05, 22.0, 0.5, 10, 3, 5000);
        const double minDrivePower = 10; // % needed to actually move the robot (tune this)
        PIDControl rotateToPID(0.9, 0.03, 10.0, 1, 10, 10, 5000);

        double driveDir = targetInches >= 0 ? 1 : -1;
        double overshoot = 0; // furthest past the target distance, in inches

        int loopCount = 0;
        timer timeout;
        while(timeout.time(msec) <= timeoutMs && (!drivePID.reachedGoal() || !rotateToPID.reachedGoal())) {
            double turnedRad = bob.rotation(degrees) * M_PI / 180.0 - initHeadingRad;
            // remove the part of the wheel reading that came from turning, not driving
            double traveledInches = (odomV.position(degrees) - initDegree) * inchesPerDegree
                                    - trackingWheelOffset * turnedRad;
            double error = targetInches - traveledInches;
            overshoot = fmax(overshoot, -error * driveDir);
            drivePID.computeFromError(error, 5);
            double newLinearVelocity = drivePID.getValue();
            newLinearVelocity = fmax(-linearMaxVelocity, fmin(linearMaxVelocity, newLinearVelocity));
            // keep enough power to finish the last bit instead of stalling short
            if (fabs(error) > 0.5 && fabs(newLinearVelocity) < minDrivePower) {
                newLinearVelocity = (error > 0 ? 1 : -1) * minDrivePower;
            }

            // safety: tracking wheel not reading while we push hard -> stop
            if (timeout.time(msec) > 500 && fabs(traveledInches) < 0.5 && fabs(newLinearVelocity) > 40) {
                printf("driveAndTurn ABORT: tracking wheel (odomV) not reading\n");
                break;
            }

            double rotateError = angle - bob.rotation(deg);
            rotateToPID.computeFromError(rotateError, 5);
            newTurnVelocity = rotateToPID.getValue();
            newTurnVelocity = fmax(-turnMaxVelocity, fmin(turnMaxVelocity, newTurnVelocity));
            // once the drive is basically done, don't let the last degree or two crawl
            const double minTurnPower = 12;
            if (fabs(error) < 1 && fabs(rotateError) > 1 && fabs(newTurnVelocity) < minTurnPower) {
                newTurnVelocity = (rotateError > 0 ? 1 : -1) * minTurnPower;
            }

            double finalLeftVelocity = newLinearVelocity + newTurnVelocity;
            double finalRightVelocity = newLinearVelocity - newTurnVelocity;
            driveVelocity(finalLeftVelocity, finalRightVelocity);

            if (traceDrive && loopCount % 10 == 0) {
                printf("  t=%4.0f driveErr=%6.2f turnErr=%6.1f drivePwr=%6.1f turnPwr=%6.1f\n",
                       timeout.time(msec), error, rotateError, newLinearVelocity, newTurnVelocity);
            }
            loopCount++;

            task::sleep(5);
        }
        leftmo.stop(brake);
        rightmo.stop(brake);
        double finalInches = (odomV.position(degrees) - initDegree) * inchesPerDegree
                             - trackingWheelOffset * (bob.rotation(degrees) * M_PI / 180.0 - initHeadingRad);
        printf("driveAndTurn %.1fin @%.0fdeg -> drove=%.1fin overshoot=%.1fin heading=%.1f time=%.0fms %s\n",
               targetInches, angle, finalInches, overshoot, bob.rotation(degrees), timeout.time(msec),
               (drivePID.reachedGoal() && rotateToPID.reachedGoal()) ? "SETTLED"
               : drivePID.reachedGoal() ? "TIMED OUT (turn)" : "TIMED OUT (drive)");
    }

    void turnToAngle(double angle, double MaxVelocity, double timeoutMs){
        // kP, kI, kD, margin(deg), settle loops, kI only within this many deg, timeout
        PIDControl rotateToPID(0.9, 0.03, 10.0, 1, 10, 10, 5000);
        const double minTurnPower = 12; // % needed to actually move the robot (tune this)

        double startAngle = bob.rotation(degrees);
        double turnDir = (angle - startAngle) >= 0 ? 1 : -1;
        double overshoot = 0; // furthest the robot went past the target

        timer timeout;
        while(timeout.time(msec) <= timeoutMs && !rotateToPID.reachedGoal()){
            double error = angle - bob.rotation(degrees);
            overshoot = fmax(overshoot, -error * turnDir);
            rotateToPID.computeFromError(error, 5);
            double newTurnVelocity = rotateToPID.getValue();
            newTurnVelocity = fmax(-MaxVelocity, fmin(MaxVelocity, newTurnVelocity));
            // keep enough power to fix small errors instead of stalling
            if (fabs(error) > 1 && fabs(newTurnVelocity) < minTurnPower) {
                newTurnVelocity = (error > 0 ? 1 : -1) * minTurnPower;
            }
            driveVelocity(newTurnVelocity, -newTurnVelocity);
            
            task::sleep(5);
        }
        leftmo.stop(brake);
        rightmo.stop(brake);
        printf("turnToAngle %.0f->%.0f final=%.1f overshoot=%.1f time=%.0fms %s\n",
               startAngle, angle, bob.rotation(degrees), overshoot, timeout.time(msec),
               rotateToPID.reachedGoal() ? "SETTLED" : "TIMED OUT");
    }

    // void driveVelocity(double leftPct, double rightPct){
    //     double scale = 100.0 / fmax(100.0, fmax(fabs(leftPct), fabs(rightPct)));
    //     leftPct *= scale;
    //     rightPct *= scale;
    //     leftmo.spin(fwd, to_volt(leftPct), volt);
    //     rightmo.spin(fwd, to_volt(rightPct), volt);
    // }

    void setHeading(int degree){
        bob.setHeading(degree, degrees);
    }

    void suk(int speed){
        intas.spin(fwd, speed, pct);
    }

    void unsuk(int speed){
        intas.spin(reverse, speed, pct);
    }

    // spin the intake forward at `volts` until the torque spikes (it hit something), then hold.
    // torqueNm: spike threshold per motor (tune: watch the printout while it runs free vs. jammed)
    // returns true if a spike was seen, false if it timed out
    bool sukUntilTorqueSpike(double volts, double torqueNm, double timeoutMs){
        const int ignoreStartMs = 150; // skip the startup current surge
        const int loopsNeeded = 3;     // spike must last this many loops (15ms) to count
        int spikeLoops = 0;
        bool spiked = false;

        intas.spin(fwd, volts, volt);
        timer t;
        while (t.time(msec) < timeoutMs) {
            double torque = fmax(inta1.torque(Nm), inta2.torque(Nm));
            if (t.time(msec) > ignoreStartMs && torque >= torqueNm) {
                spikeLoops++;
                if (spikeLoops >= loopsNeeded) { spiked = true; break; }
            } else {
                spikeLoops = 0;
            }
            task::sleep(5);
        }
        intas.stop(hold);
        printf("sukUntilTorqueSpike %.1fV -> %s torque=%.2fNm time=%.0fms\n",
               volts, spiked ? "SPIKE" : "TIMED OUT",
               fmax(inta1.torque(Nm), inta2.torque(Nm)), t.time(msec));
        return spiked;
    }

    void drive(double tiles, double linearMaxVelocity, double timeoutMs){
        double distanceDegree = tiles * (24.0 / 1.0) * (1.0 / (M_PI * 3.5 )) * (60.0 / 1.0) * (1.0 / 48.0) * (360.0 / 1.0);
        double initLeftMotorDegree = leftmo.position(degrees);
        double initRightMotorDegree = rightmo.position(degrees);
        
        PIDControl drivePID(0.09, 0, 0, 3, 10, 5000);
        
        timer timeout;
        while(timeout.time(msec) <= timeoutMs && !drivePID.reachedGoal()) {
            double currentLeftMotorDegree = leftmo.position(degrees);
            double currentRightMotorDegree = rightmo.position(degrees);
            double leftTraveledDegree = currentLeftMotorDegree - initLeftMotorDegree;
            double rightTraveledDegree = currentRightMotorDegree - initRightMotorDegree;
            double averageTraveledDegree = (leftTraveledDegree + rightTraveledDegree) / 2;
            double error = distanceDegree - averageTraveledDegree;
            drivePID.computeFromError(error, 5);
            double newLinearVelocity = drivePID.getValue();
            newLinearVelocity = fmax(-linearMaxVelocity, fmin(linearMaxVelocity, newLinearVelocity));
            
            driveVelocity(newLinearVelocity, newLinearVelocity);
            
            task::sleep(5);
        }
        leftmo.stop();
        rightmo.stop();
    }
}
