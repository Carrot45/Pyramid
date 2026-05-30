#include <iostream>
#include <bit>
#include <string>
#include <windows.h>

void print_pyramid(int* array, int size);
void search_in_pyramid(int* array, int size);
bool getOperation(int num, int size);
enum class Operation {up, left, right, exit_};
using enum Operation;
int get_up(int* array, int num);
int to_the_left(int size, int num);
int to_the_right(int size, int num);
void current_location(int* array, int num);

int main(int argc, char* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int size{ 6 };
    int* arr = new int[size] {1, 3, 6, 5, 9, 8};
    print_pyramid(arr, size);
    search_in_pyramid(arr, size);
    delete[] arr;
    return EXIT_SUCCESS;
}

void print_pyramid(int* array, int size)
{
    std::cout << "Исходный массив: ";
    for (int item{}; item < size; item++)
    {
        std::cout << array[item] << " ";
    }
    std::cout << std::endl;
    std::cout << "Пирамида:" << std::endl;
    std::cout << "0 root " << array[0] << std::endl;
    for (int item{ 1 }; item < size; item++)
    {
        std::cout << (std::bit_width(static_cast<unsigned int>(item) + 1) - 1); // уровень

        if (item % 2 == 1)   // левый или правый потомок
        {
            std::cout << " left(" << array[((item - 1) / 2)] << ") ";
        }
        else
        {
            std::cout << " right(" << array[((item - 2) / 2)] << ") ";
        }

        std::cout << array[item] << std::endl;
    }
    std::cout << std::endl;
}

void search_in_pyramid(int* array, int size)
{
    Operation op{};
    std::string input{};
    int number{};
    std::cout << "Вы находитесь здесь: 0 root 1 " << std::endl;
    while (true)
    {
        std::cout << "Введите команду:  ";
        std::cin >> input;
        if (input == "up") { op = up; }
        else if (input == "left") { op = left; }
        else if (input == "right") { op = right; }
        else if (input == "exit") { op = exit_; }
        else 
        { 
            std::cout << "Неверная команда!";
            continue;
        }
        switch (op)
        {
        case Operation::up:
        number = get_up(array, number); 
        break;

        case Operation::left:
        number = to_the_left(size, number); 
        current_location(array, number);
        break;

        case Operation::right:
        number = to_the_right(size, number); 
        current_location(array, number);
        break;

        case Operation::exit_:
            return;

        default:
            break;
        }
    }
}

bool getOperation(int num, int size)
{
    if ((num >= 0) && (num < size)) 
    {
        return true;
    }
    else
    {
        return false;
    }
}

int get_up(int* array, int num)
{
    if (num == 0)
    {
        std::cout << "Ошибка! Отсутствует родитель" << std::endl;
        std::cout << "Вы находитесь здесь : 0 root 1" << std::endl;
        num = 0;
        return num;
    }
    else
    {
        if (num % 2 == 1)   
        {
            num = ((num - 1) / 2);
        }
        else
        {
            num = ((num - 2) / 2);
        }
        current_location(array, num);
        return num;
    }
}

int to_the_left(int size, int num)
{
    int new_num = 2 * num + 1;
    if (getOperation(new_num, size))
    {
        std::cout << "Ok" << std::endl;
        return new_num;
    }
    else
    {
        std::cout << "Ошибка! Отсутствует левый потомок" << std::endl;
        return num;
    }
}

int to_the_right(int size, int num)
{
    int new_num = 2 * num + 2; 
    if (getOperation(new_num, size))
    {
        std::cout << "Ok" << std::endl;
        return new_num;
    }
    else
    {
        std::cout << "Ошибка! Отсутствует правый потомок" << std::endl;
        return num;
    }
}

void current_location(int* array, int num)
{
    std::cout << "Вы находитесь здесь: ";
    std::cout << (std::bit_width(static_cast<unsigned int>(num) + 1) - 1); // уровень

    if (num % 2 == 1)   // левый или правый потомок
    {
        std::cout << " left(" << array[((num - 1) / 2)] << ") ";
    }
    else
    {
        std::cout << " right(" << array[((num - 2) / 2)] << ") ";
    }

    std::cout << array[num] << std::endl;
}
