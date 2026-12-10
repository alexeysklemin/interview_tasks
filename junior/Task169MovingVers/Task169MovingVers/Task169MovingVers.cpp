// Task169MovingVers.cpp : Посчитайте количество единиц в произвольном числе.
//Solved

#include <iostream>

int main()
{
    int count = 0;
    long long int number = 0;
    number = 123141561718111;
    while (number != 0)
    {
        
       long long int shifted_number = number >> 4;
       int isolated_bit = number & 1;

        number = shifted_number;
        if (isolated_bit == 1)
        {
            count++;
        }
    }
    std::cout << count;
}



