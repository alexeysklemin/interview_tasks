// Task170.cpp : Есть структура по типу «односвязный список». 
// Напишите функцию, которая разворачивает список. 
// То есть, первый элемент становится последним, а последний - первым.
//    std::forward_list<int> list = {1, 2, 3, 4, 5};
    
    // В forward_list нет .size() в C++11!
    // size_t size = list.size();  // Ошибка в C++11!
    
    // Используем distance из <iterator>
//size_t size = std::distance(list.begin(), list.end());
//std::cout << "Размер: " << size << std::endl;  // 5
//Solved

#include <iostream>
#include <iterator>

//Value structure
struct Node
{
    int val;
    Node* next;  //обязательное без него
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
    FList forward_list;
    FList reverse_list;
    int value = 0;
   
    forward_list.push_front(3);
    forward_list.push_front(2);
    forward_list.push_front(1);

    Node* current = forward_list.getHead(); //current node of list без геттера ВАЩЕ никак

    while (current != nullptr)
    {
        value = current->val;
        reverse_list.push_front(value);
        current = current->next;
    }


    
    Node* reverse_current = reverse_list.getHead();
    while (reverse_current != nullptr)
    {
        std::cout << reverse_current->val;
        if (reverse_current->next) std::cout << " -> ";
        reverse_current = reverse_current->next;
    }
    std::cout << " -> NULL\n";
}

