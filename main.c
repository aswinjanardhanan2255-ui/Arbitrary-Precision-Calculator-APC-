#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "apc.h"

int main(int argc, char *argv[])                       //command line arguments
{
    Number n1, n2, res;                                //linked list for num1,num2,result initialisation
    n1.head = n1.tail = NULL;             
    n2.head = n2.tail = NULL;
    res.head = res.tail = NULL;

    if (argc != 4)                                      //we are passing only 4 arguments
    {
        printf("Usage: ./apc.exe <num1> <op> <num2>\n");   //prompt message
        return 0;
    }

    /*printf("argv[2] = %s\n", argv[2]);        // debugging
    printf("operator read = %c\n", argv[2][0]);  // debugging*/

    char op = argv[2][0];                               //extract the operator from CLA for operation

    build_number(&n1, argv[1]);                        //1st and 3rd arguments string to numer conversion for linked list
    build_number(&n2, argv[3]);

    if (op == '+')                                     //operator checking
    {
        printf("\nAddition will be performed:\n");
        printf("%s + %s=",argv[1],argv[3]);
        addition(&n1, &n2, &res);
    }
    else if (op == '-')
    {
        printf("\nSubtraction will be performed:\n");  
        printf("%s - %s=",argv[1],argv[3]);
        subtraction(&n1, &n2, &res);
    }
    else if (op == '*')
    {
        printf("\nMultiplication will be performed:\n");
        printf("%s * %s=",argv[1],argv[3]);
        multiplication(&n1, &n2, &res);
    }
    else if (op == '/')
    {
        printf("\nDivision will be performed:\n");
        printf("%s / %s=",argv[1],argv[3]);
        division(&n1, &n2, &res);
    }
    else
    {
        printf("Invalid operator\n");
        return 0;
    }

    if (res.sign == -1)                       //for checking the result sign 
        printf("-");

    print_number(&res);                       //result printing function
    printf("\n");

    return 0;
}
