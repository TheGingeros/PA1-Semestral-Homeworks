#include <stdio.h>
#include <stdbool.h>

// Reading of user input
bool readInput(int * len1, int * len2, char * mode, int * goalLen)
{
    printf("Delky koleji:\n");
    if(scanf("%d %d", len1, len2) != 2 || *len1 == *len2 || *len1 <= 0 || *len2 <= 0)
    {
        printf("Nespravny vstup.\n");
        return false;
    }

    printf("Vzdalenost:\n");
    if(scanf(" %c %d", mode, goalLen) != 2 || *goalLen < 0 || (*mode != '+' && *mode != '-'))
    {
        printf("Nespravny vstup.\n");
        return false;
    }
    return true;      
}

int main()
{
    int len1, len2, goalLen;
    char mode;
    if(!readInput(&len1, &len2, &mode, &goalLen))
        return 0;

    return 0;
}