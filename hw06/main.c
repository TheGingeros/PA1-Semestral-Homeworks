#include <stdio.h>
#include <stdbool.h>

bool validLine(char * line, size_t lineSize)
{
    return true;
}

bool readDatabase()
{
    char * buffer = NULL;
    size_t bufferSize = 0;
    ssize_t lineLength;
    while((lineLength = getline(&buffer, &bufferSize, stdin)) != -1)
    {
        if(!validLine(buffer, bufferSize))
            return false;
        printf("%s", buffer);
        printf("%zu\n", bufferSize);
    }
    return true;
}

int main(void)
{
    printf("Databaze DNA:\n");
    if(!readDatabase())
    {
        // FREE DATA
        return 0;
    }
    return 0;
}