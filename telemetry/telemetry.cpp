#include "telemetry.h"
#include <fstream>
#include <string>
#include <new>
using namespace std;

TelemetryFrame* loadTelemetry (const char* fileName, int* count){

    if(fileName==nullptr || count==nullptr){
        return nullptr;
    }

    //open the CSV file and verify that it opened successfully
    ifstream fin(fileName);
    if(!fin.is_open()){
        *count=-1;
        return nullptr;
    }

    //skip the CSV header row
    string TrashLine;
    getline(fin, TrashLine);

    char c1=',', c2=',', c3=',';
    int validRows=0;
    double ts, ego, target, dist;

    //counting the rows (for allocating dynamic memory)
    while(fin>>ts>>c1>>ego>>c2>>target>>c3>>dist){
        if(c1==',' && c2==',' && c3==',' && dist>=0){
            validRows++;
        }
    }

    //no data in file case
    if(validRows==0){
        fin.close();
        *count=0;
        return nullptr;
    }

    //allocate heap memory for valid frames and check for allocation failure
    TelemetryFrame* frames=new (nothrow) TelemetryFrame[validRows];
    if(frames==nullptr){
        fin.close();
        *count=-1;
        return nullptr;
    }

    //clear EOF flags, rewind read cursor to byte 0, and skip the header
    fin.clear();
    fin.seekg(0);
    getline(fin, TrashLine);

    //reading data from the file
    int i=0;
    while(i<validRows && (fin>>ts>>c1>>ego>>c2>>target>>c3>>dist)){
        if(c1==',' && c2==',' && c3==',' && dist>=0){
            frames[i].timeStamp=ts;
            frames[i].egoSpeed=ego;
            frames[i].targetSpeed=target;
            frames[i].distance=dist;
            i++;
        }
    }

    fin.close();
    *count=i;
    return frames;

}

void freeTelemetry(TelemetryFrame** data){
    if(data!=nullptr && *data!=nullptr){

        delete[] *data;
        *data=nullptr;
    }
}