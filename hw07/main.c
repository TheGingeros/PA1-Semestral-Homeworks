#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool readInput(char *nums)
{
    if(scanf("%s", nums) != 1)
        return false;

    size_t inputLen = strlen(nums);
    if(inputLen > 12) return false;

    for(size_t i = 0; i < inputLen; i++)
    {
        if( nums[i] != '0' &&
            nums[i] != '1' &&
            nums[i] != '2' &&
            nums[i] != '3' &&
            nums[i] != '4' &&
            nums[i] != '5' &&
            nums[i] != '6' &&
            nums[i] != '7' &&
            nums[i] != '8' &&
            nums[i] != '9')
        return false;
    }
    printf("ReadInput: %s\n", nums);
    return true;
}

int main(void)
{
    char nums[13];
    printf("Cislice:\n");

    if(!readInput(nums))
    {
        printf("Nespravny vstup.\n");
        return 0;
    }

    return 0;
}