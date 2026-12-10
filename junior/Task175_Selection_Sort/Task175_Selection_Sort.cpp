// Task175_Selection_Sort.cpp : Реализуйте любую сортировку. Selection sort
// Идея: Каждый раз ищем самый маленький элемент в оставшейся части и ставим его на своё финальное место.
//Логика:
//Начинаем с индекса i = 0.
//Ищем минимальный элемент во всём массиве от i до конца.
//Меняем его местами с элементом на позиции i.
//Увеличиваем i и повторяем, пока не дойдём до конца.
//Как писать : Внешний цикл по i, внутри цикл поиска минимума(запоминаем minIndex), 
// после поиска — один обмен. Нет вложенных обменов, всегда ровно n проходов поиска.

// Solved

#include <iostream>


template <typename T>
void selection_sort(T* arr, size_t size_arr)
{
    if (size_arr <= 1) return; // защита от пустого данного
    size_t i = 0;

    while (i < size_arr - 1)
    {
        size_t idxMin = i;
        size_t j = i + 1;

        while (j < size_arr)
        {
           
            if (arr[j] < arr[idxMin])
            {
                idxMin = j;
            }
            j++;
        }

        
        if (idxMin != i)
        {
            T tmp = arr[i];      
            arr[i] = arr[idxMin];
            arr[idxMin] = tmp;
        }

        i++;
        // не забываем сбрасывать индексы и временные переменные 
    }
}

int main()
{
    int arr[] = { 5, 1, 3, 2, 5, 0, 9, 6 };
    size_t size = sizeof(arr) / sizeof(arr[0]);  // вычисляем размер массива

    selection_sort(arr, size);

    for (int x : arr) std::cout << x << " ";
}

