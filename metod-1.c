#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double f(double x) 
{
    return exp(-2*x) - 2*x + 1;
}

double phi(double x) 
{
    return (exp(-2*x) + 1) / 2;
}

double dphi(double x) 
{
    return -exp(-2*x);
}

int main() 
{
    system("chcp 65001 > nul"); 

    double a, b, eps, x0, x1, q;
    int iter = 0, maxIter = 1000;

    printf("МЕТОД ПРОСТИХ ІТЕРАЦІЙ\n");
    printf("Рівняння: f(x) = e^(-2x) - 2x + 1\n");
    printf("Еквівалентна функція: φ(x) = (e^(-2x) + 1) / 2\n");
    printf("Похідна φ'(x) = -e^(-2x)\n\n");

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

    do 
    {
        printf("Введіть точність ε: ");
        scanf("%lf", &eps);
    } 
    while (eps <= 0 || eps > 0.01);

    double dphi_a = fabs(dphi(a));
    double dphi_b = fabs(dphi(b));
    double q_max = (dphi_a > dphi_b) ? dphi_a : dphi_b;

    if (q_max > 1) 
    {
        printf("Помилка!\n");
    } 
    
    x0 = (a + b) / 2.0;
    printf("\nПочаткове наближення: x0 = %.6lf\n", x0);
    printf("\n%-5s %-15s %-15s %-15s\n", "№", "x_n", "x_(n+1)", "|x_(n+1)-x_n|");

    do 
    {
        x1 = phi(x0);
        double error = fabs(x1 - x0);
        iter++;
        printf("%-5d %-15.8lf %-15.8lf %-15.10lf\n", iter, x0, x1, error);

        if (error < eps) 
        {
            break;
        }

        x0 = x1;
    } 
    while (iter < maxIter);

    printf("Кількість ітерацій: %d\n", iter);

    return 0;
}



