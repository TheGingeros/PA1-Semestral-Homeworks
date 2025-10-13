#include <stdio.h>
#include <math.h>
#include <stdbool.h>

// Object representing a given circle
typedef struct{
    double x;
    double y;
    double radius;
} Circle;

// Function for checking if the given circle radius is valid
bool isValidCircleRadius(double * radius)
{
    return *radius > 0;
}

// Function for calculating distance of two given circles
double distanceCircles(Circle *circle1, Circle *circle2)
{
    double difference_x = circle2->x - circle1->x;
    double difference_y = circle2->y - circle1->y;
    return sqrt((pow(difference_x, 2)) + (pow(difference_y, 2)));
}

// Function for counting overlap of two circles
double calculateOverlap(Circle *circle1, Circle *circle2, double *distance)
{
    double r1 = circle1->radius;
    double r2 = circle2->radius;

    // One circle completely inside the other
    if (*distance <= fabs(r1 - r2))
    {
        double r_min = (r1 < r2) ? r1 : r2;
        return M_PI * r_min * r_min;
    }

    // Partial overlap
    double alpha = 2 * acos((r1 * r1 + *distance * *distance - r2 * r2) / (2 * r1 * *distance));
    double beta  = 2 * acos((r2 * r2 + *distance * *distance - r1 * r1) / (2 * r2 * *distance));

    double area1 = 0.5 * r1 * r1 * (alpha - sin(alpha));
    double area2 = 0.5 * r2 * r2 * (beta - sin(beta));

    return area1 + area2;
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

    // Calculate distance of the two centers
    double distance = distanceCircles(&circle1, &circle2);
    const double relTol = 1e-4;
    double epsilon = relTol * fmax(fabs(distance), fabs(circle1.radius - circle2.radius));
    // Circles don't overlap
    if(distance > circle1.radius + circle2.radius + epsilon)
        printf("Kruznice lezi vne sebe, zadny prekryv.\n");

    // Circles overlap only at one point
    else if(fabs(distance - (circle1.radius + circle2.radius)) <= epsilon)
        printf("Vnejsi dotyk, zadny prekryv.\n");

    // Cases where there is overlap of the two cirles
    double overlap = calculateOverlap(&circle1, &circle2, &distance);

    // Same center
    if (distance <= epsilon && fabs(circle1.radius - circle2.radius) <= epsilon)
        printf("Kruznice splyvaji, prekryv: %lf\n", overlap);

    // Circles touch internally
    else if(fabs(distance - fabs(circle1.radius - circle2.radius)) <= epsilon)
    {
        if(circle1.radius > circle2.radius)
            printf("Vnitrni dotyk, kruznice #2 lezi uvnitr kruznice #1, prekryv: %lf\n", overlap);
        else
            printf("Vnitrni dotyk, kruznice #1 lezi uvnitr kruznice #2, prekryv: %lf\n", overlap);
    }

    // One circle is completly inside the other
    else if(distance < fabs(circle1.radius - circle2.radius) - epsilon)
    {
        if(circle1.radius > circle2.radius)
            printf("Kruznice #2 lezi uvnitr kruznice #1, prekryv: %lf\n", overlap);
        else
            printf("Kruznice #1 lezi uvnitr kruznice #2, prekryv: %lf\n", overlap);
    }

    // Circles overlap at two points
    else if(fabs(circle1.radius - circle2.radius) + epsilon < distance &&
         distance < (circle1.radius + circle2.radius) - epsilon)
        printf("Kruznice se protinaji, prekryv: %lf\n", overlap);

    return 0;
}