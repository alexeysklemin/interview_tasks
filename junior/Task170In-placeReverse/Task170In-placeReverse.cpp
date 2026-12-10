// Task170 In-place Reverse.cpp : Есть структура по типу «односвязный список». 
// Напишите функцию, которая разворачивает список. 
// То есть, первый элемент становится последним, а последний - первым.
//Решено


#include <iostream>
#include <iterator>

//Value structure
struct Node
{
    int val;
    Node* next;  //обязательное без него никак 
};
//Node* new_node = new Node;  // Создали узел
//new_node->val = val;        // Вручную задали значение
//new_node->next = nullptr;   // Вручную обнулили указатель! (Критично!)

//Class of list
class FList
{
    Node* head;
    FList(const FList&) = delete;
    FList& operator=(const FList&) = delete;

public:
    FList() : head(nullptr) {};

    // getter of head
    Node* getHead() const {
        return head;
    }

    // Метод для обновления головы (нужен только для этой операции)
    void setHead(Node* new_head) {
        head = new_head;
    }

    void push_front(int val) {
        Node* new_node = new Node;  // Создали узел
        new_node->val = val;        // Вручную задали значение
        new_node->next = head;
        head = new_node;
    }

    // Деструктор - освобождает память
    ~FList()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

};


int main()

{
    FList flist;
    int value = {};

    flist.push_front(1);
    flist.push_front(2);
    flist.push_front(3);

    Node* current = flist.getHead();
    Node* prev = nullptr;
    int size = {};

    while (current != nullptr) //current, а не current->next потому что мы уже присвоили 
                                // ему начало списка Node* current = flist.getHead();
    {
        size++;
        current = current->next;
    }

    int count = {};

    while (count < (size-1))
    {
        // 1. Начинаем поиск с головы. Значения в цикле нужно выставить заново.
        Node* prev = nullptr;
        Node* current = flist.getHead();

        while (current->next != nullptr)  // Ищем ПОСЛЕДНИЙ узел (останавливаемся, когда next == nullptr)
        {
            prev = current;  //обязательно нужен предыдущий указатель
            current = current->next;
        }

        value = current->val;
        // Вырезаем последний из хвоста
        if (prev != nullptr) {  // Если список из >1 элемента
            prev->next = nullptr;  // Обрезаем связь
            delete current;         // Освобождаем память
        }
        flist.push_front(value);
        count++;
    }

    // 1. Получаем указатель на голову списка
    Node* current_print = flist.getHead();

    // 2. Проходим по всем узлам
    while (current_print != nullptr) {
        std::cout << current_print->val;      // Печатаем значение узла

        // Если есть следующий узел — печатаем стрелку
        if (current_print->next != nullptr) {
            std::cout << " -> ";
        }

        // Переходим к следующему узлу
        current_print = current_print->next;
    }

    // 3. В конце всегда печатаем NULL
    std::cout << " -> NULL" << std::endl;
}


//int main()
//{
//    FList flist;
//
//    // Создаем список: 3 -> 2 -> 1 -> NULL
//    flist.push_front(1);
//    flist.push_front(2);
//    flist.push_front(3);
//
//
//    // === РАЗВОРОТ УКАЗАТЕЛЕЙ (In-Place Reverse) ===
//
//    // Три указателя (твои локальные переменные)
//    Node* prev = nullptr;                    // "Хвост" перевернутой части
//    Node* current = flist.getHead();         // Текущий узел, который обрабатываем
//    Node* next_temp = nullptr;               // Временное хранение следующего узла
//
//    // Один цикл — проходим по списку ровно один раз
//    while (current != nullptr) {
//        next_temp = current->next;  // 1. запоминаем куда идти дальше (пока не потеряли)
//        current->next = prev;        // 2. разворачиваем текущий узел смотрит назад
//        prev = current;              // 3. сдвигаем prev переходит на текущий узел
//        current = next_temp;         // 4. делаем шаг: переходим к следующему узлу
//    }
//
//    // После цикла: prev указывает на НОВУЮ голову (бывший последний узел)
//    flist.setHead(prev);  // Обновляем голову списка
//
//    // === Печать ПОСЛЕ разворота ===
//    std::cout << "After:  ";
//    print_ptr = flist.getHead();
//    while (print_ptr != nullptr) {
//        std::cout << print_ptr->val;
//        if (print_ptr->next != nullptr) std::cout << " -> ";
//        print_ptr = print_ptr->next;
//    }
//    std::cout << " -> NULL" << std::endl;
//
//    return 0;
//}