
#include <iostream>
#include <stdexcept>
#include <string>
#include <windows.h>

class Smart_array
{
private:
    int* array;
    int size{};
    int counter{};
public:
    Smart_array(int size_) : size(size_), counter(0)
    {
        array = new int[size]();
    }

    Smart_array(const Smart_array& other)
        : size(other.size), counter(other.counter)
    {
        array = new int[size];
        for (int i = 0; i < counter; i++) {
            array[i] = other.array[i];
        }
    }

    void add_element(int element)
    {
        if (counter < size)
        {
            array[counter] = element;
            counter++;
        }
        else
        {
            throw std::out_of_range("Количество элементов превышено");
        }
    };

    int get_element(int index) const
    {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Индекс вне диапазона");
        }
        return array[index];
    };

    Smart_array& operator=(const Smart_array& other)
    {
        if (this != &other) {
            delete[] array;  
            size = other.size;
            counter = other.counter;
            array = new int[size];
            for (int i = 0; i < counter; i++) {
                array[i] = other.array[i];
            }
        }
        return *this;
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            std::cout << array[i] << " ";
        }
        std::cout << std::endl;
    }

    ~Smart_array() {
        delete[] array;
    }
};
int main(int argc, char* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    try {
        Smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);        

        Smart_array new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);

        std::cout << "Массив arr: " << std::endl;
        arr.print();
        std::cout << "Массив new_arr: " << std::endl;
        new_array.print();

        arr = new_array;

        std::cout << "Массив arr: " << std::endl;
        arr.print();
        std::cout << "Массив new_arr: " << std::endl;
        new_array.print();
        
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }
}
