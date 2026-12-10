// Task172.cpp : ƒл€ структуры типа односв€зный список напишите функцию вставки элемента.
//Solved

#include <iostream>
#include <iterator>


struct ListNode
{
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

//Class of list
class FList
{
    ListNode* head;
    FList(const FList&) = delete;
    FList& operator=(const FList&) = delete;

public:
    FList() : head(nullptr) {};

    // getter of head
    ListNode* getHead() const {
        return head;
    }

    // ћетод дл€ обновлени€ головы (нужен только дл€ этой операции)
    void setHead(ListNode* new_head) {
        head = new_head;
    }

    void push_front(int val) {
        ListNode* new_node = new ListNode;  // —оздали узел
        new_node->val = val;        // ¬ручную задали значение
        new_node->next = head;
        head = new_node;
    }

    // ƒеструктор - освобождает пам€ть
    ~FList()
    {
        while (head != nullptr)
        {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

};

int main()
{
    FList flist;

    // —оздание цепочки в одну строку в соответствии с конструктором
//ListNode(int x, ListNode *next) : val(x), next(next) {}
    ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4))));
    
    int insertData = 5;
    int it = 2;
    ListNode* current = flist.getHead();
    flist.setHead(head); //об€зательно устанавливаем изначально указатель в голову списка
    int size = {};

    while (current != nullptr) //current, а не current->next потому что мы уже присвоили 
        // ему начало списка Node* current = flist.getHead();
    {
        size++;
        current = current->next;
    }

    current= flist.getHead();

    for (int i = 0; i < it; i++)
    {
        current = current->next;
    }
    //current->val = insertData; - «амена текущего значени€
    ListNode* new_node = new ListNode(insertData); //Ёто лишь создание узла. 
                                                   //Ќужно сделать еще все переставить
    // 2. Ќовый узел указывает на того, кто был "дальше"
    new_node->next = current->next;//новый узел в позицию следующий

    // 3. “екущий узел теперь указывает на новый
    current->next = new_node; //текущий указатель в позицию нового узла

    // 1. ѕолучаем указатель на голову списка
    ListNode* current_print = flist.getHead();

    // 2. ѕроходим по всем узлам
    while (current_print != nullptr) {
        std::cout << current_print->val;      // ѕечатаем значение узла

        // ≈сли есть следующий узел Ч печатаем стрелку
        if (current_print->next != nullptr) {
            std::cout << " -> ";
        }

        // ѕереходим к следующему узлу
        current_print = current_print->next;
    }

    // 3. ¬ конце всегда печатаем NULL
    std::cout << " -> NULL" << std::endl;

}


