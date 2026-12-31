#pragma once
namespace auton {
    extern double sped;
    extern double turnSped;
    extern double marginOfErrorForTurning;
    double heading_convert(double heading);
    extern bool traceDrive;
    void driveAndTurn(double tiles, double angle, double linearMaxVelocity = 100, double turnMaxVelocity = 100, double timeoutMs = 2500, double MOE = 2);
    void measureTrackingOffset();
    void turnToAngle(double angle, double MaxVelocity = 100, double timeoutMs = 1500);
    void driveVelocity(double leftPct, double rightPct);
    void turn(float turn_degree);
    void setHeading(int degree);
    void suk(int speed);
    void unsuk(int speed);
    bool sukUntilTorqueSpike(double volts = 8, double torqueNm = 0.6, double timeoutMs = 2000);
    extern double fwdspd;
    void armmovement(double angle, double MaxVelocity = 100, double timeoutMs = 1500);
    void drive(double tiles, double linearMaxVelocity = 100, double turnMaxVelocity = 100, double timeoutMs = 1500, double MOE = 2);
}