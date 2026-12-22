#include <conio.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void PrintHeader(double x1, double x2, double delta, int W);
void SetColor(int color);
double FunctionValue(double x);
double DerivativeAnalytic(double x);
double DerivativeNumeric(double x);


int main()
{
    int N, W, var, n, lines, page, first, wasRoot;
    double x1, x2, delta, x, Fx, preFx, G1, G2;

    n = 1;
    lines = 0;
    page = 17;
    W = 18;
    first = 1;
    wasRoot = 0;

    printf("Enter your variant: ");
    scanf("%d", &var);

    while (var != 1 && var != 2)
    {
        printf("\nYou entered incorrect variant, try again: ");
        scanf("%d", &var);
    }

    printf("\nEnter first x: ");
    scanf("%lf", &x1);

    printf("Enter final x: ");
    scanf("%lf", &x2);

    while (x1 == x2)
    {
        printf("\nThe values cannot be the same, try again");
        printf("\nEnter first x: ");
        scanf("%lf", &x1);
        printf("Enter final x: ");
        scanf("%lf", &x2);
    }

    x = x1;

    switch (var)
    {
    case 1:
        printf("\nEnter the number of rows: ");
        scanf("%d", &N);
        while (N < 2)
        {
            printf("\nHere must be more then 1 row, try again: ");
            scanf("%d", &N);
        }
        delta = (x2 - x1) / (N - 1.0);
        break;

    case 2:
        printf("\nEnter delta: ");
        scanf("%lf", &delta);
        while (delta == 0)
        {
            printf("\nDelta cannot be 0, try again: ");
            scanf("%lf", &delta);
        }
        break;
    }

    system("cls");

    PrintHeader(x, x2, delta, W);

    while ((delta > 0 && x1 <= x2 + 1e-9) || (delta < 0 && x1 >= x2 - 1e-9))
    {
        Fx = FunctionValue(x1);
        G1 = DerivativeAnalytic(x1);
        G2 = DerivativeNumeric(x1);

        int isRoot = (!first && ((preFx >= 0 && Fx <= 0) || (preFx <= 0 && Fx >= 0)));

        if (isRoot)
         {
            double xRoot = (x1 - delta) - preFx * delta / (Fx - preFx);
            double FxRoot = FunctionValue(xRoot);


            SetColor(12);
            if (!wasRoot)
              {
                printf("\n+------------------+------------------+------------------+------------------+------------------+");
              }

            printf("\n|%*d|%*.4lf|%*.4lf|%*.4lf|%*.4lf| <--- Here is the x-intercept\n", W, n, W, xRoot, W, FxRoot, W, G1, W, G2);
            printf("+------------------+------------------+------------------+------------------+------------------+");

            SetColor(7);
            wasRoot = 1;
         }
        else
        {
            if (!wasRoot)
             {
                printf("\n+------------------+------------------+------------------+------------------+------------------+");
             }
            printf("\n|%*d|%*.4lf|%*.4lf|%*.4lf|%*.4lf|", W, n, W, x1, W, Fx, W, G1, W, G2);
            wasRoot = 0;
        }

        first = 0;
        preFx = Fx;
        lines++;
        x1 = x1 + delta;
        n++;

        if (lines >= page)
         {
            if (!wasRoot)
             {
              printf("\n+------------------+------------------+------------------+------------------+------------------+");
             }
            printf("\nPress any button to continue...");
            getch();
            system("cls");
            lines = 0;
            wasRoot = 0;
            PrintHeader(x, x2, delta, W);
        }
    }

    if (!wasRoot)
      {
        printf("\n+------------------+------------------+------------------+------------------+------------------+");
      }

    printf("\n");
    return 0;
}

//-----------------------------------Опис функцій----------------------------------------------------------------

void PrintHeader(double x1, double x2, double delta, int W)
  {
    printf(" X1 = %.2lf  X2 = %.2lf  Delta = %.4lf\n", x1, x2, delta);
    printf("************************************************************************************************\n");
    printf("*%*s*%*s*%*s*%*s*%*s*\n", W, "N", W, "X", W, "F(x)", W, "G'(x)_a", W, "G'(x)_n");
    printf("************************************************************************************************");
  }

  //-------------------------------------------------------------------------------------------------------------

void SetColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

  //-------------------------------------------------------------------------------------------------------------

double FunctionValue(double x)
{
    return (x + 1000.0)*pow(sin(x/50.0),2)-8.0 * x + 1800.0;
}

  //-------------------------------------------------------------------------------------------------------------

double DerivativeAnalytic(double x)
{
    double arg = x / 50.0;
    double s = sin(arg);
    double c = cos(arg);
    return (s * s) + ((x + 1000.0) / 50.0) * 2.0 * s * c - 8.0;
}

  //-------------------------------------------------------------------------------------------------------------

double DerivativeNumeric(double x)
{
    double h = 1e-5;
    return (FunctionValue(x + h) - FunctionValue(x - h)) / (2.0 * h);
}
