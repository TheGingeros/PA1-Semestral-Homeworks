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

// Finding solution for a*x + b*y = c
void findSolution(int a, int b, int c, char mode)
{
    int solutions = 0;

    // Only loop until c/a since anything higher makes a*x > c
    for(int x = 0; x < c/a +1; x++)
    {
        int delta = c - (a*x);
        // printf("Delta: %d\n", delta);

        // If c - a*x is positive or zero and also divisible by b
        if(delta >= 0 && (delta % b == 0 || delta == 0))
        {
            // Print the combination if the mode is print
            if(mode == '+')
                printf("= %d * %d + %d * %d\n", a, x, b, delta/b);
            solutions++;
        }
    }

    if(solutions == 0)
        printf("Reseni neexistuje.\n");
    else
        printf("Celkem variant: %d\n", solutions);
}

int main()
{
    int len1, len2, goalLen;
    char mode;
    
    if(!readInput(&len1, &len2, &mode, &goalLen))
        return 0;

    findSolution(len1, len2, goalLen, mode);

    return 0;
}