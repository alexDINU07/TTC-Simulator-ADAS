#ifndef TELEMETRY_H

#define TELEMETRY_H

struct TelemetryFrame{
    double timeStamp, egoSpeed, targetSpeed, distance;
};

//represents one sensor snapshot (time in s, speeds in m/s, distance in m)
TelemetryFrame* loadTelemetry(const char* fileName, int* count);
void freeTelemetry(TelemetryFrame** data);

#endif