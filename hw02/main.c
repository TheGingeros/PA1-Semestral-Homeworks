#include <stdio.h>

int main()
{
    printf("Delky koleji:\n");
    int len1, len2;
    if(scanf("%d %d", &len1, &len2) != 2 || len1 == len2 || len1 <= 0 || len2 <= 0)
    {
        printf("Nespravny vstup.\n");
        return 0;
    }

    printf("Vzdalenost:\n");
    char mode;
    int goalLen;
    if(scanf(" %c %d", &mode, &goalLen) != 2 || goalLen < 0 || (mode != '+' && mode != '-'))
    {
        printf("Nespravny vstup.\n");
        return 0;
    }
    return 0;
}