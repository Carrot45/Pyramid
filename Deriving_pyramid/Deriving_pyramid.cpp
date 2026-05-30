#include <iostream>
#include <bit>
#include <string>
#include <windows.h>

void print_pyramid(int* array, int size);

int main(int argc, char* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int size{ 6 };
    int* arr = new int[size] {1, 3, 6, 5, 9, 8};
    print_pyramid(arr, size);
    delete[] arr;
    int size1{ 8 };
    int* arr1 = new int[size1] {94, 67, 18, 44, 55, 12, 6, 42};
    print_pyramid(arr1, size1);
    delete[] arr1;
    int size2{ 10 };
    int* arr2 = new int[size2] {16, 11, 9, 10, 5, 6, 8, 1, 2, 4};
    print_pyramid(arr2, size2);
    delete[] arr2;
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
