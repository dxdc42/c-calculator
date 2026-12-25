/* Name:    Calculator
 * Purpose: Calculating simple integers
 * Author:  dxdc42
*/
#include <stdio.h>

    int main(void)
    {
        float x, y;
        char o;

        printf("Enter the first number: ");
        scanf("%f", &x);
        x = x + 0.0;

        printf("Enter the second number: ");
        scanf("%f", &y);

        printf("Enter your operator(+, -, *, /): ");
        scanf("%c, &o");

        printf("The Answer is: %.2f", x + y);


        return 0;
    }