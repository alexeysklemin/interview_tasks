// Task170StdFowardList.cpp : Reverse.cpp : Есть структура по типу «односвязный список». 
// Напишите функцию, которая разворачивает список. 
// То есть, первый элемент становится последним, а последний - первым.
//Решено

#include <iostream>
#include <forward_list>

int main()
{
    std::forward_list <int> list;

    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    list.reverse();

    for (int val : list) {
        std::cout << val << " -> ";
    }
    std::cout << "NULL\n";
}

