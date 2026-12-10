// 175_Radix_Sort.cpp : Реализуйте любую сортировку. Radix Sort.
// Идея: Сортируем не целиком, а по разрядам: сначала по единицам, потом по десяткам, сотням и т.д. Используем стабильную сортировку на каждом шаге.
// Логика:
// Находим число с максимальным количеством цифр → это количество проходов.
// Для каждого разряда(с младшего к старшему) :
// Берём текущую цифру каждого числа(через % 10, / 10 или работу со строками).
// Сортируем массив только по этой цифре, используя стабильный алгоритм(обычно Counting Sort).
// Стабильность критична : порядок, установленный на прошлых шагах, не должен ломаться.
// После последнего разряда массив полностью отсортирован.
// Как писать мысленно : Внешний цикл по количеству разрядов → внутри вызов стабильной сортировки 
// по текущей цифре.
// Нюанс : Не требует сравнений, работает за O(d·(n + k)).
// Идеальна для телефонов, IP - адресов, строк фиксированной длины.
// На собеседовании джуну достаточно знать идею и область применения.
// 

#include <iostream>
#include <array>

// LSD version (Least Significant Digit) с младшего разряда к старшему.

void separateNegativesAndPositives(int* arr, size_t size)
{
    int negCount = 0;
    for (int i = 0; i < size; ++i) {
        if (arr[i] < 0) negCount++;
    }
    int posCount = size - negCount;


    int* negative = new int[negCount];
    int* positive = new int[posCount];


    int ni = 0, pi = 0;
    for (int i = 0; i < size; ++i)
    {
        if (arr[i] < 0) negative[ni++] = arr[i];
        else positive[pi++] = arr[i];
    }

    auto lsdSort = [](int* subArr, int subSize)
        {
            if (subSize <= 1) return;


        };

    delete[] negative;
    delete[] positive;

}

void sortPositivePart(int* positiveArr, size_t posSize)
{

}

void sortNegativePart(int* negativeArr, size_t negSize)
{

}

void mergeResults(int* arr, int* negativeArr, int* positiveArr)
{

}


void radixSort(int* arr, int size) {
    separateNegativesAndPositives(arr, size); // Разделили
    sortPositivePart(positiveArr, posSize);   // Отсортировали плюс
    sortNegativePart(negativeArr, negSize);   // Отсортировали минус
    mergeResults(arr, negativeArr, positiveArr); // Собрали
}

//// MSD version (Most Significant Digit) со старшего разряда к младшему.
//void radixSort(int* arr, int size)
//{
//
//}

int main()
{
	int arr[] = { -8, -10, -3, -2, -1, 0, 1, 2, 11, 3, 4, 802 };
	size_t size = sizeof(arr) / sizeof(arr[0]);


	radixSort(arr, size);

	for (auto a : arr)
	{
		std::cout << a << "\t";
	}
}


// Когда НЕ использовать
// Если числа имеют разную длину, придётся дополнять нулями(но это решаемо).
// Если разрядов много(например, 64 - битные числа → d = 20) лучше быстрая сортировка O(n log n)
// может быть быстрее на практике из - за констант.
// Для чисел с плавающей точкой — сложно(придётся возиться с битами).