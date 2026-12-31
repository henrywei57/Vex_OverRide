#include "robot-config.h"
#include "autons/auton.h"
#include "main.h"
#include "autons/auton_functions.h"
#include "other_function.h"
using namespace vex;
using namespace auton;


void redfffffilter() {
    while (true) {
        // int hue = colorseancor.hue();  
        // if (hue < 30 && hue>0&&colorseancor.objectDetectThreshold()) {  
            // wait(200, msec);  
            // intas.stop(hold);  
            // con.rumble("-");
            // wait(100, msec);  
            // suk(100);
        // }
        wait(10, msec);  
    }
}



void bluefffffilter() {
    while (true) {
        // int hue = colorseancor.hue();  
        // if (hue < 300 && hue>80&&colorseancor.objectDetectThreshold()) {  
            // wait(200, msec);  
            // intas.stop(hold);  
            // con.rumble("-");
            // wait(100, msec);  
            // suk(100);
        // }
        wait(10, msec);  
    }
}



bool doIWantItToGoToArm = false;

void reves() {
    while(1){
    while (doIWantItToGoToArm) { 
        suk(90); 

        
        // if (aaasssddd.objectDistance(inches) < 1.3) {
            // inta1.setPosition(0,degrees);
            // inta1.spinToPosition(95,degrees);
            // inta2.spin(fwd,80,pct);
            // inta1.spin(reverse, 100, pct);
            // wait(775, msec);
            // inta1.stop(brake);    
            // doIWantItToGoToArm = false;     
        // }

        wait(10, msec); 
    }
    wait(10, msec); 
    }
}



/*
driveAndTurn(distance, angle, max linear velocity, max turning velocity, stop time, margine of error)
turnToAngle(angle, max turning velocity, stop time, margine of error)
suk(speed)
unsuk(speed)
doIWantItToGoToArm = 1 / turn on redirect
*/


int currStateAuto = 0;
int statesAuto[3] = {35, 180, 0};  // Removed unnecessary '-0'
int targetAuto = 0;

double errorAuto;

void spinToPlaceAuto() {
    double kpAuto = 0.8;
    // errorAuto = targetAuto - lb.position(deg);

    if (abs(errorAuto) < 10) { 
        // arm.stop(hold);  // Use hold mode to prevent falling
        return;
    }

    double velo = kpAuto * errorAuto;
    // arm.spin(fwd, -velo, pct);
}



void nextStateForAuto(){
    currStateAuto += 1;
    if(currStateAuto == 3){
        currStateAuto = 0;
    }
    targetAuto = statesAuto[currStateAuto];
}

void score(){
    currStateAuto = 2;
    targetAuto = statesAuto[currStateAuto];
}


void heyheyhey(){
    currStateAuto = 2;
    targetAuto = 180;
}

void setTarget(double target){
    targetAuto = target;
}


void initializeArmAuto(){
    vex::thread armMoveThread([]{
        while(true){
            spinToPlaceAuto();
            wait(20, msec);  // Slightly increased wait time for stability
        }
    });
}

void downUp(){
    setTarget(360);
    wait(1000,msec);
}

void redl(){}

void bluer(){}

void redr(){

}

void bluel(){
    // 直走(1,0);
    // 卧槽();
}

void 手臂回去(){
    // vex::thread peepeepoopoo([]{
        // while(true){
            // double kpAuto = 0.8;
            // errorAuto = -lb.position(deg);
        
            // if (abs(errorAuto) < 10) { 
                // arm.stop(hold);  // Use hold mode to prevent falling
                // break;
            // }
        
            // double velo = kpAuto * errorAuto;
            // arm.spin(fwd, -velo, pct);
        // }
    // });
}

void 直走(double dist, double ang, double maxLinearSpeed=100, double maxTurnSpeed=100, int stopTime = 2500){
    driveAndTurn(dist,ang,maxLinearSpeed,maxTurnSpeed,stopTime);
}

void 只有直走没有转(double tiles, double linearMaxVelocity=100, double turnMaxVelocity=100, double timeoutMs = 1500){
    drive(tiles, linearMaxVelocity,  turnMaxVelocity,  timeoutMs);
}

void 转到角度(double ang, double maxTurnSpeed=100,int stopTime=1500){
    turnToAngle(ang,maxTurnSpeed,stopTime);
}

void 吸(int x){
    suk(-x);
}

void 不要吸(){
    intas.stop(coast);
}

void 卧槽(){
    leftmo.spin(fwd,100,pct);
    rightmo.spin(fwd,-100,pct);
}

void 等一下(int x, vex::timeUnits y = msec){
    wait(x,y);
}



void skill(){
    calibob();
    timer time;
    // lb.resetPosition();
    // initializeArmAuto();
    // clamp.set(1);
    // while(true){
        // double kpAuto = 0.8;
        // errorAuto =180 + lb.position(deg);
    
        // if (abs(errorAuto) < 10) { 
            // arm.stop(hold);  // Use hold mode to prevent falling
            // break;
        // }
    
        // double velo = kpAuto * errorAuto;
        // arm.spin(fwd, velo, pct);
    // }
    手臂回去();
    driveAndTurn(0.55,5,100,100,800); //done
    // clamp.set(0);
    turnToAngle(-135,100,450); // done
    吸(100);
    直走(-1.2,-135,850); //done
    转到角度(-190);
    直走(-2.3,-130); //done
    转到角度(57.5,50,450); //done
    // while(true){
        // double kpAuto = 0.8;
        // errorAuto =15 + lb.position(deg);
    
        // if (abs(errorAuto) < 10) { 
            // arm.stop(hold);  // Use hold mode to prevent falling
            // break;
        // }
    
        // double velo = kpAuto * errorAuto;
        // arm.spin(fwd, velo, pct);
    // }
    直走(-1.1,55,100,100); //done
    转到角度(135); // done
    直走(-0.65,135,100,100); //done
    吸(-20);
    // while(true){
        // double kpAuto = 0.8;
        // errorAuto =180 + lb.position(deg);
    
        // if (abs(errorAuto) < 10) { 
            // arm.stop(hold);  // Use hold mode to prevent falling
            // break;
        // }
    
        // double velo = kpAuto * errorAuto;
        // arm.spin(fwd, velo, pct);
    // }
    直走(0.65,135,100,100,800); 
    手臂回去();
    吸(100);
    转到角度(55,500);
    直走(-3,50,75,100,2000);
    转到角度(140);
    直走(-1,230,100,70);
    直走(0.8,230,100,100);
    // clamp.set(1);
    等一下(100,msec);
    吸(-20);
    直走(-0.3,230,100,100,500);
    转到角度(139);
    直走(3.8,139,70,100,3000);
    // clamp.set(0);
    转到角度(225);
    吸(100);
    直走(-1,225);
    转到角度(270,100);
    // while(true){
        // double kpAuto = 0.8;
        // errorAuto =15 + lb.position(deg);
    
        // if (abs(errorAuto) < 10) { 
            // arm.stop(hold);  // Use hold mode to prevent falling
            // break;
        // }
    
        // double velo = kpAuto * errorAuto;
        // arm.spin(fwd, velo, pct);
    // }

    直走(-1.7,280,100,20);
    turnToAngle(330);
    直走(-1,330,100,100);
    不要吸();
    // while(true){
        // double kpAuto = 0.8;
        // errorAuto =180 + lb.position(deg);
    
        // if (abs(errorAuto) < 10) { 
            // arm.stop(hold);  // Use hold mode to prevent fallingz
            // break;
        // }
    
        // double velo = kpAuto * errorAuto;
        // arm.spin(fwd, velo, pct);
    // }
    吸(100);
    手臂回去();
    直走(0.7,330,100,100);
    转到角度(55);
    直走(-3.2,55,75,100,2000);
    转到角度(-35);
    直走(-1.5,-125,70,100);
    直走(1.3,-170,100,100);
    转到角度(-170);

    // 等一下(100,msec);
    // 吸(-20);
    // printf("%.3f", time.time(seconds));
}

// true while liftup() is running, so liftDown() can wait for it instead of fighting it
volatile bool liftingUp = false;

void liftup(){
    liftingUp = true;
    cla2.spin(fwd,12,volt);
    intas.spin(fwd, -10, volt);
    wait(1.5,sec);
    intas.stop(hold);
    liftingUp = false;
}
void liftDown(){
    // don't start going down while a liftup thread is still pushing up
    timer waitUp;
    while (liftingUp && waitUp.time(msec) < 1500) {
        wait(5, msec);
    }
    // lift is up at negative positions: spin down at 8V while still below 0
    timer t;
    while (intas.position(deg) < 0 && t.time(msec) < 2000) {
        intas.spin(fwd, 8, volt);
        wait(5, msec);
    }
    intas.stop(coast);
    // no cla2 here: callers set cla2 themselves (a cla2 spin here fought the main code when run in a thread)
}

void overrideSkill(){
    cla1.spin(reverse,12,volt);
    // start: keep pushing cla2 back until clawHold1.interrupt() below
    thread clawHold1([]{
        while(true){
            if(cla2.position(deg)<-15){
                cla2.spin(fwd,8,volt);
            }else if(cla2.position(deg)<-5){
                cla2.spin(fwd,5,volt);
            }
            wait(10,msec);
        }
    });
    // float initDeg = togl.position(deg);
    // while(togl.position(deg)<initDeg+360){
    //     togs.spin(fwd,12,volt);
    //     wait(10,msec);
    // }
    // togs.stop(brake);
    // wait(10,sec);
    // initDeg = togl.position(deg);
    // while(togl.position(deg)<initDeg+360){
    //     togs.spin(fwd,12,volt);
    //     wait(10,msec);
    // }
    // togs.stop(brake);


    turnToAngle(90);
    driveAndTurn(0.08,90);
    wait(300,msec);
    clawHold1.interrupt(); // stop (before liftup, so it can't override liftup's cla2 12V)
    thread t(liftup);
    cla1.stop(hold);
    // turnToAngle(-20);
    driveAndTurn(-0.45,90);
    turnToAngle(0);
    driveAndTurn(1.3,0,70);
    liftDown();
    cla2.spin(reverse,10,volt);
    driveAndTurn(-1.3,0);
    thread down1(liftDown);
    cla2.spin(fwd,10,volt);
    turnToAngle(90);
    
    cla2.stop(coast);
    cla1.spin(reverse,12,volt);
    // start: keep pushing cla2 back until clawHold2.interrupt() below
    thread clawHold2([]{
        while(true){
            if(cla2.position(deg)<-15){
                cla2.spin(fwd,6,volt);
            }else if(cla2.position(deg)<-5){
                cla2.spin(fwd,3,volt);
            }
            wait(10,msec);
        }
    });
    driveAndTurn(0.5,90);
    wait(300,msec);
    clawHold2.interrupt(); // stop (before liftup, so it can't override liftup's cla2 12V)
    thread t2(liftup);
    cla1.stop(hold);
    // turnToAngle(-20);
    driveAndTurn(-0.475,90);
    turnToAngle(0);
    driveAndTurn(1.4,0);
    liftDown();
    cla2.spin(reverse,10,volt);



        driveAndTurn(-1.3,0);
    thread down2(liftDown);

    cla2.spin(fwd,10,volt);
    turnToAngle(90);
    
    cla2.stop(coast);
    cla1.spin(reverse,12,volt);
    // start: keep pushing cla2 back until clawHold3.interrupt() below
    thread clawHold3([]{
        while(true){
            if(cla2.position(deg)<-15){
                cla2.spin(fwd,6,volt);
            }else if(cla2.position(deg)<-5){
                cla2.spin(fwd,3,volt);
            }
            wait(10,msec);
        }
    });
    driveAndTurn(0.5,90);
    wait(300,msec);
    clawHold3.interrupt(); // stop (before liftup, so it can't override liftup's cla2 12V)
    thread t3(liftup);
    cla1.stop(hold);
    // turnToAngle(-20);
    driveAndTurn(-0.475,90);
    turnToAngle(0);
    driveAndTurn(1.4,0);
    liftDown();
    cla2.spin(reverse,10,volt);




        driveAndTurn(-1.3,0);
            liftDown();

    cla2.spin(fwd,10,volt);
    turnToAngle(90);
    
    cla2.stop(coast);
    cla1.spin(reverse,12,volt);
    // start: keep pushing cla2 back until clawHold4.interrupt() below
    thread clawHold4([]{
        while(true){
            if(cla2.position(deg)<-15){
                cla2.spin(fwd,6,volt);
            }else if(cla2.position(deg)<-5){
                cla2.spin(fwd,3,volt);
            }
            wait(10,msec);
        }
    });
    driveAndTurn(0.5,90);

    wait(300,msec);
    clawHold4.interrupt(); // stop (before liftup, so it can't override liftup's cla2 12V)
    thread t4(liftup);
    cla1.stop(hold);
    // turnToAngle(-20);
    driveAndTurn(-0.475,90);
    turnToAngle(0);
    driveAndTurn(1.4,0);
    liftDown();
    cla2.spin(reverse,10,volt);

    // driveAndTurn(-1.3,0);
    // turnToAngle(90);
    // cla1.spin(reverse,12,volt);
    // if(cla2.position(deg)<-5){
    //     cla2.spin(fwd,3,volt);
    // }else if(cla2.position(deg)<-15){
    //     cla2.spin(fwd,6,volt);
    // }
    // driveAndTurn(0.45,90);
    // driveAndTurn(-0.2,0);

}

void test(){
    // measureTrackingOffset();  // measured ~ -0.1 in/rad: wheel is centered, no correction needed

    // drive tuning run: straight drives of different lengths, then drive+turn
    double tiles[]  = {1, -1, 2, -2, 0.5, -0.5, 1, -1};
    double angles[] = {0,  0, 0,  0, 0,    0,   90, 0};
    for (int i = 0; i < 8; i++) {
        traceDrive = (i >= 6); // trace only the two drive+turn moves
        driveAndTurn(tiles[i], angles[i], 100, 100, 3000);
        wait(300, msec);
    }
    printf("---------------\n");
}

void driverSkillStart(){
    // lb.resetPosition();
    // initializeArmAuto();
    // clamp.set(1);
    // while(true){
        // double kpAuto = 0.8;
        // errorAuto =180 + lb.position(deg);
    
        // if (abs(errorAuto) < 10) { 
            // arm.stop(hold);  // Use hold mode to prevent falling
            // break;
        // }
    
        // double velo = kpAuto * errorAuto;
        // arm.spin(fwd, velo, pct);
    // }
    手臂回去();
    driveAndTurn(0.55,5);
    // clamp.set(0);
}
