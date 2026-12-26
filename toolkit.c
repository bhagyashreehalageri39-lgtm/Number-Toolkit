
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

int readNumber(const char *message, int *number)
{
    char input[100];
    char *end;

    printf("%s", message);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    errno = 0;
    long value = strtol(input, &end, 10);

    if (end == input || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX)
    {
        printf("Invalid input! Please enter an integer.\n");
        return 0;
    }

    while (*end == ' ' || *end == '\t')
        end++;

    if (*end != '\n' && *end != '\0')
    {
        printf("Invalid input! Please enter an integer.\n");
        return 0;
    }

    *number = (int)value;
    return 1;
}

// 1. Prime number check
void primeCheck(int n)
{
    int prime = 1;

    if (n < 2)
        prime = 0;

    for (int i = 2; i <= n / i; i++)
    {
        if (n % i == 0)
        {
            prime = 0;
            break;
        }
    }

    if (prime)
        printf("%d is a Prime Number.\n", n);
    else
        printf("%d is not a Prime Number.\n", n);
}

// 2. Factorial
void factorial(int n)
{
    unsigned long long fact = 1;

    if (n < 0)
    {
        printf("Factorial is not defined for negative numbers.\n");
        return;
    }

    if (n > 20)
    {
        printf("Number too large for this factorial program.\n");
        return;
    }

    for (int i = 1; i <= n; i++)
        fact *= i;

    printf("Factorial of %d = %llu\n", n, fact);
}

// 3. Fibonacci series (n terms)
void fibonacci(int n)
{
    unsigned long long a = 0, b = 1, next;

    if (n < 0)
    {
        printf("Enter a non-negative number.\n");
        return;
    }

    if (n == 0)
    {
        printf("No terms to display.\n");
        return;
    }

    printf("Fibonacci Series: ");

    for (int i = 1; i <= n; i++)
    {
        printf("%llu ", a);

        if (i < n)
        {
            if (ULLONG_MAX - a < b)
            {
                printf("\nSeries limit reached.\n");
                return;
            }

            next = a + b;
            a = b;
            b = next;
        }
    }

    printf("\n");
}

// 4. Reverse a number
void reverseNumber(int n)
{
    long long num = n;
    int sign = num < 0 ? -1 : 1;

    if (num < 0)
        num = -num;

    long long reverse = 0;

    while (num > 0)
    {
        reverse = reverse * 10 + num % 10;
        num /= 10;
    }

    printf("Reverse = %lld\n", reverse * sign);
}

// 5. Multiplication table
void multiplicationTable(int n)
{
    printf("Multiplication Table of %d:\n", n);

    for (int i = 1; i <= 10; i++)
        printf("%d x %d = %lld\n", n, i, (long long)n * i);
}

// 6. Diamond pattern
void diamond(int n)
{
    if (n < 1 || n > 20)
    {
        printf("Enter diamond size between 1 and 20.\n");
        return;
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= 2 * i - 1; j++)
            printf("*");

        printf("\n");
    }

    for (int i = n - 1; i >= 1; i--)
    {
        for (int j = 1; j <= n - i; j++)
            printf(" ");

        for (int j = 1; j <= 2 * i - 1; j++)
            printf("*");

        printf("\n");
    }
}

// Main function
int main()
{
    int choice, n;

    do
    {
        printf("\n========== NUMBER TOOLKIT ==========\n");
        printf("1. Prime Number Check\n");
        printf("2. Factorial\n");
        printf("3. Fibonacci Series\n");
        printf("4. Reverse a Number\n");
        printf("5. Multiplication Table\n");
        printf("6. Diamond Pattern\n");
        printf("7. Exit\n");
        printf("====================================\n");

        if (!readNumber("Enter your choice: ", &choice))
            continue;

        switch (choice)
        {
            case 1:
                if (readNumber("Enter a number: ", &n))
                {
                    if (n < 0)
                        printf("Negative numbers are not allowed.\n");
                    else
                        primeCheck(n);
                }
                break;

            case 2:
                if (readNumber("Enter a number: ", &n))
                    factorial(n);
                break;

            case 3:
                if (readNumber("Enter number of terms: ", &n))
                    fibonacci(n);
                break;

            case 4:
                if (readNumber("Enter a number: ", &n))
                    reverseNumber(n);
                break;

            case 5:
                if (readNumber("Enter a number: ", &n))
                    multiplicationTable(n);
                break;

            case 6:
                if (readNumber("Enter diamond size: ", &n))
                    diamond(n);
                break;

            case 7:
                printf("Thank you for using Number Toolkit!\n");
                break;

            default:
                printf("Invalid choice! Please select 1 to 7.\n");
        }

    } while (choice != 7);

    return 0;
}
