#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace std;

/**
 * @struct Apartment
 * @brief Структура, представляющая информацию о квартире.
 *
 * Структура содержит информацию о номере дома, номере квартиры, количестве комнат,
 * площади, владельце и количестве проживающих.
 */
struct Apartment
{
    int houseNumber;      /**< Номер дома */
    int apartmentNumber;  /**< Номер квартиры */
    int rooms;            /**< Количество комнат */
    float area;           /**< Площадь квартиры */
    string owner;         /**< ФИО владельца квартиры */
    int residents;        /**< Количество проживающих */

    /**
     * @brief Перегрузка оператора < для сравнения квартир.
     * 
     * Сравнивает квартиры по площади, если площади одинаковые — по номеру дома,
     * затем по номеру квартиры, и если номера квартир тоже одинаковые — по владельцу.
     * 
     * @param other Квартира, с которой выполняется сравнение.
     * @return true, если текущая квартира "меньше" другой квартиры.
     */
    bool operator<(const Apartment &other) const
    {
        if (area != other.area)
            return area > other.area;
        if (houseNumber != other.houseNumber)
            return houseNumber < other.houseNumber;
        if (apartmentNumber != other.apartmentNumber)
            return apartmentNumber < other.apartmentNumber;
        return owner < other.owner;
    }

    bool operator>(const Apartment &other) const
    {
        return other < *this;
    }

    bool operator<=(const Apartment &other) const
    {
        return !(*this > other);
    }

    bool operator>=(const Apartment &other) const
    {
        return !(*this < other);
    }
};

/**
 * @brief Функция для чтения данных о квартирах из файла.
 * 
 * Функция читает данные о квартирах из текстового файла, где каждая строка содержит
 * информацию о квартире (номер дома, номер квартиры, количество комнат, площадь,
 * ФИО владельца, количество проживающих).
 * 
 * @param filename Путь к файлу с данными.
 * @param apartments Вектор, в который будут добавлены прочитанные данные.
 */
void readFromFile(const string &filename, vector<Apartment> &apartments)
{
    ifstream file(filename);
    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        Apartment apt;
        string f, i, o;

        ss >> apt.houseNumber >> apt.apartmentNumber >> apt.rooms >> apt.area;

        ss >> f >> i >> o;
        apt.owner = f + " " + i + " " + o;

        ss >> apt.residents;

        apartments.push_back(apt);
    }

    file.close();
}

/**
 * @brief Функция для записи данных о квартирах в файл.
 *
 * @param filename Путь к выходному файлу.
 * @param apartments Вектор квартир для записи.
 */
void writeToFile(const string &filename, const vector<Apartment> &apartments)
{
    ofstream file(filename);
    for (const auto &apt : apartments)
    {
        file << apt.houseNumber << " " << apt.apartmentNumber << " "
             << apt.rooms << " " << apt.area << " "
             << apt.owner << " " << apt.residents << "\n";
    }
    file.close();
}

/**
 * @brief Функция для сортировки массива квартир с использованием сортировки пузырьком.
 * 
 * Сортирует квартиры по площади в убывающем порядке, при одинаковой площади сортирует по номерам дома и квартиры.
 * 
 * @param apartments Вектор квартир, который будет отсортирован.
 */
void bubbleSort(vector<Apartment> &apartments)
{
    int n = apartments.size();
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++)
        {
            if (apartments[j + 1] < apartments[j])
            {
                swap(apartments[j], apartments[j + 1]);
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

/**
 * @brief Функция для сортировки массива квартир с использованием сортировки вставками.
 * 
 * Сортирует квартиры по площади в убывающем порядке, при одинаковой площади сортирует по номерам дома и квартиры.
 * 
 * @param a Вектор квартир, который будет отсортирован.
 */
void insertionSort(vector<Apartment> &a)
{
    long size = a.size();
    Apartment x;
    long i, j;

    for (i = 1; i < size; i++)
    {
        x = a[i];
        for (j = i - 1; j >= 0 && a[j] > x; j--)
        {
            a[j + 1] = a[j];
        }
        a[j + 1] = x;
    }
}

/**
 * @brief Функция для сортировки массива квартир с использованием быстрой сортировки.
 * 
 * @param a Массив квартир, который будет отсортирован.
 * @param N Размер массива.
 */
void quickSort(Apartment *a, long N)
{
    long i = 0, j = N - 1;
    Apartment p = a[N >> 1];

    do
    {
        while (a[i] < p)
            i++;
        while (a[j] > p)
            j--;

        if (i <= j)
        {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    } while (i <= j);

    if (j > 0)
        quickSort(a, j);
    if (N > i)
        quickSort(a + i, N - i);
}

/**
 * @brief Функция для вывода информации о квартирах.
 * 
 * Выводит информацию о каждой квартире: площадь, номер дома, номер квартиры, количество комнат, владельца и количество проживающих.
 * 
 * @param apartments Вектор квартир, данные которых будут выведены.
 */
void PrintAparts(const vector<Apartment> &apartments)
{
    for (const auto &apt : apartments)
    {
        cout << "Area: " << apt.area
             << ", HouseNumber: " << apt.houseNumber
             << ", ApartmentNumber: " << apt.apartmentNumber
             << ", Rooms count: " << apt.rooms
             << ", Owner: " << apt.owner
             << ", Residents count: " << apt.residents << endl;
    }
}

/**
 * @brief Функция для измерения времени сортировки и чтения данных из файла.
 * 
 * Функция замеряет время, затраченное на чтение данных о квартирах из файла и их сортировку.
 * 
 * @param vector_size Размер массива квартир, который будет считан и отсортирован.
 * @return Время в микросекундах, затраченное на выполнение.
 */
float RunFile(long vector_size)
{
    vector<Apartment> apartments;
    string filename = "../aparts_" + to_string(vector_size) + ".txt";

    readFromFile(filename, apartments);

    auto startTime = chrono::high_resolution_clock::now();

    bubbleSort(apartments);

    auto endTime = chrono::high_resolution_clock::now();

    auto duration = chrono::duration_cast<chrono::microseconds>(endTime - startTime);

    writeToFile("output.txt", apartments);

    float res = duration.count();

    return res;
}

/**
 * @brief Основная функция программы.
 * 
 * В этой функции происходит выполнение тестов для различных размеров данных. Для каждого размера массива
 * программа выполняет сортировку и замеряет время выполнения.
 * 
 * @return Код возврата программы.
 */
int main()
{
    vector<long> vector_sizes = {100, 200, 400, 800, 2000, 5000, 10000, 20000, 50000, 75000, 100000};

    for (int i = 0; i < size(vector_sizes); i++)
    {
        cout << endl << endl << vector_sizes[i] << endl << endl;
        for (int j = 0; j < 5; j++)
        {
            cout << RunFile(vector_sizes[i]) << endl;
        }
    };

    return 0;
}