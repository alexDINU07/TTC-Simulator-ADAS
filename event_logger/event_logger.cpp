#include <iostream>
#include <iomanip>
#include <new>
#include "event_logger.h"
using namespace std;

//pre allocate worst case capacity on the heap to avoid reallocations during runtime
bool initLogger(EventLogger* logger, int capacity){

    if(logger==nullptr || capacity<1){
        return false;
    }
    
    //allocating memory
    logger->event=new(nothrow) AebEvent [capacity];
    if(logger->event==nullptr){

        logger->count=0;
        logger->capacity=0;
        return false;
    }

    logger->count=0;
    logger->capacity=capacity;
    return true;
}

bool logEvent(EventLogger* logger, const TelemetryFrame* frame, const AebResult* result){

    if(logger==nullptr || frame==nullptr || result==nullptr || logger->event==nullptr){
        return false;
    }
    
    int i=logger->count;
    if(result->state!=AEB_ACTIVE || i>=logger->capacity){
        return false;
    }

    //extracting data from frame
    logger->event[i].timeStamp=frame->timeStamp;
    logger->event[i].distance=frame->distance;
    logger->event[i].brakingDistance=result->brakingDistance;
    logger->event[i].ttc=result->ttc;
    logger->count++;
    
    return true;
}

void freeLogger(EventLogger* logger){

    if(logger==nullptr || logger->event==nullptr) return;
    delete[] logger->event;

    logger->event=nullptr;
    logger->count=0;
    logger->capacity=0;

}

void printReport(const EventLogger* logger) {

    if (logger==nullptr) return;

    cout<< "\n================================================================\n";
    cout<< "               AEB EMERGENCY BRAKING EVENT REPORT               \n";
    cout<< "================================================================\n";

    if (logger->count==0) {
        cout<< " [OK] No AEB activations triggered during simulation.\n";
        cout<< "================================================================\n";
        return;
    }

    cout<< " Total AEB Activations: " <<logger->count<< "\n";
    cout<< "----------------------------------------------------------------\n";
    cout<< "  #  | Time (s) | Distance (m) |  TTC (s)  | Min Brake Dist (m) \n";
    cout<< "----------------------------------------------------------------\n";
    cout<<fixed<<setprecision(2);

    for (int i = 0;i<logger->count;i++) {
        cout<<" "<< setw(2) << (i + 1) << "  | "
            <<setw(8)  << logger->event[i].timeStamp << " | "
            <<setw(12) << logger->event[i].distance << " | "
            <<setw(9)  << logger->event[i].ttc << " | "
            <<setw(18) << logger->event[i].brakingDistance << "\n";
    }

    cout<< "================================================================\n";
}

