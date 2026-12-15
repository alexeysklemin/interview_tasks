// Task174_ptrs.cpp : Реализуйте бинарный поиск в массиве
//

#include <iostream>
#include <vector>

int* ptr_bin_search(std::vector <int> &datas, int compare_value)
{
    int* begin_ptr = datas.data();
    int* finish_ptr = &datas[datas.size() - 1];

    if (datas.empty())
    {
        return nullptr;
    }

    while (begin_ptr <= finish_ptr)
    {
        if (*(begin_ptr + (finish_ptr - begin_ptr) / 2) == compare_value) 
        {
           return begin_ptr = begin_ptr + (finish_ptr - begin_ptr) / 2;
            
        }
            

        if (*(begin_ptr + (finish_ptr - begin_ptr + 1) / 2) < compare_value)
        {

            begin_ptr = begin_ptr + (finish_ptr - begin_ptr + 1) / 2;

        }
        else
        {

            finish_ptr = finish_ptr - (finish_ptr - begin_ptr + 1) / 2;

        }


    }


    //return (*(begin_ptr) == compare_value) ? begin_ptr : nullptr;
    return nullptr;

}

int main()
{
    std::vector <int> datas = { 1,2,3,4,5,6,7,8,9 };
    int search_value = 7;
    int index = {};


        std::ptrdiff_t idx = (ptr_bin_search(datas, search_value) - datas.data());

        if (idx >= 0) {
            std::cout << "Index: " << idx << ", Value: " << datas[idx] << "\n";
        }
        else {
            std::cout << "Not Found.\n";
        }
    
}

//int main()
//{
//    std::vector<int> search_data = { 1,2,3,4,5,7,8,9 };
//    int comp_value = 7;
//    int result = { };
//
//    result = bin_search(search_data, comp_value);
//    std::cout << result << std::endl;
//
//    // Тест 1: Элемент в конце
//    std::vector<int> t1 = { 1, 2, 3, 4, 5 };
//    comp_value = 4;
//    result = bin_search(t1, comp_value);
//    std::cout << result << std::endl;
//
//    // Тест 2: Элемента нет
//    std::vector<int> t2 = { 1, 3, 5 };
//    comp_value = 4;
//    result = bin_search(t2, comp_value);
//    std::cout << result << std::endl;
//
//    // Тест 3: Пустой массив
//    std::vector<int> t3 = {};
//    comp_value = 4;
//    result = bin_search(t3, comp_value);
//    std::cout << result << std::endl;
//
//    // Тест 4: Один элемент (совпадение)
//    std::vector<int> t4 = { 7 };
//    comp_value = 7;
//    result = bin_search(t4, comp_value);
//    std::cout << result << std::endl;
//
//    // Тест 5: Один элемент (не совпадение)
//    std::vector<int> t5 = { 1 };
//    comp_value = 4;
//    result = bin_search(t5, comp_value);
//    std::cout << result << std::endl;
//}