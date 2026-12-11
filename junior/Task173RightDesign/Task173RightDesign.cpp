// Task173RightDesign.cpp : Реализуйте класс vector.
// Solved

#include <iostream>
#include <string>

template <typename T> class myVector
{
private:
    T* begin = nullptr;
    T* end = nullptr;
    int capacity = {};

    void reallocate()
    {
        // РЕАЛЛОКАЦИЯ: когда место кончилось, переезжаем в бОльший буфер
        // Порядок действий КРИТИЧЕН: нельзя менять шаги местами!

        // 1. Создаем "копию" вектора с размерностью copacity
        size_t old_size = this->end - this->begin;           // Объявляем old_size он 
                                                             // хранит текущий размер
        size_t new_capacity = this->capacity * 2;            // Объявляем new_capacity
                                                             // для дальнейшего изменения capacity
        if (new_capacity == 0) new_capacity = 4;             // Если начинаем с нуля
        
        T* new_data = new T[new_capacity]; //Копия нашего вектора ДО релокации

        // 2. Перенесение данных из "старого" вектора в "новый"
        for (int i = 0; i < size(); ++i) 
        {
            new_data[i] = this->begin[i];
        }

        // 3. Очищаем "старый" вектор
        delete[] this->begin; //Если этого не сделать будет утечка памяти

        // 4. Прописываем "новый" вектор в старый
        this->begin = new_data;             // Перевод "нового" вектра в "настоящий"
        this->end = new_data + old_size;    // Перевод текущего хвоста в вновь расчитанный
        this->capacity = new_capacity;      // Изменение и самого capacity
    }

public:
    myVector() = default;
    //Используется инициализация из объявления полей. Всё работает.


    virtual ~myVector()
    {
        delete[] this->begin;
    }

    ////Обязательно нужен метод для копирования вектора целиком типа вектор_1=вектор_3
    // Оператор присваивания: "взять данные из другого вектора"
    // Важно: проверить на самоприсваивание (v = v) и очистить своё перед копированием
    myVector& operator=(const myVector& other)
    {
        size_t old_size = other.end - other.begin; //Нельзя size(), потому что это размер this, а нам нужен other
        if (this != &other) 
        {                                // Защита от самоприсваивания
            delete[] begin;                 // Освобождаем старую память
            this->capacity = other.capacity;
            begin = new T[this->capacity]; // Выделяем новую и копируем
        }
        for (size_t i = 0; i < old_size; ++i) {     // 2. Цикл: от 0 до old_size-1
            this->begin[i] = other.begin[i];        // 3. Копируем элемент №i
        }
        this->end = this->begin + old_size; //Обязательное обновление конца
        return *this;
    }

    // Логика: если места нет → реаллокация → запись → сдвиг end
    void pushBack(T value)
    {

        if (size()==capacity)
        {
            reallocate();
        }
        T* inputPos;                               //указатель места куда мы вводим новое значение
        inputPos = this->begin + this->size();     //переход на конец вектора прямо сейчас
        *(inputPos) = value;                       //присваиваем к разыменованованому указателю значения
        this->end++;                               //обращаемся не к переменной, а к полю класса
    }

    // Удалить последний элемент (просто сдвигаем end назад)
    void popBack()
    {
        --this->end;
    }

    size_t size() const //const обещает не менять состояние объекта
    {
        return end - begin;
    }


};

int main()
{
    myVector<int> intVector;

    intVector.pushBack(1);
    intVector.pushBack(1);
    intVector.pushBack(1);
    intVector.pushBack(1);
    std::cout << intVector.size() << "\n";
    intVector.popBack();
    std::cout << intVector.size() << "\n";

    std::cout << "\n";
    myVector<std::string> stringVector;

    stringVector.pushBack("1");
    stringVector.pushBack("1");
    stringVector.pushBack("1");
    stringVector.pushBack("1");
    std::cout << stringVector.size() << "\n";
    stringVector.popBack();
    std::cout << stringVector.size() << "\n";

}

