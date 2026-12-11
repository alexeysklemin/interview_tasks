// Task173.cpp : 173. Реализуйте класс vector.
// Solved

#include <iostream>
#include <string>

//class intVector
//{
//    int* begin=nullptr;
//    int size = 0;
//
//public:
//    intVector()
//    {
//        size = 1;
//        this->begin = new int[size];  // Выделение памяти в куче
//        
//    }
//
//    virtual ~intVector()
//    {
//        delete[] begin;
//    }
//
//    intVector(const intVector& iV)
//    {
//
//    }
//
//    //возвращать нужно неконстантную 
//    //ссылку(intVector&), иначе вы не сможете делать цепочки присваиваний(a = b = c).
//    intVector& operator = (const intVector& iV)
//    {
//
//    }
//
//private:
//    int copacity(int size)
//    {
//        return size * 2;
//    }
//    //проверяем соответствет ли размер copacity (copacity=size * 2) поэтому проверка на 2ку
//    bool isPowerOfTwo(int n) //n - это размер вектора, то есть size
//    {
//        return ((n & (n - 1)) == 0) ? true : false;   
//    }
//
//    void reallocate()
//    {
//        // 1. Создаем "копию" вектора с размерностью copacity
//        int* new_data = new int[copacity(this->size)];
//
//        // 2. Перенесение данных из "старого" вектора в "новый"
//        for (int i = 0; i < this->size; ++i) {
//            new_data[i] = this->begin[i];
//        }
//
//        // 3. Очищаем "старый" вектор
//        delete[] this->begin; //Если этого не сделать будет утечка памяти
//
//        // 4. Прописываем "новый" вектор в старый
//        this->begin = new_data;
//    }
//
//
//public:
//    void pushBack(int value)
//    {
//        std::cout << this->size << "\n";
//
//        if (isPowerOfTwo(this->size))
//        {
//            reallocate();
//        }                                     
//        int* inputPos;                           //указатель места куда мы вводим новое значение
//        inputPos = this->begin + this->size;     //переход на конец вектора прямо сейчас
//        *(inputPos) = value;                     //присваиваем к разыменованованому указателю значения
//        this->size++;                            //обращаемся не к переменной, а к полю класса
//    }
//
//};

template <typename T> class anyVector //Именно такой порядок eсли мы делаем template
                                      //template - обозначает что это шаблон
                                      //<typename T> - любой (шаблонный) тип
{
    T* begin = nullptr;
    int size = 0;

public:
    anyVector()
    {
        size = 1;
        this->begin = new T[size];  // Выделение памяти в куче

    }

    virtual ~anyVector()
    {
        delete[] begin;
    }

    anyVector(const anyVector& iV)
    {

    }

    //возвращать нужно неконстантную 
    //ссылку(anyVector&), иначе вы не сможете делать цепочки присваиваний(a = b = c).
    anyVector& operator = (const anyVector& iV)
    {

    }

private:
    int copacity(int size)
    {
        return size * 2;
    }
    //проверяем соответствет ли размер copacity (copacity=size * 2) поэтому проверка на 2ку
    bool isPowerOfTwo(int n) //n - это размер вектора, то есть size
    {
        return ((n & (n - 1)) == 0) ? true : false;
    }

    void reallocate()
    {
        // 1. Создаем "копию" вектора с размерностью copacity
        T* new_data = new T[copacity(this->size)]; //Все типы данных, в том числе
                                                   //copacity должны ссответствовать 
                                                   //типу вводимых данных
        //new T[copacity(this->size)] — это не «счётчик», а «заказ на строительство»
        //new - Выделяет сырую память в куче
        //T - 	Говорит, какой тип объектов строить в этой памяти
        //[N] - Говорит, сколько таких объектов построить
        
        // 2. Перенесение данных из "старого" вектора в "новый"
        for (int i = 0; i < this->size; ++i) {
            new_data[i] = this->begin[i];
        }

        // 3. Очищаем "старый" вектор
        delete[] this->begin; //Если этого не сделать будет утечка памяти

        // 4. Прописываем "новый" вектор в старый
        this->begin = new_data;
    }


public:
    void pushBack(T value)
    {
        std::cout << this->size << "\n";

        if (isPowerOfTwo(this->size))
        {
            reallocate();
        }
        T* inputPos;                           //указатель места куда мы вводим новое значение
        inputPos = this->begin + this->size;     //переход на конец вектора прямо сейчас
        *(inputPos) = value;                     //присваиваем к разыменованованому указателю значения
        this->size++;                            //обращаемся не к переменной, а к полю класса
    }

};

int main()
{
    anyVector <std::string> vec; //желаемый тип ПЕРЕД названием класса
                                 //Если забыл anyVector - это "тип" класса не имя

    vec.pushBack("10");
    vec.pushBack("20");
    vec.pushBack("30");
    
}

