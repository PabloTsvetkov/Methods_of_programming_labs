#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <vector>

using namespace std;

vector<string> maleNames = {"Иван", "Петр", "Алексей", "Максим", "Дмитрий", "Константин", "Сергей", "Михаил", "Роман", "Андрей"};
vector<string> femaleNames = {"Анна", "Мария", "Светлана", "Екатерина", "Ольга", "Ирина", "Татьяна", "Наталья", "Юлия", "Елена"};
vector<string> maleSurnames = {"Иванов", "Петров", "Сидоров", "Михайлов", "Александров", "Васильев", "Кузнецов", "Попов", "Морозов", "Смирнов"};
vector<string> femaleSurnames = {"Иванова", "Петрова", "Сидорова", "Михайлова", "Александрова", "Васильева", "Кузнецова", "Попова", "Морозова", "Смирнова"};
vector<string> malePatronymics = {"Иванович", "Петрович", "Алексеевич", "Максимович", "Дмитриевич", "Константинович", "Сергеевич", "Михайлович", "Романович", "Андреевич"};
vector<string> femalePatronymics = {"Ивановна", "Петровна", "Алексеевна", "Максимовна", "Дмитриевна", "Константиновна", "Сергеевна", "Михайловна", "Романовна", "Андреевна"};

// обычные случайные числа в дипазоне от мин до макс
int getRandom(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

// фио
string generateName(bool isMale)
{
    string name = (isMale ? maleNames[getRandom(0, maleNames.size() - 1)] : femaleNames[getRandom(0, femaleNames.size() - 1)]);
    string surname = (isMale ? maleSurnames[getRandom(0, maleSurnames.size() - 1)] : femaleSurnames[getRandom(0, femaleSurnames.size() - 1)]);
    string patronymic = (isMale ? malePatronymics[getRandom(0, malePatronymics.size() - 1)] : femalePatronymics[getRandom(0, femalePatronymics.size() - 1)]);
    return surname + " " + name + " " + patronymic;
}

// добавляем новую запись в файл
void generateApartment(ofstream &file)
{
    int houseNumber = getRandom(1, 100);
    int apartmentNumber = getRandom(1, 120);
    int rooms = getRandom(1, 6);
    float area = rooms * 20 + getRandom(-10, 30) + getRandom(0, 9) / 10.0;


    int residents = getRandom(1, 7);
    bool isMale = getRandom(0, 1);

    string owner = generateName(isMale);

    file << houseNumber << " "
         << apartmentNumber << " "
         << rooms << " "
         << area << " "
         << owner << " "
         << residents << "\n";
}

void writeToFile(int count)
{
    string fileName = "C:\\Users\\pcvet\\cpp_projects\\programming_methods\\aparts_" + to_string(count) + ".txt";
    ofstream file(fileName);

    for (int i = 1; i <= count; ++i)
    {
        generateApartment(file);
    }

    file.close();
}

int main()
{
    srand(100);

    ofstream file("C:\\Users\\pcvet\\cpp_projects\\programming_methods\\apartments.txt");

    vector<int> amounts = {100, 200, 400, 800, 2000, 5000, 10000, 20000, 50000, 75000, 100000, 500000, 1000000};

    for (int i = 0; i < size(amounts); i++)
    {
        writeToFile(amounts[i]);
    }

    file.close();
    return 0;
}