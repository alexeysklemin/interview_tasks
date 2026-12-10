// Task169StringVer.cpp : Посчитайте количество единиц в произвольном числе.
//Solved

#include <iostream>
#include <string>
#include <sstream>

class Solution
{
public:
    int calconenumber(long long number)
    {
        std::string newNumber;
        std::stringstream ss;
        ss << number;
        ss >> newNumber;

        int count = 0;
        
        for (int i = 0; i < newNumber.length(); ++i)
        {
           
            
                count++;
           
        }
        return count;
    }
};

int main()
{
    long long number = 123141561718111;

    Solution solution;

    std::cout << solution.calconenumber(number);
   
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

