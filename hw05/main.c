#include <stdio.h>
#include <stdbool.h>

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

bool readInput(CLicensePlate * data)
{

}

int main(void)
{
    // Array for representing the given data
    CLicensePlate * data = NULL;

    // Print the text for requesting the input data and read it
    printf("Data z kamer:\n");
    // Read input, if false, end the program
    if(!readInput(data)) return 0;
    // Parse input
    // Handle requests
    return 0;
}