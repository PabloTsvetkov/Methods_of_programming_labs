// ============================================================================
// LAB 2 — main.cpp с построчными комментариями для подготовки к защите
// Оригинал: lab2/main.cpp
// Поиск ВСЕХ вхождений квартир по ФИО владельца:
//   1) линейный, 2) BST, 3) RBT, 4) хэш-таблица, 5) std::multimap
// ============================================================================

#include <iostream>   // cout, cerr, endl — консольный ввод/вывод
#include <fstream>    // ifstream, ofstream — потоки файлов
#include <sstream>    // stringstream — поток на основе строки (парсинг)
#include <string>     // std::string
#include <vector>     // std::vector — динамический массив
#include <map>        // std::map / std::multimap — упорядоченные ассоциативные контейнеры
#include <chrono>     // часы для замера времени

using namespace std;

// ============================================================================
// СТРУКТУРА "КВАРТИРА" (та же, что в лабе 1)
// ============================================================================
struct Apartment
{
    int houseNumber;
    int apartmentNumber;
    int rooms;
    float area;
    string owner;       // ключ поиска по заданию
    int residents;

    // operator< нужен, потому что multimap внутри использует упорядоченность
    // ключей (RB-tree). Но у нас ключ multimap — string (owner), а не Apartment.
    // Однако оператор оставлен для совместимости с возможной сортировкой объектов.
    bool operator<(const Apartment &other) const {
        if (area != other.area) return area > other.area;
        if (houseNumber != other.houseNumber) return houseNumber < other.houseNumber;
        if (apartmentNumber != other.apartmentNumber) return apartmentNumber < other.apartmentNumber;
        return owner < other.owner;
    }
    bool operator>(const Apartment &other) const { return other < *this; }
    bool operator<=(const Apartment &other) const { return !(*this > other); }
    bool operator>=(const Apartment &other) const { return !(*this < other); }
};

// ============================================================================
// ЧТЕНИЕ КВАРТИР ИЗ ФАЙЛА (то же, что в лабе 1)
// ============================================================================
void readFromFile(const string &filename, vector<Apartment> &apartments)
{
    ifstream file(filename);
    if (!file.is_open())                  // проверяем успешность открытия
    {
        cout << "Error: cannot open " << filename << endl;
        return;                            // без файла дальше нет смысла
    }
    string line;
    while (getline(file, line))           // читаем по строкам до EOF
    {
        stringstream ss(line);             // строка → поток
        Apartment apt;
        string f, i, o;                    // фамилия/имя/отчество (три "слова")
        ss >> apt.houseNumber >> apt.apartmentNumber >> apt.rooms >> apt.area;
        ss >> f >> i >> o;
        apt.owner = f + " " + i + " " + o; // склеиваем ФИО через пробел
        ss >> apt.residents;
        apartments.push_back(apt);         // копируем в конец вектора
    }
    file.close();
}

// ============================================================================
// 1) ЛИНЕЙНЫЙ ПОИСК
// Сложность: O(n) — проходим весь массив.
// Преимущества: ноль предобработки.
// ============================================================================
vector<Apartment> linearSearch(const vector<Apartment> &a, const string &key)
{
    vector<Apartment> result;
    for (const auto &apt : a)             // range-based for по вектору
        if (apt.owner == key)              // сравнение строк ==
            result.push_back(apt);          // копия в результат
    return result;                          // возврат вектора (NRVO/move в C++17)
}

// ============================================================================
// 2) БИНАРНОЕ ДЕРЕВО ПОИСКА (BST)
// Правило: левый потомок < узла, правый ≥ узла.
// Равные ключи при вставке идут вправо. В searchAll ниже сделан более надежный
// рекурсивный поиск: если нашли равный ключ, добавляем его и проверяем оба поддерева.
// ============================================================================
struct BSTNode
{
    string key;        // ключ для упорядочивания (у нас owner)
    Apartment value;   // хранимый объект
    BSTNode *left;     // указатель на левого потомка (nullptr = пусто)
    BSTNode *right;    // указатель на правого потомка
};

// ----- вставка ---------------------------------------------------------------
BSTNode *bstInsert(BSTNode *node, const string &key, const Apartment &apt)
//      ^^^^^^^^^^^
//      возвращает указатель на корень поддерева (важно: после вставки
//      может быть НОВЫЙ узел, если node был nullptr)
{
    if (node == nullptr)
        return new BSTNode{key, apt, nullptr, nullptr};
        // ^^^ создаем новый узел в куче.
        // {...} — инициализация полей по порядку: key, value, left, right.

    if (key < node->key)                  // меньше → идем влево
        node->left = bstInsert(node->left, key, apt);
        // node->left = ... обязательно нужно: рекурсивный вызов вернет
        // новый узел, мы должны "подцепить" его к node как левого потомка.
    else                                  // больше или равно → идем вправо
        node->right = bstInsert(node->right, key, apt);
        // ВАЖНО: ветка else обрабатывает И >, И ==. Это дает правую цепочку дубликатов.

    return node;                          // возвращаем неизменный текущий узел
}

// ----- поиск первого вхождения -----------------------------------------------
BSTNode *bstSearch(BSTNode *node, const string &key)
{
    if (node == nullptr || node->key == key) return node;
    // ^^^ либо уперлись в пустоту (nullptr), либо нашли — оба случая возвращают node.

    if (key < node->key) return bstSearch(node->left, key);  // меньше → влево
    return bstSearch(node->right, key);                       // больше/равно → вправо
}

// ----- поиск ВСЕХ вхождений (ключевая функция лабы) --------------------------
void bstSearchAllRec(BSTNode *node, const string &key, vector<Apartment> &result)
{
    if (node == nullptr) return;           // пустое поддерево — выход

    if (key < node->key)
        bstSearchAllRec(node->left, key, result);   // все подходящие могут быть только слева
    else if (key > node->key)
        bstSearchAllRec(node->right, key, result);  // все подходящие могут быть только справа
    else
    {
        result.push_back(node->value);        // текущий узел подходит
        bstSearchAllRec(node->left, key, result);
        bstSearchAllRec(node->right, key, result);
        // При равном ключе проверяем обе стороны. Для обычного BST это немного
        // осторожнее, чем нужно, зато логика совпадает с RBT, где после поворотов
        // равные ключи могут оказаться не только в правой цепочке.
    }
}

vector<Apartment> bstSearchAll(BSTNode *root, const string &key)
{
    vector<Apartment> result;
    bstSearchAllRec(root, key, result);    // result передается по ссылке и заполняется внутри
    return result;
}

// ----- освобождение памяти всего дерева --------------------------------------
void bstFree(BSTNode *node)
{
    if (!node) return;                    // пустой узел — выходим
    bstFree(node->left);                  // сначала освобождаем потомков
    bstFree(node->right);                 //   (постфиксный обход)
    delete node;                          // затем сам узел
    // Если бы порядок был обратный — после delete указатели left/right
    // обращались бы к освобожденной памяти (undefined behavior).
}

// ============================================================================
// 3) КРАСНО-ЧеРНОЕ ДЕРЕВО (RBT)
// ============================================================================
enum Color { RED, BLACK };               // enum — целочисленный тип с именами

struct RBNode
{
    string key;
    Apartment value;
    Color color;                          // RED или BLACK
    RBNode *left, *right, *parent;        // три указателя: потомки + родитель
};

RBNode *NIL;                              // глобальный страж-лист, всегда черный.
                                          // Используется вместо nullptr — упрощает код.

// ----- ЛЕВЫЙ ПОВОРОТ ----------------------------------------------------------
// До:  x          После:  y
//     / \                / \
//    α   y              x   γ
//       / \            / \
//      β   γ          α   β
void rotateLeft(RBNode *&root, RBNode *x)
//              ^^^^^^^^^^^^^^ ссылка на корень: вдруг x был корнем — обновим
{
    RBNode *y = x->right;                 // y — правый потомок x
    x->right = y->left;                    // β становится правым потомком x
    if (y->left != NIL) y->left->parent = x; // обновляем родителя β

    y->parent = x->parent;                 // y занимает место x
    if (x->parent == NIL)        root = y; // если x был корнем — теперь y корень
    else if (x == x->parent->left) x->parent->left = y;
    else                            x->parent->right = y;

    y->left = x;                           // x становится левым потомком y
    x->parent = y;
}

// ----- ПРАВЫЙ ПОВОРОТ (зеркально) --------------------------------------------
void rotateRight(RBNode *&root, RBNode *x)
{
    RBNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL) y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)        root = y;
    else if (x == x->parent->right) x->parent->right = y;
    else                            x->parent->left = y;
    y->right = x;
    x->parent = y;
}

// ----- ВОССТАНОВЛЕНИЕ КЧ-ИНВАРИАНТА ПОСЛЕ ВСТАВКИ ----------------------------
// Алгоритм по Кормену: 3 случая (+ зеркальные).
void fixInsert(RBNode *&root, RBNode *z)
{
    // Пока есть конфликт "красный-красный" (родитель красный).
    // Если родитель черный — все хорошо, выходим.
    while (z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            // Родитель z — ЛЕВЫЙ сын деда.
            RBNode *y = z->parent->parent->right;  // y — "дядя" z (правый сын деда)

            if (y->color == RED)
            {
                // ====== СЛУЧАЙ 1: дядя КРАСНЫЙ — перекраска без поворотов ======
                // Перекрашиваем отца и дядю в черный, деда — в красный.
                // Теперь "конфликт" может возникнуть у деда → продолжаем выше.
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;             // продолжаем фикс с деда
            }
            else
            {
                // Дядя ЧеРНЫЙ.
                if (z == z->parent->right)
                {
                    // ====== СЛУЧАЙ 2: зигзаг — левый поворот вокруг отца ======
                    // После него ситуация превращается в случай 3.
                    z = z->parent;
                    rotateLeft(root, z);
                }
                // ====== СЛУЧАЙ 3: правый поворот вокруг деда + перекраска ======
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(root, z->parent->parent);
            }
        }
        else
        {
            // Зеркальный случай: родитель z — ПРАВЫЙ сын деда.
            RBNode *y = z->parent->parent->left;   // дядя — левый сын деда
            if (y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    rotateRight(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateLeft(root, z->parent->parent);
            }
        }
    }
    root->color = BLACK;                  // корень всегда черный (правило 2)
}

// ----- ВСТАВКА В RBT ---------------------------------------------------------
void rbInsert(RBNode *&root, const string &key, const Apartment &apt)
{
    RBNode *z = new RBNode;               // выделяем память под новый узел
    z->key = key;
    z->value = apt;
    z->color = RED;                        // новый узел — всегда КРАСНЫЙ
                                           // (это нарушает мин. число правил)
    z->left = z->right = z->parent = NIL; // все ссылки сначала на NIL-страж

    // Обычный BST-спуск, чтобы найти место.
    RBNode *y = NIL, *x = root;            // y — будущий родитель, x — текущий
    while (x != NIL)
    {
        y = x;                             // запоминаем родителя
        x = (key < x->key) ? x->left : x->right;  // выбираем направление
        //   ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
        //   тернарный оператор: условие ? "если true" : "если false"
    }

    z->parent = y;                         // прицепляем z под y
    if (y == NIL)          root = z;       // дерево было пустым — z стал корнем
    else if (key < y->key) y->left = z;    // y больше — z слева
    else                   y->right = z;   // y меньше или равен — z справа

    fixInsert(root, z);                    // восстанавливаем КЧ-свойства
}

// ----- ПОИСК В RBT (как в BST, только используем NIL вместо nullptr) ---------
RBNode *rbSearch(RBNode *node, const string &key)
{
    if (node == NIL || node->key == key) return node;
    if (key < node->key) return rbSearch(node->left, key);
    return rbSearch(node->right, key);
}

// ----- ПОИСК ВСЕХ ВХОЖДЕНИЙ В RBT -------------------------------------------
void rbSearchAllRec(RBNode *node, const string &key, vector<Apartment> &result)
{
    if (node == NIL) return;               // в RBT пустой ребенок — это NIL, а не nullptr

    if (key < node->key)
        rbSearchAllRec(node->left, key, result);
    else if (key > node->key)
        rbSearchAllRec(node->right, key, result);
    else
    {
        result.push_back(node->value);
        rbSearchAllRec(node->left, key, result);
        rbSearchAllRec(node->right, key, result);
        // ВАЖНО: в RBT повороты могут переместить равные ключи так, что они будут
        // не только справа. Поэтому при совпадении проверяем оба поддерева.
    }
}

vector<Apartment> rbSearchAll(RBNode *root, const string &key)
{
    vector<Apartment> result;
    rbSearchAllRec(root, key, result);
    return result;
}

// ----- ОСВОБОЖДЕНИЕ ПАМЯТИ RBT -----------------------------------------------
void rbFree(RBNode *node)
{
    if (node == NIL) return;
    rbFree(node->left);
    rbFree(node->right);
    delete node;
}

// ============================================================================
// 4) ХЭШ-ТАБЛИЦА (метод цепочек, polynomial hash P=31)
// ============================================================================
const int TABLE_SIZE = 100003;            // простое число — снижает коллизии
                                           // при «случайно регулярных» ключах

struct HashNode
{
    string key;
    Apartment value;
    HashNode *next;                        // следующий узел в цепочке
};

HashNode *hashTable[TABLE_SIZE];          // массив указателей (голов цепочек)
                                           // глобальный: автоматически инициализирован нулями
int collisionCount = 0;                   // счетчик коллизий

// ----- ХЭШ-ФУНКЦИЯ ------------------------------------------------------------
// h(s) = (s[0] + s[1]*p + s[2]*p² + … + s[n-1]*p^(n-1)) mod TABLE_SIZE
int hashFunc(const string &s)
{
    long long h = 0, p_pow = 1;
    const int p = 31;                      // популярный выбор для строк
    for (unsigned char c : s)              // unsigned, чтобы кириллица/UTF-8 не давали отриц.
    {
        h = (h + c * p_pow) % TABLE_SIZE;  // добавляем вклад текущего символа
        p_pow = (p_pow * p) % TABLE_SIZE;  // умножаем степень на p
    }
    return (int)h;                         // приведение long long → int безопасно: h < TABLE_SIZE
}

// ----- ВСТАВКА В ХЭШ-ТАБЛИЦУ -------------------------------------------------
void hashInsert(const string &key, const Apartment &apt)
{
    int h = hashFunc(key);
    if (hashTable[h] != nullptr)           // ячейка занята — это коллизия
        collisionCount++;
    hashTable[h] = new HashNode{key, apt, hashTable[h]};
    //   ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
    //   Вставка в ГОЛОВУ списка: новый узел указывает на старую голову.
    //   Это O(1), независимо от длины цепочки.
}

// ----- ПОИСК ВСЕХ ВХОЖДЕНИЙ В ХЭШЕ -------------------------------------------
vector<Apartment> hashSearchAll(const string &key)
{
    vector<Apartment> result;
    HashNode *cur = hashTable[hashFunc(key)];  // голова цепочки
    while (cur)                                // идем по цепочке до конца
    {
        if (cur->key == key)                   // ключ совпал — добавляем
            result.push_back(cur->value);
        cur = cur->next;                       // следующий узел цепочки
    }
    return result;
}

// ----- ОЧИСТКА ХЭШ-ТАБЛИЦЫ ----------------------------------------------------
void hashClear()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode *cur = hashTable[i];
        while (cur)
        {
            HashNode *next = cur->next;       // СОХРАНЯЕМ next ДО delete!
            delete cur;                        // освобождаем текущий
            cur = next;                        // идем дальше
        }
        hashTable[i] = nullptr;                // обнуляем ячейку
    }
    collisionCount = 0;
}

// ============================================================================
// ЗАМЕР ВРЕМЕНИ ПОИСКА ПО ВСЕМ МЕТОДАМ ДЛЯ ОДНОГО РАЗМЕРА N
// ============================================================================
void RunSearch(long n)
{
    vector<Apartment> apartments;

    // Пробуем два варианта пути к файлу:
    string path = "aparts_" + to_string(n) + ".txt";
    ifstream testf(path);
    if (!testf.good()) path = "../" + path;    // если из lab2/ — ищем в родителе
    testf.close();

    readFromFile(path, apartments);

    if (apartments.empty())
    {
        cout << "Skipping n=" << n << " (file not found or empty)" << endl;
        return;
    }

    string key = apartments[0].owner;          // ключ для поиска — ФИО первого
                                                // (гарантированно найдется хоть один)

    // ----- СТРОИМ ВСЕ СТРУКТУРЫ ДАННЫХ (время построения не замеряем!) -----
    BSTNode *bstRoot = nullptr;
    for (auto &apt : apartments)
        bstRoot = bstInsert(bstRoot, apt.owner, apt);

    RBNode *rbRoot = NIL;
    for (auto &apt : apartments)
        rbInsert(rbRoot, apt.owner, apt);

    hashClear();                                // на каждом N — заново
    for (auto &apt : apartments)
        hashInsert(apt.owner, apt);

    multimap<string, Apartment> mm;             // STL-контейнер с повторяющимися ключами
    for (auto &apt : apartments)
        mm.insert({apt.owner, apt});            // {ключ, значение} — pair

    // ----- ПРОВЕРКА КОРРЕКТНОСТИ: ВСЕ МЕТОДЫ ДОЛЖНЫ НАЙТИ ОДИНАКОВОЕ КОЛИЧЕСТВО -----
    int linearCount = (int)linearSearch(apartments, key).size();
    int bstCount = (int)bstSearchAll(bstRoot, key).size();
    int rbCount = (int)rbSearchAll(rbRoot, key).size();
    int hashCount = (int)hashSearchAll(key).size();

    int mmCount = 0;
    auto checkRange = mm.equal_range(key);
    for (auto it = checkRange.first; it != checkRange.second; ++it)
        mmCount++;

    cout << endl << "n=" << n << "  collisions=" << collisionCount << "  found=" << linearCount << endl;
    if (linearCount != bstCount || linearCount != rbCount || linearCount != hashCount || linearCount != mmCount)
    {
        cout << "Warning: different result counts: "
             << "linear=" << linearCount << " "
             << "bst=" << bstCount << " "
             << "rbt=" << rbCount << " "
             << "hash=" << hashCount << " "
             << "multimap=" << mmCount << endl;
    }

    float t;                                    // суммарное время по 5 прогонам

    // ----- ЛИНЕЙНЫЙ -----
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        linearSearch(apartments, key);          // вызываем (результат игнорируем)
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "linear:   " << t / 5 << endl;      // среднее

    // ----- BST -----
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        bstSearchAll(bstRoot, key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "bst:      " << t / 5 << endl;

    // ----- RBT -----
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        rbSearchAll(rbRoot, key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "rbt:      " << t / 5 << endl;

    // ----- HASH -----
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        hashSearchAll(key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "hash:     " << t / 5 << endl;

    // ----- MULTIMAP -----
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        auto range = mm.equal_range(key);       // пара итераторов [first, last)
        vector<Apartment> found;
        for (auto it = range.first; it != range.second; ++it)
            found.push_back(it->second);        // it->first — ключ, ->second — значение
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "multimap: " << t / 5 << endl;

    // Освобождаем память (хорошая практика для длительной программы)
    bstFree(bstRoot);
    rbFree(rbRoot);
    // hashTable очистится на следующем RunSearch через hashClear()
    // multimap mm — локальный, деструктор разрулит автоматически
}

// ============================================================================
// ТОЧКА ВХОДА
// ============================================================================
int main()
{
    // Инициализация стража NIL — он используется во всем RBT.
    NIL = new RBNode();                         // создаем в куче
    NIL->color = BLACK;                          // страж всегда черный
    NIL->left = NIL->right = NIL->parent = NIL; // зацикливаем на себя

    vector<long> sizes = {100, 200, 400, 800, 2000, 5000, 10000, 20000,
                          50000, 75000, 100000, 500000, 1000000};

    for (int i = 0; i < (int)sizes.size(); i++)
        //          ^^^^^ явное приведение size_t → int, чтобы не было warning
        RunSearch(sizes[i]);

    hashClear();                                // очищаем хэш-таблицу после последнего размера
    delete NIL;                                 // NIL создавался через new, значит удаляем вручную

    return 0;
}
