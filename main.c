#include <stdio.h>
#include "calculate.h"

int main(void)
{
    float Numeral;
    char Operation[5];
    float Result;

    printf("Число: ");
    scanf("%f", &Numeral);
    printf("Операция (+,-,*,/,pow,sqrt,sin,cos,tan): ");
    scanf("%4s", Operation);

    Result = Calculate(Numeral, Operation);
    printf("%6.2f\n", Result);
    return 0;
}
// Изменение для лабораторной работы 12
