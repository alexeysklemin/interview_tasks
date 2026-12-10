// Task174.cpp : Реализуйте бинарный поиск в массиве
// Solved

#include <iostream>
#include <vector>

int bin_search(std::vector<int>& datas, int search_value)
{
    int begin = 0;
    int finish = static_cast<int>(datas.size()) - 1;

    if (datas.empty())
    {
        return -1;
    }

    while (begin < finish)
    {
        if (datas[begin + (finish - begin + 1) / 2] == search_value)
            return begin + (finish - begin + 1) / 2;

        if (datas[begin + (finish - begin + 1) / 2] < search_value)
        {
            
            begin = begin + (finish - begin + 1) / 2;
         
        }
        else
        {
            
            finish = finish - (finish - begin + 1) / 2;
          
        }

        
    }

    
    return (datas[begin] == search_value) ? begin : -1;
}

int main()
{
    std::vector<int> search_data = {1,2,3,4,5,7,8,9};
    int comp_value = 7;
    int result = { };

    result = bin_search(search_data, comp_value);
    std::cout << result << std::endl;

    // Тест 1: Элемент в конце
    std::vector<int> t1 = { 1, 2, 3, 4, 5 };
    comp_value = 4;
    result = bin_search(t1, comp_value);
    std::cout << result << std::endl;

    // Тест 2: Элемента нет
    std::vector<int> t2 = { 1, 3, 5 };
    comp_value = 4;
    result = bin_search(t2, comp_value);
    std::cout << result << std::endl;

    // Тест 3: Пустой массив
    std::vector<int> t3 = {};
    comp_value = 4;
    result = bin_search(t3, comp_value);
    std::cout << result << std::endl;

    // Тест 4: Один элемент (совпадение)
    std::vector<int> t4 = { 7 };
    comp_value = 7;
    result = bin_search(t4, comp_value);
    std::cout << result << std::endl;

    // Тест 5: Один элемент (не совпадение)
    std::vector<int> t5 = { 1 };
    comp_value = 4;
    result = bin_search(t5, comp_value);
    std::cout << result << std::endl;
}
