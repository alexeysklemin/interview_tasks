// Task174_ptrs.cpp : Реализуйте бинарный поиск в массиве
//

#include <iostream>
#include <vector>

int* ptr_bin_search(std::vector <int> &datas, int compare_value)
{
    int* begin_ptr = datas.data();
    int* finish_ptr = &datas[datas.size() - 1];

    while (begin_ptr < finish_ptr)
    {
        if (*(begin_ptr + (finish_ptr - begin_ptr) / 2) == compare_value) 
        {
            begin = begin_ptr + (finish_ptr - begin_ptr) / 2;
        }
            return begin;

        if (datas[begin + (finish - begin + 1) / 2] < compare_value)
        {

            begin = begin + (finish - begin + 1) / 2;

        }
        else
        {

            finish = finish - (finish - begin + 1) / 2;

        }


    }


    return (datas[begin] == compare_value) ? begin : -1;

}

int main()
{
    std::vector <int> datas = { 1,2,3,4,5,6,7,8,9 };
    int search_value = 7;
    int index = {};

 
  //      std::vector<int> vec = { 2, 5, 8, 12, 16, 23 };

        std::ptrdiff_t idx = ptr_bin_search(datas, search_value);

        if (idx >= 0) {
            std::cout << "Индекс: " << idx << ", значение: " << datas[idx] << "\n";
        }
        else {
            std::cout << "Не найдено.\n";
        }
    
}

