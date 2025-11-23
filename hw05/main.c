#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// Struct for storing camera records with timestamp and the cameraID
typedef struct record{
    size_t m_timeStamp;
    size_t m_cameraID;
} CRecord;

// Struct representing information about a licensePlate with its ID and records
typedef struct licensePlate{
    char m_ID[1001];
    CRecord * m_recordsData;
    size_t m_recordsCount;
    size_t m_recordsCapacity;
} CLicensePlate;

typedef struct dataSet{
    CLicensePlate * m_data;
    size_t m_count;
    size_t m_capacity;
} CDataSet;

// Function for converting month to a single number
// Returns -1, is the given month is invalid, or 1-12 based on the given month
int monthToNumber(const char* month) 
{
    const char* months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", 
                             "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; i++) 
    {
        if (strcmp(month, months[i]) == 0) 
        {
            // Returns the number for the corresponding month (1-12)
            return i + 1;
        }
    }
    // Invalid month
    return -1;
}

// Function to return days in a given month
int daysInMonth(int month) 
{
    switch (month) 
    {
        case 2: return 28;
        case 4: case 6: case 9: case 11: return 30;
        default: return 31;
    }
}

// Function to convert given time to a single number timestamp
long long toTimestamp(int month, int day, int hour, int min) 
{
    int days_before = 0;
    
    // Number of days before present month
    for (int m = 1; m < month; m++) {
        days_before += daysInMonth(m);
    }
    
    // Total number of days since the start of the year
    int total_days = days_before + day - 1;
    
    // Total number of minutes since the start of the year
    return (total_days * 1440LL) + (hour * 60) + min;
}

// Function to find licensePlate in the dataSet, simple O(n) search
int findLicensePlate(CDataSet * dataSet, const char * licenseID)
{
    for(size_t i = 0; i < dataSet->m_count; i++)
    {
        if(strcmp(dataSet->m_data[i].m_ID, licenseID) == 0) return i;
    }
    return -1;
}

// Function to add new License plate to the dataSet and initial its attributes
int createNewLicensePlate(CDataSet * dataSet, const char * licenseID)
{
    if(dataSet->m_count >= dataSet->m_capacity)
    {
        dataSet->m_capacity *=2;
        dataSet->m_data = (CLicensePlate*)realloc(dataSet->m_data, dataSet->m_capacity * sizeof(CLicensePlate));
    }

    size_t newIndex = dataSet->m_count;
    CLicensePlate * newLicensePlate = &dataSet->m_data[dataSet->m_count];
    strcpy(newLicensePlate->m_ID, licenseID);
    newLicensePlate->m_recordsData = NULL;
    newLicensePlate->m_recordsCount = 0;
    newLicensePlate->m_recordsCapacity = 1;
    newLicensePlate->m_recordsData = (CRecord*)malloc(newLicensePlate->m_recordsCapacity * sizeof(CRecord));

    dataSet->m_count++;
    return (int)newIndex;
}

void addRecord(CLicensePlate * licensePlate, int cameraID, long long timeStamp)
{
    if(licensePlate->m_recordsCount >= licensePlate->m_recordsCapacity)
    {
        licensePlate->m_recordsCapacity *=2;
        licensePlate->m_recordsData = (CRecord*)realloc(licensePlate->m_recordsData, licensePlate->m_recordsCapacity * sizeof(CRecord));    
    }
    licensePlate->m_recordsData[licensePlate->m_recordsCount].m_cameraID = cameraID;
    licensePlate->m_recordsData[licensePlate->m_recordsCount].m_timeStamp = timeStamp;
    licensePlate->m_recordsCount++;
}

bool readInput(CDataSet * dataSet)
{
    // Check the initial opening bracket
    char openingBracket;
    if(scanf("%c", &openingBracket) != 1 || openingBracket != '{')
    {
        printf("Nespravny vstup.\n");
        return false;
    }
    printf("opening bracket passed\n");
    // Storage variables
    dataSet->m_count = 0; // elements inside array
    dataSet->m_capacity = 10; // initial capacity for the array

    // Allocate the initial size
    dataSet->m_data = (CLicensePlate*)malloc(dataSet->m_capacity * sizeof(CLicensePlate));

    // Temporary variables to use for loading input
    int cameraID;
    char licenseID[1001];
    char month[4];
    int day, hour, min;
    printf("allocating of dataSet passed\n");
    // While loop for loading each record
    while(true)
    {
        if(scanf("%d: %1000s %3s %d %d:%d", &cameraID, licenseID, month, &day, &hour, &min) != 6)
        {
            printf("Nespravny vstup.\n");
            // !!! FREE DATA !!!
            return false;
        }
        printf("reading of another record passed\n");
        // Check if the loaded data is valid
        int monthNumber = monthToNumber(month);
        if(cameraID <= 0 || strlen(licenseID) == 0 || monthNumber == -1
            || day < 1
            || day > daysInMonth(monthNumber)
            || hour < 0
            || hour > 23
            || min < 0
            || min > 59)
        {
            printf("Nespravny vstup.\n");
            // !!! FREE DATA !!!
            return false;
        }
        printf("record had valid data\n");
        // Handle the input
        long long timeStamp = toTimestamp(monthNumber, day, hour, min);

        int lpIndex = findLicensePlate(dataSet, licenseID);
        if(lpIndex == -1) lpIndex = createNewLicensePlate(dataSet, licenseID);

        addRecord(&dataSet->m_data[lpIndex], cameraID, timeStamp);

        char delimiter;
        if(scanf("%c", &delimiter) != 1)
        {
            printf("Nespravny vstup.\n");
            // !!! FREE DATA !!!
            return false;
        }
        printf("delimiter loaded\n");
        if(delimiter == '}') break;
        if(delimiter != ',')
        {
            printf("Nespravny vstup.\n");
            // !!! FREE DATA !!!
            return false;
        }

    }
    return true;
}

int main(void)
{
    // Array for representing the given data
    CDataSet data;

    // Print the text for requesting the input data and read it
    printf("Data z kamer:\n");
    // Read input, if false, end the program
    if(!readInput(&data)) return 0;
    printf("Read Input passed!\n");
    // Parse input
    // Handle requests
    return 0;
}