#include <stdio.h>
#include <stdbool.h>
#include <string.h>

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

bool readInput(CLicensePlate ** data)
{
    // Check the initial opening bracket
    char openingBracket;
    if(scanf("%c", &openingBracket) != 1 || openingBracket != '{')
    {
        printf("Nespravny vstup.\n");
        return false;
    }
    return true;
}

int main(void)
{
    // Array for representing the given data
    CLicensePlate * data = NULL;

    // Print the text for requesting the input data and read it
    printf("Data z kamer:\n");
    // Read input, if false, end the program
    if(!readInput(&data)) return 0;
    // Parse input
    // Handle requests
    return 0;
}