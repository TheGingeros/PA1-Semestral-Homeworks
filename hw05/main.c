#include <stdio.h>

// Struct for storing camera records with timestamp and the cameraID
typedef struct record{
    size_t m_timeStamp;
    size_t m_cameraID;
} CRecord;

// Struct representing information about a licensePlate with its ID and records
typedef struct licensePlate{
    const char * m_ID;
    CRecord * m_recordsData;
} CLicensePlate;

int main(void)
{
    // Read input
    // Parse input
    // Handle requests
    return 0;
}