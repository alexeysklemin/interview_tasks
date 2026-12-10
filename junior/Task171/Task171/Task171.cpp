// Task171.cpp : Напишите реализацию функции int atoi (const char *str); преобразования строки в число.
//Solved

#include <iostream>
#include <algorithm>

int myAtoi(const char* str)
{
    int number = 0;
    int counter = strlen(str);

    

  

    while (*str != '\0')
    {
     
        counter--;
        number = number+((*str-'0')*pow(10, counter));
        str++;
        
    
    }
    return number;
}

int main()

{
    const char* str ="1234";

    std::cout << myAtoi(str)<<"\n";
}



