#ifndef EVENT_LOGGER_H
#define EVENT_LOGGER_H

#include "../aeb_engine/aeb_engine.h"
#include "../telemetry/telemetry.h"

struct AebEvent {

    double timeStamp, distance, ttc, brakingDistance;
};

//manages a fixed capacity dynamic buffer of critical AEB activations
struct EventLogger {

    AebEvent* event;
    int count, capacity;
};

bool initLogger(EventLogger* logger, int capacity);
bool logEvent(EventLogger* logger, const TelemetryFrame* frame, const AebResult* result);
void printReport(const EventLogger* logger);
void freeLogger(EventLogger* logger);

#endif