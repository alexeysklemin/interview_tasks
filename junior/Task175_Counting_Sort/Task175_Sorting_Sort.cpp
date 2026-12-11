// Task175_Counting_Sort.cpp : Реализуйте любую сортировку. Counting sort.
// Идея: Не сравниваем элементы между собой, а просто считаем, сколько раз встречается каждое значение, 
// а потом собираем массив заново.
// Логика:
// Находим максимальное число в массиве → max_val.
// Создаём вспомогательный массив count длиной max_val + 1, заполняем нулями.
// Проходим по исходному массиву : для каждого числа x делаем count[x]++.
// Теперь идём по count и раскладываем числа в результат : если count[3] == 2, 
// значит тройку в итоговый массив пишем два раза подряд.
// (Для стабильности делают чуть сложнее : превращают count в префиксные суммы и заполняют результат с конца, 
// но для понимания хватит базовой версии.)
// Как писать мысленно : Два прохода(подсчёт → сборка).Нет вложенных циклов, нет сравнений arr[i] > arr[j].
// Нюанс: Работает только для целых чисел с известным диапазоном.Если числа от 0 до 10⁶, 
// массив count займёт много памяти.
// На собеседовании важно сказать : O(n + k), стабильная, не in - place, применяется в спецзадачах.
// Решено

#include <memory>
#include <iostream>
#include <algorithm>

template <typename T>
void countingSort(T* arr, int size)
{
	T max_val = arr[0];
	for (int i = 0; i < size; i++)
	{
		if (arr[i] > max_val)
		{
			max_val = arr[i];
		}
	}

	T* rra = new T[max_val + 1] {};

	for (int a = 0; a < size; ++a)
	{
		rra[arr[a]]++; // Как раз "подсчет" количества конкретных значений
	}

	int pos = 0;
	for (int j = 0; j <= max_val; ++j)  // j - это само число
	{
		while (rra[j] > 0)  // rra[j] - сколько раз j встретилось
		{
			arr[pos] = j;    // Кладем число j в массив
			pos++;           // Переходим к следующей позиции
			rra[j]--;        // Уменьшаем счетчик
		}
	}
	delete[] rra;

}

int main()
{
   int arr[] = { 4, 2, 2, 8, 3, 3, 1 };
   size_t size = sizeof(arr) / sizeof(arr[0]);


   countingSort(arr, size);

   for (auto a : arr)
   {
	   std::cout << a << "\t";
   }
}

//Боевой вариант
//template<typename RandomIt, typename KeyExtractor = std::identity>
//void counting_sort(RandomIt first, RandomIt last, KeyExtractor key = {}) {
//    if (first == last) return;
//
//    using Value = std::decay_t<decltype(key(*first))>;
//
//    // 1. Находим диапазон
//    auto [min_it, max_it] = std::minmax_element(first, last,
//        [&key](const auto& a, const auto& b) { return key(a) < key(b); });
//
//    Value min_val = key(*min_it), max_val = key(*max_it);
//    if (min_val > max_val) return; // пустой диапазон
//
//    // 2. Проверяем, не слишком ли велик диапазон для Counting Sort
//    if (static_cast<size_t>(max_val - min_val) > 10'000'000) {
//        // Fallback: не применяем Counting Sort для огромных диапазонов
//        return;
//    }
//
//    // 3. Счётчик через vector (безопасно + RAII)
//    std::vector<size_t> counts(static_cast<size_t>(max_val - min_val) + 1, 0);
//
//    // 4. Подсчёт
//    for (auto it = first; it != last; ++it) {
//        counts[static_cast<size_t>(key(*it) - min_val)]++;
//    }
//
//    // 5. Расстановка (нестабильная версия, как у тебя)
//    auto out = first;
//    for (size_t i = 0; i < counts.size(); ++i) {
//        while (counts[i]-- > 0) {
//            *out++ = static_cast<Value>(i + min_val);
//        }
//    }
//}
// Counting Sort + отрицательные числа (идея)
// 1. Найти min и max
// 2. offset = -min_val (если min_val < 0)
// 3. индекс = value + offset
// 4. размер массива = max_val - min_val + 1

// Пример: [-3, 0, 5]
// min = -3, max = 5, offset = 3
// -3 + 3 = 0 → counts[0]++
//  0 + 3 = 3 → counts[3]++
//  5 + 3 = 8 → counts[8]++