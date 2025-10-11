#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double f(double x) 
{
    return exp(-2*x) - 2*x + 1;
}

double df(double x) 
{
    const double h = 2.57;
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

double d2f(double x) 
{
    return 4*exp(-2*x);
}

int main() 
{
    system("chcp 65001 > nul");

    double a, b, eps, x0, x1, error;
    int iter = 0, maxIter = 1000;

    printf("МЕТОД НЬЮТОНА\n");
    printf("Рівняння: f(x) = e^(-2x) - 2x + 1\n");
    printf("f'(x) = -2e^(-2x) - 2\n");
    printf("f''(x) = 4e^(-2x)\n\n");

    do 
    {
        printf("Введіть межу a: ");
        scanf("%lf", &a);
        printf("Введіть межу b: ");
        scanf("%lf", &b);

        if (f(a) * f(b) >= 0) 
        {
            printf("Помилка!\n\n");
        }
    } 
    while (f(a) * f(b) >= 0);

    if ((df(a) * df(b) < 0) || (d2f(a) * d2f(b) < 0)) 
    {
        printf("Помилка!\n\n");
    } 
  
    do 
    {
        printf("Введіть точність ε: ");
        scanf("%lf", &eps);
    } 
    while (eps <= 0 || eps > 0.01);

    x0 = 0.0;
    printf("\nПочаткове наближення: x0 = %.4lf\n", x0);

    if (f(x0) * d2f(x0) <= 0) 
    {
        printf("Помилка!\n\n");
    } 
    
    printf("%-5s %-15s %-15s %-15s\n", "№", "x_n", "x_(n+1)", "|x_(n+1)-x_n|");

    do 
    {
        x1 = x0 - f(x0) / df(x0);
        error = fabs(x1 - x0);
        iter++;

        printf("%-5d %-15.8lf %-15.8lf %-15.10lf\n", iter, x0, x1, error);

        if (error < eps) break;
        x0 = x1;
    } 
    while (iter < maxIter);

    printf("Кількість ітерацій: %d\n", iter);

    return 0;
}