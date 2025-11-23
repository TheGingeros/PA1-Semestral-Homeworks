#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// Struct for storing camera records with timestamp and the cameraID
typedef struct record{
    long long m_timeStamp;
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

const char* MONTHS[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", 
                        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

// Function for converting month to a single number
// Returns -1, is the given month is invalid, or 1-12 based on the given month
int monthToNumber(const char* month) 
{
    for (int i = 0; i < 12; i++) 
    {
        if (strcmp(month, MONTHS[i]) == 0) 
        {
            // Returns the number for the corresponding month (1-12)
            return i + 1;
        }
    }
    // Invalid month
    return -1;
}

const char* numberToMonth(int monthNum) 
{
    if (monthNum >= 1 && monthNum <= 12) return MONTHS[monthNum - 1];
    return "Err";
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

// Function to convert timestamp back to the original date
void timestampToDateTime(long long timeStamp, char * monthStr, int * day, int * hour, int * min)
{
    // Minutes from timestamp
    *min = timeStamp % 60;
    long long total_hours = timeStamp / 60;
    
    // Hour
    *hour = total_hours % 24;
    long long total_days = total_hours / 24;

    // Day and Month
    int month = 1;
    int days_in_month;
    while (true) 
    {
        days_in_month = daysInMonth(month);
        if (total_days < days_in_month) break;
        total_days -= days_in_month;
        month++;
    }
    *day = (int)total_days + 1;
    strcpy(monthStr, numberToMonth(month));
}

void freeDataSet(CDataSet * data)
{
    if (data == NULL || data->m_data == NULL) return;
    for (size_t i = 0; i < data->m_count; i++)
    {
        free(data->m_data[i].m_recordsData);
    }
    free(data->m_data);
    data->m_data = NULL;
    data->m_count = 0;
    data->m_capacity = 0;
}

int compareLicensePlates(const void * a, const void * b)
{
    const CLicensePlate * lpA = (const CLicensePlate *)a;
    const CLicensePlate * lpB = (const CLicensePlate *)b;
    return strcmp(lpA->m_ID, lpB->m_ID);
}

int compareKeyToLicensePlate(const void * key, const void * element)
{
    const char * plate = (const char *)key;
    const CLicensePlate * lp = (const CLicensePlate *)element;
    return strcmp(plate, lp->m_ID);
}

int compareRecordsByTime(const void * a, const void * b)
{
    const CRecord * recA = (const CRecord *)a;
    const CRecord * recB = (const CRecord *)b;
    
    if (recA->m_timeStamp < recB->m_timeStamp) return -1;
    if (recA->m_timeStamp > recB->m_timeStamp) return 1;
    return 0;
}

int compareCameraIDs(const void * a, const void * b)
{
    const int * idA = (const int *)a;
    const int * idB = (const int *)b;
    return (*idA) - (*idB);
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
    newLicensePlate->m_recordsCapacity = 0;

    dataSet->m_count++;
    return (int)newIndex;
}

void addRecord(CLicensePlate * licensePlate, int cameraID, long long timeStamp)
{
    if(licensePlate->m_recordsCapacity == 0)
    {
       licensePlate->m_recordsCapacity++;
       licensePlate->m_recordsData = (CRecord*)malloc(licensePlate->m_recordsCapacity * sizeof(CRecord)); 
    }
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
    if(scanf(" %c", &openingBracket) != 1 || openingBracket != '{') return false;
    // printf("opening bracket passed\n");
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
    // printf("allocating of dataSet passed\n");
    // While loop for loading each record
    while(true)
    {
        if(scanf(" %d : %1000s %3s %d %d : %d ", &cameraID, licenseID, month, &day, &hour, &min) != 6) return false;
        // printf("reading of another record passed\n");
        // Check if the loaded data is valid
        int monthNumber = monthToNumber(month);
        if(cameraID <= 0 || strlen(licenseID) == 0 || monthNumber == -1
            || day < 1
            || day > daysInMonth(monthNumber)
            || hour < 0
            || hour > 23
            || min < 0
            || min > 59)
            return false;
        // printf("record had valid data\n");
        // Handle the input
        long long timeStamp = toTimestamp(monthNumber, day, hour, min);

        int lpIndex = findLicensePlate(dataSet, licenseID);
        if(lpIndex == -1) lpIndex = createNewLicensePlate(dataSet, licenseID);

        addRecord(&dataSet->m_data[lpIndex], cameraID, timeStamp);

        char delimiter;
        if(scanf(" %c", &delimiter) != 1) return false;
        // printf("delimiter loaded\n");
        if(delimiter == '}') break;
        if(delimiter != ',') return false;

    }
    return true;
}   

void sortData(CDataSet *data)
{
    // Sort the lincesePlates based on their name
    qsort(data->m_data, data->m_count, sizeof(CLicensePlate), compareLicensePlates);

    // Sort all records for each licensePlate
    for (size_t i = 0; i < data->m_count; i++)
    {
        qsort(data->m_data[i].m_recordsData, data->m_data[i].m_recordsCount, sizeof(CRecord), compareRecordsByTime);
    }
}

// Function to find the nearest previous and next record times
// Returns the first index >= searchTime or size of the array if none found
int findLowerBoundIndex(const CLicensePlate * licenseID, long long searchTime)
{
    int low = 0;
    int high = (int)licenseID->m_recordsCount - 1;
    int targetIndex = (int)licenseID->m_recordsCount; 
    
    while (low <= high) 
    {
        int mid = low + (high - low) / 2;
        // Looking for the first element that is NOT LESS than searchTime
        if ((long long)licenseID->m_recordsData[mid].m_timeStamp >= searchTime) 
        {
            targetIndex = mid;
            high = mid - 1;
        } 
        else 
        {
            low = mid + 1;
        }
    }
    return targetIndex;
}

void printRecordBlock(long long timeStamp, const CRecord * records, int startIndex, int endIndex)
{
    int numRecords = endIndex - startIndex + 1;
    if (numRecords <= 0) return;

    // Prepare and sort camera IDs - ngl, solid pain
    int * camera_ids = (int*)malloc(numRecords * sizeof(int));
    for (int i = 0; i < numRecords; i++) 
        camera_ids[i] = (int)records[startIndex + i].m_cameraID;
    
    qsort(camera_ids, numRecords, sizeof(int), compareCameraIDs);

    // Convert timestamp to date/time format
    char monthStr[4];
    int day, hour, min;
    timestampToDateTime(timeStamp, monthStr, &day, &hour, &min);

    // Print
    printf("%s %d %02d:%02d, %dx [", monthStr, day, hour, min, numRecords);
    for (int i = 0; i < numRecords; i++)
        printf("%d%s", camera_ids[i], (i == numRecords - 1) ? "" : ", ");
    printf("]");

    free(camera_ids);
}

void processRequest(CDataSet * data, const char * licenseID, long long searchTime)
{
    CLicensePlate * foundPlate = (CLicensePlate *)bsearch(
        licenseID, 
        data->m_data, 
        data->m_count, 
        sizeof(CLicensePlate), 
        compareKeyToLicensePlate
    );

    if(foundPlate == NULL)
    {
        printf("> Automobil nenalezen.\n");
        return;
    }

    int targetIndex = findLowerBoundIndex(foundPlate, searchTime);
    long long prevTime = -1;
    long long nextTime = -1;

    // We found the exact match
    if(targetIndex < (int)foundPlate->m_recordsCount && foundPlate->m_recordsData[targetIndex].m_timeStamp == searchTime)
    {
        // Find all the timestamps with the same searchtime and get their first and last index
        int firstIndex = targetIndex;
        int lastIndex = targetIndex;
        while(lastIndex + 1 < (int)foundPlate->m_recordsCount && foundPlate->m_recordsData[lastIndex + 1].m_timeStamp == searchTime)
            lastIndex++;
        
        printf("> Presne: ");
        printRecordBlock(searchTime, foundPlate->m_recordsData, firstIndex, lastIndex);
        printf("\n");
        
    }
    if (targetIndex > 0)
        prevTime = foundPlate->m_recordsData[targetIndex - 1].m_timeStamp;
    
    if (targetIndex < (int)foundPlate->m_recordsCount)
        nextTime = foundPlate->m_recordsData[targetIndex].m_timeStamp;

    printf("> Predchazejici: ");
    if (prevTime != -1)
    {
        int startIndex = targetIndex - 1;
        while (startIndex >= 0 && (long long)foundPlate->m_recordsData[startIndex].m_timeStamp == prevTime)
            startIndex--;

        printRecordBlock(prevTime, foundPlate->m_recordsData, startIndex + 1, targetIndex - 1);
        printf("\n");
    }
    else
        printf("N/A\n");

    printf("> Pozdejsi: ");
    if (nextTime != -1)
    {
        int startIndex = targetIndex;
        int endIndex = targetIndex;
        while (endIndex + 1 < (int)foundPlate->m_recordsCount && (long long)foundPlate->m_recordsData[endIndex + 1].m_timeStamp == nextTime)
            endIndex++;

        printRecordBlock(nextTime, foundPlate->m_recordsData, startIndex, endIndex);
        printf("\n");
    }
    else
        printf("N/A\n");
    
    
}

bool handleLookUp(CDataSet * data)
{
    char licenseID[1001];
    char month[4];
    int day, hour, min;
    while(true)
    {
        int input = scanf(" %1000s %3s %d %d : %d ", licenseID, month, &day, &hour, &min);
        // If we reach the end of input, simply break the loop and return trues
        if(input == EOF) break;

        // If we have wrong amount of data, return false
        if(input != 5) return false;

        // Validate input, if invalid, return false
        int monthNumber = monthToNumber(month);
        if(strlen(licenseID) == 0 || monthNumber == -1
            || day < 1
            || day > daysInMonth(monthNumber)
            || hour < 0
            || hour > 23
            || min < 0
            || min > 59)
            return false;

        long long searchTime = toTimestamp(monthNumber, day, hour, min);
        processRequest(data, licenseID, searchTime);
    }
    return true;
}

void printData(CDataSet * data)
{
    for(size_t i = 0; i < data->m_count; i++)
    {
        printf("LicenseID: %s - number of records: %d\n", data->m_data[i].m_ID, (int)data->m_data[i].m_recordsCount);
        for(size_t j = 0; j < data->m_data[i].m_recordsCount; j++)
        {
            char month[4];
            int day, hour, minute;
            timestampToDateTime(data->m_data[i].m_recordsData[j].m_timeStamp, month, &day, &hour, &minute);
            printf("    - CameraID: %d - %s %d %d:%d\n", (int)data->m_data[i].m_recordsData[j].m_cameraID, month, day, hour, minute);
        }
    }
}

int main(void)
{
    // Array for representing the given data
    CDataSet data;

    // Print the text for requesting the input data and read it
    printf("Data z kamer:\n");
    // Read input, if false, end the program
    // Input is parsed into the dataSet structure
    if(!readInput(&data))
    {
        printf("Nespravny vstup.\n");
        freeDataSet(&data);
        return 0;
    }
    // printf("Read Input passed!\n");
    // printData(&data);

    // Sort the input for easier lookup
    sortData(&data);
    // Handle requests
    printf("Hledani:\n");
    if(!handleLookUp(&data))
    {
        printf("Nespravny vstup.\n");
        freeDataSet(&data);
        return 0;
    }
    freeDataSet(&data);
    return 0;
}