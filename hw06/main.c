#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct{
    float m_frq;
    char * m_DNA;
    size_t m_len;
} DNASample;

typedef struct{
    DNASample * m_samples;
    size_t m_count;
    size_t m_capacity;
} DNADatabase;

typedef struct {
    int m_dbIndex;
    float m_frq;
} MatchResult;

bool validLine(char * line, DNASample * newSample)
{
    char *separator = strchr(line, ':');
    if(separator == NULL) return false;

    *separator = '\0';
    char *frqStr = line;
    char *dnaStr = separator + 1;

    char *endPtr;
    float frq = strtof(frqStr, &endPtr);
    if (*frqStr == '\0' || *endPtr != '\0') return false;
    
    size_t len = strlen(dnaStr);
    
    if (len == 0 || len % 3 != 0) return false;

    for (size_t i = 0; i < len; i++) 
    {
        char base = dnaStr[i];
        if (base != 'A' && base != 'T' && base != 'C' && base != 'G') return false;
    }

    newSample->m_frq = frq;
    newSample->m_DNA = strdup(dnaStr);
    newSample->m_len = len;
    
    if (newSample->m_DNA == NULL) return false;
    
    return true;
}

void addNewSample(DNADatabase * database, DNASample * newSample)
{
    if(database->m_count >= database->m_capacity)
    {
        size_t new_capacity = database->m_capacity == 0 ? 10 : database->m_capacity * 2;
        DNASample *new_samples = (DNASample*)realloc(database->m_samples, new_capacity * sizeof(DNASample));
        
        if (new_samples == NULL) {
            free(newSample->m_DNA); 
            return;
        }
        database->m_samples = new_samples;
        database->m_capacity = new_capacity;
    }
    
    database->m_samples[database->m_count] = *newSample; 
    
    newSample->m_DNA = NULL; 
    
    database->m_count++;
}

void freeDatabase(DNADatabase * database)
{
    if(database->m_samples == NULL) return;

    for(size_t i = 0; i < database->m_count; i++)
    {
        if(database->m_samples[i].m_DNA != NULL) free(database->m_samples[i].m_DNA);
    }
    free(database->m_samples);
    database->m_count = 0;
    database->m_capacity = 0;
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
        addNewSample(database, &newSample);
    }
    if(buffer != NULL)
        free(buffer);
        
    if (database->m_count == 0) return false;
    
    return true;
}

size_t validQuery(char * query) 
{
    size_t len = strlen(query); 
    
    if (len % 3 != 0) return 0;

    for (size_t i = 0; i < len; i++) 
    {
        char base = query[i];
        if (base != 'A' && base != 'T' && base != 'C' && base != 'G') return 0;
    }
    return len;
}

int compareMatches(const void *a, const void *b) 
{
    MatchResult *matchA = (MatchResult *)a;
    MatchResult *matchB = (MatchResult *)b;

    if (matchA->m_frq < matchB->m_frq) return 1;
    if (matchA->m_frq > matchB->m_frq) return -1;
    return 0;
}

void findQueryMatch(DNADatabase * database, char * query, size_t queryLen)
{
    MatchResult *results = NULL;
    int currentResultsCount = 0;
    int resultsCapacity = 0;

    for(size_t i = 0; i < database->m_count; i++)
    {
        DNASample * currentSample = &database->m_samples[i];
        size_t len = currentSample->m_len; 

        if(len < queryLen) continue;

        for (size_t j = 0; j <= len - queryLen; j += 3) 
        {
            const char *chunk = currentSample->m_DNA + j;
            if (strncmp(chunk, query, queryLen) == 0) 
            {
                
                if (currentResultsCount >= resultsCapacity) 
                {
                    resultsCapacity = (resultsCapacity == 0) ? 10 : resultsCapacity * 2;
                    MatchResult *new_results = (MatchResult*)realloc(results, resultsCapacity * sizeof(MatchResult));
                    if (new_results == NULL) {
                        if (results != NULL) free(results);
                        return;
                    }
                    results = new_results;
                }
                results[currentResultsCount].m_dbIndex = i;
                results[currentResultsCount].m_frq = currentSample->m_frq;
                currentResultsCount++;
                break; 
            }
        }
    }
    
    if (currentResultsCount > 0) qsort(results, currentResultsCount, sizeof(MatchResult), compareMatches);

    printf("Nalezeno: %d\n", currentResultsCount);
    int displayCount = (currentResultsCount > 50) ? 50 : currentResultsCount;
    for (int i = 0; i < displayCount; i++) 
    {
        int index = results[i].m_dbIndex;
        printf("> %s\n", database->m_samples[index].m_DNA); 
    }

    if (results != NULL) free(results);
}

bool handleQuery(DNADatabase * database)
{
    char * buffer = NULL;
    size_t bufferSize = 0;
    ssize_t lineLength;

    printf("Hledani:\n");

    while((lineLength = getline(&buffer, &bufferSize, stdin)) != -1)
    {
        if (lineLength > 0 && buffer[lineLength - 1] == '\n') 
        {
            buffer[lineLength - 1] = '\0';
            lineLength--;
        }
        if (lineLength == 0) break; 

        size_t queryLen = validQuery(buffer);
        
        if(queryLen == 0)
        {
            if(buffer != NULL) free(buffer); 
            return false;
        }
        
        findQueryMatch(database, buffer, queryLen);
    }
    
    if(buffer != NULL) free(buffer);
    return true;
}

int main(void)
{
    DNADatabase database = {NULL, 0, 0};

    printf("Databaze DNA:\n");
    if(!readDatabase(&database))
    {
        printf("Nespravny vstup.\n");
        freeDatabase(&database);
        return 0;
    }

    if(!handleQuery(&database))
    {
        printf("Nespravny vstup.\n");
        freeDatabase(&database);
        return 0;
    }

    freeDatabase(&database);
    return 0;
}