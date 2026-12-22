#include <stdio.h>
#include <math.h>
#include <time.h>

#define A 220.0
#define B 360.0
#define EPS 0.001

double f(double x);
double df(double x);
double chord_method(double a, double b, double eps, int max_iter, int step_mode, int *iter_out, int *stop_flag, double *a_out, double *b_out);
double bisection_method(double a, double b, double eps, int max_iter, int step_mode, int *iter_out, int *stop_flag, double *a_out, double *b_out);

int main()
{
    int max_iter, step_mode, choice, iter, stop_flag, action;
    double root, froot, cur_a = A, cur_b = B;
    clock_t t1, t2;

    do
    {
        printf("Menu:\n1 - Chord method\n2 - Bisection method\nChoice: ");
        scanf("%d", &choice);
        if (choice != 1 && choice != 2)
        {
            printf("Invalid choice! Please enter 1 or 2.\n");
        }
    } while (choice != 1 && choice != 2);

    do
    {
        printf("Enter number of iterations: ");
        scanf("%d", &max_iter);
        if (max_iter <= 0)
        {
            printf("Invalid value! Please enter a positive value.\n");
        }
    } while (max_iter <= 0);

    do
    {
        printf("Step-by-step output mode (1 - yes, 0 - no): ");
        scanf("%d", &step_mode);
        if (step_mode != 0 && step_mode != 1)
        {
            printf("Invalid choice! Please enter 0 or 1.\n");
        }
    } while (step_mode != 0 && step_mode != 1);

    if (f(cur_a) * f(cur_b) > 0)
    {
        printf("Error: f(a) and f(b) have the same sign!\n");
        return 1;
    }

    while (1)
    {
        t1 = clock();
        if (choice == 1)
        {
             root = chord_method(cur_a, cur_b, EPS, max_iter, step_mode, &iter, &stop_flag, &cur_a, &cur_b);
        }else
         {
            root = bisection_method(cur_a, cur_b, EPS, max_iter, step_mode, &iter, &stop_flag, &cur_a, &cur_b);
         }

        t2 = clock();

        if (!stop_flag)
            break;

        printf("\nNumber of iterations (%d) exceeded.\n", max_iter);
        printf("Intermediate result: x = %.6f, f(x) = %.6f\n", root, f(root));

        do
        {
            printf("Actions:\n1 - Continue with the same number of iterations\n2 - Run run until the root is found\n3 - Exit\nChoice: ");
            scanf("%d", &action);
            if (action < 1 || action > 3)
            {
                printf("Invalid choice! Please enter 1, 2 or 3.\n");
            }
        } while (action < 1 || action > 3);

        if (action == 1)
        {
            continue;
        } else if (action == 2)
         {
            max_iter = 100000;
            continue;
         } else
          {
            printf("Intermediate result: x = %.6f, f(x) = %.6f\n", root, f(root));
            return 0;
          }
    }

    froot = f(root);
    printf("\nRoot: %.6f\nf(x): %.6f\nIterations: %d\nTime: %.6f s\n", root, froot, iter, (double)(t2 - t1) / CLOCKS_PER_SEC);
    return 0;
}

//-------------------------------------------------------------------------------------
double f(double x)
{
    double s = sin(x / 50.0);
    return (x + 1000.0) * s * s - 8.0 * x + 1800.0;
}

//-------------------------------------------------------------------------------------
double df(double x)
 {
    double s = sin(x / 50.0);
    double c = cos(x / 50.0);
    return s * s + ((x + 1000.0) / 50.0) * 2.0 * s * c - 8.0;
}

//-------------------------------------------------------------------------------------
double chord_method(double a, double b, double eps, int max_iter, int step_mode, int *iter_out, int *stop_flag, double *a_out, double *b_out)
 {
    double fa = f(a), fb = f(b), c = a, fc = fa;
    int iter = 0;
    *stop_flag = 0;

    if (step_mode)
    {
        printf("\n=== Chord Method ===\n");
        printf("%10s %-15s %-15s %-15s %-16s\n", "Iteration", "a", "b", "c", "f(c)");
        printf("----------------------------------------------------------------------\n");
    }

    while (iter < max_iter)
    {
        c = (a * fb - b * fa) / (fb - fa);
        fc = f(c);
        iter++;
        if (step_mode)
        {
            printf("%-10d %-15.6f %-15.6f %-15.6f %-16.6f\n", iter, a, b, c, fc);
        }
        if (fabs(fc) < eps || fabs(b - a) < eps)
         break;
        if (fa * fc < 0)
         {
              b = c; fb = fc;
         } else
          {
             a = c; fa = fc;
          }
    }
    if (step_mode)
        printf("----------------------------------------------------------------------\n");

    *iter_out = iter;
    *a_out = a;
    *b_out = b;
    if (iter >= max_iter && !(fabs(fc) < eps || fabs(b - a) < eps))
        *stop_flag = 1;
    return c;
}

//-------------------------------------------------------------------------------------
double bisection_method(double a, double b, double eps, int max_iter, int step_mode, int *iter_out, int *stop_flag, double *a_out, double *b_out)
{
    double c = a, fc = f(a);
    int iter = 0;
    *stop_flag = 0;

    if (step_mode)
    {
        printf("\n=== Bisection Method ===\n");
        printf("%-10s %-15s %-15s %-15s %-16s\n", "Iteration", "a", "b", "c", "f(c)");
        printf("----------------------------------------------------------------------\n");
    }

    while (iter < max_iter)
    {
        c = (a + b) / 2.0;
        fc = f(c);
        iter++;
        if (step_mode)
        {
            printf("%-10d %-15.6f %-15.6f %-15.6f %-16.6f\n", iter, a, b, c, fc);
        }
        if (fabs(fc) < eps || fabs(b - a) < eps)
         break;
        if (f(a) * fc < 0)
          b = c;
        else
          a = c;
    }
    if (step_mode) printf("----------------------------------------------------------------------\n");

    *iter_out = iter;
    *a_out = a;
    *b_out = b;
    if (iter >= max_iter && !(fabs(fc) < eps || fabs(b - a) < eps))
        *stop_flag = 1;
    return c;
}
