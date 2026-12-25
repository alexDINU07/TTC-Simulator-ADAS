#include <iostream>
#include "aeb_engine/aeb_engine.h"
#include "event_logger/event_logger.h"
#include "telemetry/telemetry.h"
using namespace std;

int main() {

    int i, totalFrames=0;
    AebResult res;
    TelemetryFrame* frames=loadTelemetry("data/telemetry.csv", &totalFrames);

    if(frames==nullptr){
        cout<<"Error: frames is null.\n";
        return 1;
    }
    
    EventLogger logger;
    if(!initLogger(&logger, totalFrames)){
        freeTelemetry(&frames);
        cout<<"Error: logger is null or data is invalid.\n";
        return 1;
    }

    for(i=0;i<totalFrames;i++){

        res=evaluateFrame(&frames[i]);
        if(res.brakingDistance<0.0) continue;//in case of corrupted data

        const char* stateLabel=(res.state==AEB_ACTIVE) ? "AEB_ACTIVE" : (res.state==WARNING) ? "WARNING" : "SAFE";
        cout<<"[t="<<frames[i].timeStamp<<"s] Dist: "<<frames[i].distance
            <<"m | TTC: "<<res.ttc<<"s | BrakeDist: "<< res.brakingDistance
            <<"m -> "<<stateLabel<<"\n";

        if(res.state==AEB_ACTIVE){
            if(!logEvent(&logger, &frames[i], &res)){
               cout<<"Error: Pointers are null or data is corrupted.\n";
               continue;
            }
        }
    }

    //output final summary report and release all heap allocations
    printReport(&logger);
    freeLogger(&logger);
    freeTelemetry(&frames);

    return 0;
}