#ifndef AEB_ENGINE_H
#define AEB_ENGINE_H

#include "../telemetry/telemetry.h"

enum SystemState {SAFE, WARNING, AEB_ACTIVE};

//holds physics evaluation outputs; ttc = -1.0 indicates no collision risk
struct AebResult {
    double ttc, brakingDistance, relativeSpeed;
    SystemState state;
};

AebResult evaluateFrame(const TelemetryFrame* frame);

#endif