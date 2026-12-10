// LRUCache.cpp : LRU Cache (Least Recently Used)
//Реализуй структуру данных LRU Cache со следующими операциями :
//get(key) - получить значение по ключу, вернуть - 1 если ключа нет
//put(key, value) - добавить / обновить ключ - значение
//Если кэш переполнен, нужно удалить наименее недавно используемый элемент.
//Требования :
//    Обе операции должны работать за O(1)
//    Ёмкость кэша задаётся при создании
//

#include <memory>
#include <stdexcept>
#include <algorithm>
#include <iostream>

template<typename T>
class MyDeque {
private:
    static constexpr size_t BLOCK_SIZE = 2;

    T** map_;
    size_t map_size_;
    size_t start_;
    size_t size_;
    size_t capacity_;        // Максимальное количество элементов

    // Вспомогательные функции
    size_t block_index(size_t pos) const {
        return pos / BLOCK_SIZE;
    }

    size_t offset_in_block(size_t pos) const {
        return pos % BLOCK_SIZE;
    }

    // Выделение нового блока
    T* allocate_block() {
        return static_cast<T*>(::operator new(sizeof(T) * BLOCK_SIZE));
    }

    // Освобождение блока
    void deallocate_block(T* block) {
        ::operator delete(block);
    }

    // Инициализация
    void create_map(size_t capacity) {
        capacity_ = capacity;
        // Вычисляем сколько блоков нужно для capacity
        size_t needed_blocks = (capacity + BLOCK_SIZE - 1) / BLOCK_SIZE;
        map_size_ = std::max<size_t>(needed_blocks + 2, 8);

        map_ = static_cast<T**>(::operator new(sizeof(T*) * map_size_));
        std::uninitialized_fill(map_, map_ + map_size_, nullptr);

        // Начинаем с середины, чтобы было место для push_front
        start_ = (map_size_ * BLOCK_SIZE) / 2;
        size_ = 0;
    }

    // Проверка и выделение блока
    void ensure_block(size_t pos) {
        size_t block = block_index(pos);
        if (block >= map_size_) {
            reallocate_map(block + 1);
        }
        if (map_[block] == nullptr) {
            map_[block] = allocate_block();
        }
    }

    // Перераспределение карты
    void reallocate_map(size_t needed_blocks) {
        size_t new_map_size = map_size_;
        while (new_map_size <= needed_blocks) {
            new_map_size *= 2;
        }

        T** new_map = static_cast<T**>(::operator new(sizeof(T*) * new_map_size));
        std::uninitialized_fill(new_map, new_map + new_map_size, nullptr);

        size_t offset = (new_map_size - map_size_) / 2;

        // Копируем только используемые блоки
        size_t first_block = block_index(start_);
        size_t last_block = block_index(start_ + size_ - 1);

        for (size_t i = first_block; i <= last_block && i < map_size_; ++i) {
            new_map[offset + (i - first_block)] = map_[i];
        }

        ::operator delete(map_);
        map_ = new_map;
        map_size_ = new_map_size;
        start_ = (offset * BLOCK_SIZE) + (start_ % BLOCK_SIZE);
    }

    // Удаление первого элемента (самого старого)
    void pop_front_internal() {
        if (size_ == 0) return;

        size_t block = block_index(start_);
        size_t offset = offset_in_block(start_);

        // Уничтожаем объект
        map_[block][offset].~T();

        ++start_;
        --size_;

        // Если блок стал пустым, можно освободить его (опционально)
        // Но для LRU лучше не освобождать, чтобы избежать лишних аллокаций
    }

public:
    // Конструктор с указанием ёмкости
    explicit MyDeque(size_t capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("Capacity must be greater than 0");
        }
        create_map(capacity);
    }

    // Деструктор
    ~MyDeque() {
        clear();
        for (size_t i = 0; i < map_size_; ++i) {
            if (map_[i] != nullptr) {
                deallocate_block(map_[i]);
            }
        }
        ::operator delete(map_);
    }

    // Добавление в конец с автоматическим удалением старых элементов
    void push_back(const T& value) {
        // Если достигли ёмкости - удаляем самый старый элемент
        if (size_ >= capacity_) {
            pop_front_internal();
        }

        size_t pos = start_ + size_;
        ensure_block(pos);

        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);

        new (&map_[block][offset]) T(value);
        ++size_;
    }

    void push_back(T&& value) {
        if (size_ >= capacity_) {
            pop_front_internal();
        }

        size_t pos = start_ + size_;
        ensure_block(pos);

        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);

        new (&map_[block][offset]) T(std::move(value));
        ++size_;
    }

    // Добавление в начало (перемещает элемент в начало, удаляя последний если нужно)
    void push_front(const T& value) {
        if (size_ >= capacity_) {
            // Если достигли ёмкости - удаляем последний элемент
            pop_back_internal();
        }

        if (start_ == 0) {
            // Нужно сдвинуть данные
            shift_right();
        }

        size_t pos = start_ - 1;
        ensure_block(pos);

        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);

        new (&map_[block][offset]) T(value);
        --start_;
        ++size_;
    }

    // Удаление последнего элемента
    void pop_back_internal() {
        if (size_ == 0) return;

        size_t pos = start_ + size_ - 1;
        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);

        map_[block][offset].~T();
        --size_;
    }

    // Сдвиг данных вправо (для push_front)
    void shift_right() {
        size_t new_start = start_ + BLOCK_SIZE;
        size_t last_pos = start_ + size_;
        size_t last_block = block_index(last_pos);

        if (last_block >= map_size_) {
            reallocate_map(last_block + 1);
        }

        // Сдвигаем элементы вправо на BLOCK_SIZE
        for (size_t i = size_; i > 0; --i) {
            size_t src_pos = start_ + i - 1;
            size_t dst_pos = start_ + i;

            size_t src_block = block_index(src_pos);
            size_t src_offset = offset_in_block(src_pos);
            size_t dst_block = block_index(dst_pos);
            size_t dst_offset = offset_in_block(dst_pos);

            if (map_[dst_block] == nullptr) {
                map_[dst_block] = allocate_block();
            }

            // Перемещаем элемент
            new (&map_[dst_block][dst_offset]) T(std::move(map_[src_block][src_offset]));
            map_[src_block][src_offset].~T();
        }
        start_ = new_start;
    }

    // Доступ по индексу
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        size_t pos = start_ + index;
        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);
        return map_[block][offset];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        size_t pos = start_ + index;
        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);
        return map_[block][offset];
    }

    // Доступ к первому и последнему элементам
    T& front() {
        if (size_ == 0) {
            throw std::runtime_error("Deque is empty");
        }
        size_t block = block_index(start_);
        size_t offset = offset_in_block(start_);
        return map_[block][offset];
    }

    T& back() {
        if (size_ == 0) {
            throw std::runtime_error("Deque is empty");
        }
        size_t pos = start_ + size_ - 1;
        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);
        return map_[block][offset];
    }

    // Размер и ёмкость
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ >= capacity_; }

    // Очистка
    void clear() {
        while (size_ > 0) {
            pop_back_internal();
        }
    }

    // Проверка наличия элемента (линейный поиск)
    bool contains(const T& value) const {
        for (size_t i = 0; i < size_; ++i) {
            if ((*this)[i] == value) {
                return true;
            }
        }
        return false;
    }

    // Перемещение элемента в конец (для LRU)
    void move_to_back(size_t index) {
        if (index >= size_) return;
        if (index == size_ - 1) return; // Уже в конце

        T value = std::move((*this)[index]);

        // Сдвигаем элементы влево
        for (size_t i = index; i < size_ - 1; ++i) {
            (*this)[i] = std::move((*this)[i + 1]);
        }

        // Добавляем в конец
        size_t pos = start_ + size_ - 1;
        size_t block = block_index(pos);
        size_t offset = offset_in_block(pos);
        map_[block][offset] = std::move(value);
    }

    // Итераторы
    class iterator {
    private:
        MyDeque* deque_;
        size_t index_;

    public:
        iterator(MyDeque* d, size_t idx) : deque_(d), index_(idx) {}

        T& operator*() { return (*deque_)[index_]; }
        T* operator->() { return &(*deque_)[index_]; }

        iterator& operator++() { ++index_; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }
        iterator& operator--() { --index_; return *this; }
        iterator operator--(int) { iterator tmp = *this; --(*this); return tmp; }

        bool operator==(const iterator& other) const {
            return index_ == other.index_;
        }
        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size_); }
};


int main() {
    std::cout << "LRU Cache Test" << std::endl;

    // Создаём кэш на 3 элемента
    MyDeque<int> dq(3);

    dq.push_back(1);
    dq.push_back(2);
    dq.push_back(3);

    std::cout << "Size: " << dq.size() << std::endl;
    std::cout << "Capacity: " << dq.capacity() << std::endl;

    // Добавляем 4-й элемент - удалится первый
    dq.push_back(4);

    for (size_t i = 0; i < dq.size(); ++i) {
        std::cout << dq[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}

//#include <unordered_map>
//#include <list>
//#include <stdexcept>
//
//class LRUCache {
//private:
//    int capacity;
//    std::list<std::pair<int, int>> items_list;  // key, value
//    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> cache_map;
//
//    void move_to_front(std::list<std::pair<int, int>>::iterator it) {
//        items_list.splice(items_list.begin(), items_list, it);
//    }
//
//public:
//    LRUCache(int capacity) : capacity(capacity) {
//        if (capacity <= 0) {
//            throw std::invalid_argument("Capacity must be greater than 0");
//        }
//    }
//
//    int get(int key) {
//        auto it = cache_map.find(key);
//        if (it == cache_map.end()) {
//            return -1;  // Не найдено
//        }
//
//        // Перемещаем в начало (самый свежий)
//        move_to_front(it->second);
//        return it->second->second;
//    }
//
//    void put(int key, int value) {
//        auto it = cache_map.find(key);
//
//        if (it != cache_map.end()) {
//            // Ключ уже есть - обновляем значение и перемещаем в начало
//            it->second->second = value;
//            move_to_front(it->second);
//            return;
//        }
//
//        // Новый ключ
//        if (cache_map.size() >= capacity) {
//            // Удаляем наименее используемый (последний в списке)
//            int lru_key = items_list.back().first;
//            items_list.pop_back();
//            cache_map.erase(lru_key);
//        }
//
//        // Добавляем в начало
//        items_list.emplace_front(key, value);
//        cache_map[key] = items_list.begin();
//    }
//}; Правильное решение