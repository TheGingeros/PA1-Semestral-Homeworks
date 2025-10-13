#include <stdio.h>

typedef struct{
    double x;
    double y;
    double radius;
} Circle;

bool isValidCircleRadius(double * radius)
{
    return *radius > 0;
}

int main()
{
    // First circle object
    printf("Zadejte parametry kruznice #1:\n");
    // Scan input
    Circle circle1 = {0};
    if(scanf("%lf %lf %lf", &circle1.y, &circle1.x, &circle1.radius) != 3 || !isValidCircleRadius(&circle1.radius))
    {
        printf("Nespravny vstup.\n");
        return 0;
    }
    printf("Zadejte parametry kruznice #2:\n");
    // Scan input
    Circle circle2 = {0};
    if(scanf("%lf %lf %lf", &circle2.y, &circle2.x, &circle2.radius) != 3 || !isValidCircleRadius(&circle2.radius))
    {
        printf("Nespravny vstup.\n");
        return 0;
    }

    return 0;
}