#include "aeb_engine.h"
const double MAX_DECEL=8.0;

AebResult evaluateFrame(const TelemetryFrame* frame){

    //setting deafult values for result and returning them if the pointer is null
    AebResult result = {-1.0, 0.0, 0.0, SAFE};
    if(frame==nullptr) return result;

    //extract sensor telemetry values from the current frame
    double vEgo=frame->egoSpeed;
    double tStamp=frame->timeStamp;
    double dist=frame->distance;
    double vTarget=frame->targetSpeed;

    //checking for corrupted data
    if(vEgo<0.0 || tStamp<0.0 || dist<0.0 || vTarget<0.0){
        result.brakingDistance=-1.0;
        return result;
    }

    //compute relative speed, minimum braking distance, and time to collision (TTC)
    result.relativeSpeed=vEgo-vTarget;
    result.brakingDistance=(vEgo*vEgo)/(MAX_DECEL*2);
    if(result.relativeSpeed>0.0){
        result.ttc=dist/result.relativeSpeed;
    }
    else result.ttc=-1.0;

    //evaluate AEB state based on TTC and physical stopping distance thresholds
    if((result.ttc>=0 && result.ttc<2.0) || (vEgo>0.0 && dist<=result.brakingDistance)){
        result.state=AEB_ACTIVE;
    }
    else if(result.ttc>=0 && result.ttc<=5){
        result.state=WARNING;
    }
    else result.state=SAFE;

    return result;

}