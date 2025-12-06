#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    float m_frq;
    char * m_DNA;
} DNASample;

typedef struct{
    DNASample * m_samples;
    size_t m_count;
    size_t m_capacity;
} DNADatabase;

bool validLine(char * line, DNASample * newSample)
{
    // Check for :
    char *separator = strchr(line, ':');
    if(separator == NULL)
        return false;

    // freq Str is the buffer and dna is all the data after :
    *separator = '\0';
    char *frqStr = line;
    char *dnaStr = separator + 1;

    // Check if freqStr is valid
    char *endPtr;
    float frq = strtof(frqStr, &endPtr);
    if (*frqStr == '\0' || *endPtr != '\0')
        return false;
    
    // Check dna length, must be mod 3 = 0
    size_t len = strlen(dnaStr);
    if (len == 0 || len % 3 != 0) 
        return false;

    // Go through all the symbols and check if their are valid DNA symbols
    for (size_t i = 0; i < len; i++) 
    {
        char base = dnaStr[i];
        if (base != 'A' && base != 'T' && base != 'C' && base != 'G')
            return false;
    }
    // Save the data to the pointer
    newSample->m_frq = frq;
    newSample->m_DNA = strdup(dnaStr);
    return true;
}

void addNewSample(DNADatabase * database, DNASample * newSample)
{
    if(database->m_count >= database->m_capacity)
    {
        database->m_capacity == 0 ? database->m_capacity = 10 : database->m_capacity *= 2;
        database->m_samples = (DNASample*)realloc(database->m_samples, database->m_capacity * sizeof(DNASample));
    }
    database->m_samples[database->m_count].m_frq = newSample->m_frq;
    database->m_samples[database->m_count].m_DNA = newSample->m_DNA;
    newSample->m_DNA = NULL;
    database->m_count++;
    printf("Sample added. Count: %ld Capacity: %ld\n", database->m_count, database->m_capacity);
}

bool readDatabase(DNADatabase * database)
{
    char * buffer = NULL;
    size_t bufferSize = 0;
    ssize_t lineLength;
    while((lineLength = getline(&buffer, &bufferSize, stdin)) != -1)
    {
        if (lineLength > 0 && buffer[lineLength - 1] == '\n') 
        {
            buffer[lineLength - 1] = '\0';
            lineLength--;
        }

        if (lineLength == 0)
            break; 

        DNASample newSample;
        if(!validLine(buffer, &newSample))
        {
            if(buffer != NULL)
                free(buffer);
            return false;
        }
        printf("%lf:%s\n", newSample.m_frq, newSample.m_DNA);
        addNewSample(database, &newSample);
    }
    if(buffer != NULL)
        free(buffer);
    return true;
}

int main(void)
{
    DNADatabase database = {NULL, 0, 0};
    printf("Databaze DNA:\n");
    if(!readDatabase(&database))
    {
        printf("Nespravny vstup.\n");
        // FREE DATA
        return 0;
    }
    return 0;
}