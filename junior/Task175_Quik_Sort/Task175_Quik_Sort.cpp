// Task175_Insertion_Sort.cpp : Реализуйте любую сортировку. Quick Sort 
//Идея: Разделяй и властвуй. Выбираем «опорный» элемент, разбиваем массив на две части (≤ опорного и ≥ опорного), рекурсивно сортируем каждую.
//Логика:
//Функция получает границы left и right.
//Если left >= right → выход(базовый случай рекурсии).
//Выбираем pivot(часто берут средний, случайный или медиану из трёх).
//Разбиение(partition) : два указателя.Один идёт слева, ищет элемент > pivot.
// Другой справа, ищет < pivot.Меняем их местами.Продолжаем, пока указатели не пересекутся.
// Возвращаем индекс, где закончилось разбиение.
// Рекурсивно вызываем сортировку для левой части и для правой.
// Как писать : Рекурсия + отдельная функция разбиения.
// Главная сложность — правильно работать с индексами и не уйти в бесконечную рекурсию.
//


#include <iostream>
template <typename T>
void quick_sort(T* arr, int left, int right)
{
    if (left >= right) return; // Важно что бы базовый случай был выше всех вычислений

    // 1. Кладём пивот в начало (раз идём справа налево)
    int pivot_idx = left + rand() % (right - left + 1);
    int tmp = arr[pivot_idx]; 
    arr[pivot_idx] = arr[right];
    arr[right] = tmp;
    int pivot = arr[right]; // запоминаем ЗНАЧЕНИЕ для сравнений

    
    

    int i = left;
    int j = right;

    for (j = left; j < right; j++)
    {
        if (arr[j] > pivot)
        {
            int tmp = arr[i];                     // 1. Сохраняем arr[i]
            arr[i] = arr[j];                      // 2. Пишем arr[j] в arr[i]
            arr[j] = tmp;                         // 3. Пишем сохранённое в arr[j]
            i++;                                  // 4. Сдвигаем границу
        }
        
    }


    // ОЧЕНЬ ВАЖНО своп значений происходит за один проход функции, 
    // я имею ввиду за один шаг рекурсии
    int temp = arr[i];
    arr[i] = arr[right];
    arr[right] = temp;
    int p = i;
    
    // Функция void return нет
    quick_sort(arr, p+1, right);
    quick_sort(arr, left, p - 1);
}



int main()
{
    int arr[] = { 4,6,9,2,2,7,1,6 };
    int right = (sizeof(arr) / sizeof(arr[0])-1);
    int left = 0;

    quick_sort(arr, left, right);

    for (auto x : arr)
    {
        std::cout << x << "\t";
    }
}



//void quick_sort(std::vector<int>& arr, int left, int right) {
//    if (left >= right) return;
//
//    auto partition = [&](int l, int r) {
//        int pivot = arr[r];
//        int i = l;
//        for (int j = l; j < r; ++j) {
//            if (arr[j] < pivot) {
//                std::swap(arr[i], arr[j]);
//                i++;
//            }
//        }
//        std::swap(arr[i], arr[r]);
//        return i;
//        };
//
//    int p = partition(left, right);
//    quick_sort(arr, left, p - 1);
//    quick_sort(arr, p + 1, right);
//}