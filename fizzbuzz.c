
/*
 Author: Dane Wilson
 Program: Fizzbuzz Game
 Inputs a number and counts from 0 up to that number, if it is divisible by 3 it says "fizz", if divisible by 5 it says "buzz", if divisible by both 3 and 5 it says "fizzbuzz"
 */
#include <stdio.h>
#include <stdlib.h>

void main(void){
    int input = 0;
    int acc = 0;    //Accumulator variable

    printf("Input a number: ");
    scanf("%d", &input);

    while (acc < (input + 1)) {
        if (acc == 0) {
            printf("%d\n", acc);
        } else if (acc % 3 == 0 && acc % 5 == 0) {
            printf("fizzbuzz\n");
        } else if (acc % 5 == 0) {
            printf("buzz\n");
        } else if (acc % 3 == 0) {
            printf("fizz\n");
        } else { 
            printf("%d\n", acc);
        }
        acc++;
    }

}