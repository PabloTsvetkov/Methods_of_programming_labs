#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <chrono>

using namespace std;

/**
 * @struct Apartment
 * @brief Данные о квартире жилого комплекса.
 */
struct Apartment
{
    int houseNumber;      /**< Номер дома */
    int apartmentNumber;  /**< Номер квартиры */
    int rooms;            /**< Количество комнат */
    float area;           /**< Общая площадь */
    string owner;         /**< ФИО владельца */
    int residents;        /**< Число проживающих */

    bool operator<(const Apartment &other) const
    {
        if (area != other.area) return area > other.area;
        if (houseNumber != other.houseNumber) return houseNumber < other.houseNumber;
        if (apartmentNumber != other.apartmentNumber) return apartmentNumber < other.apartmentNumber;
        return owner < other.owner;
    }
    bool operator>(const Apartment &other) const { return other < *this; }
    bool operator<=(const Apartment &other) const { return !(*this > other); }
    bool operator>=(const Apartment &other) const { return !(*this < other); }
};

/**
 * @brief Читает квартиры из текстового файла.
 * @param filename Путь к файлу.
 * @param apartments Вектор, в который добавляются прочитанные данные.
 */
void readFromFile(const string &filename, vector<Apartment> &apartments)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "Error: cannot open " << filename << endl;
        return;
    }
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

// Линейный поиск

/**
 * @brief Линейный поиск всех квартир по ФИО владельца.
 * @param a Массив квартир.
 * @param key Искомое ФИО.
 * @return Вектор всех найденных квартир.
 */
vector<Apartment> linearSearch(const vector<Apartment> &a, const string &key)
{
    vector<Apartment> result;
    for (const auto &apt : a)
        if (apt.owner == key)
            result.push_back(apt);
    return result;
}

// Бинарное дерево поиска

/**
 * @struct BSTNode
 * @brief Узел бинарного дерева поиска.
 */
struct BSTNode
{
    string key;       /**< Ключ поиска (ФИО владельца) */
    Apartment value;  /**< Хранимая квартира */
    BSTNode *left;    /**< Левый потомок */
    BSTNode *right;   /**< Правый потомок */
};

/**
 * @brief Вставляет квартиру в BST. Равные ключи идут вправо.
 * @param node Текущий узел (nullptr для пустого дерева).
 * @param key Ключ вставки.
 * @param apt Квартира для вставки.
 * @return Корень поддерева после вставки.
 */
BSTNode *bstInsert(BSTNode *node, const string &key, const Apartment &apt)
{
    if (node == nullptr)
        return new BSTNode{key, apt, nullptr, nullptr};
    if (key < node->key)
        node->left = bstInsert(node->left, key, apt);
    else
        node->right = bstInsert(node->right, key, apt);
    return node;
}

/**
 * @brief Ищет первый узел с заданным ключом в BST.
 * @param node Корень поддерева.
 * @param key Искомый ключ.
 * @return Указатель на найденный узел или nullptr.
 */
BSTNode *bstSearch(BSTNode *node, const string &key)
{
    if (node == nullptr || node->key == key) return node;
    if (key < node->key) return bstSearch(node->left, key);
    return bstSearch(node->right, key);
}

/**
 * @brief Находит все квартиры с заданным ключом в BST.
 * @param root Корень дерева.
 * @param key Искомый ключ.
 * @return Вектор всех найденных квартир.
 */
void bstSearchAllRec(BSTNode *node, const string &key, vector<Apartment> &result)
{
    if (node == nullptr) return;

    if (key < node->key)
        bstSearchAllRec(node->left, key, result);
    else if (key > node->key)
        bstSearchAllRec(node->right, key, result);
    else
    {
        result.push_back(node->value);
        bstSearchAllRec(node->left, key, result);
        bstSearchAllRec(node->right, key, result);
    }
}

vector<Apartment> bstSearchAll(BSTNode *root, const string &key)
{
    vector<Apartment> result;
    bstSearchAllRec(root, key, result);
    return result;
}

/**
 * @brief Освобождает память всего BST.
 * @param node Корень поддерева.
 */
void bstFree(BSTNode *node)
{
    if (!node) return;
    bstFree(node->left);
    bstFree(node->right);
    delete node;
}

// Красно-черное дерево

/**
 * @brief Цвет узла красно-черного дерева.
 */
enum Color { RED, BLACK };

/**
 * @struct RBNode
 * @brief Узел красно-черного дерева.
 */
struct RBNode
{
    string key;       /**< Ключ поиска (ФИО владельца) */
    Apartment value;  /**< Хранимая квартира */
    Color color;      /**< Цвет узла */
    RBNode *left, *right, *parent;  /**< Потомки и родитель */
};

RBNode *NIL; /**< Фиктивный листовой узел (sentinel), всегда черный */

/**
 * @brief Левый поворот вокруг узла x.
 * @param root Корень дерева (может измениться).
 * @param x Узел, вокруг которого выполняется поворот.
 */
void rotateLeft(RBNode *&root, RBNode *x)
{
    RBNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)       root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

/**
 * @brief Правый поворот вокруг узла x.
 * @param root Корень дерева (может измениться).
 * @param x Узел, вокруг которого выполняется поворот.
 */
void rotateRight(RBNode *&root, RBNode *x)
{
    RBNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL) y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL) root = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;
    y->right = x;
    x->parent = y;
}

/**
 * @brief Восстанавливает КЧ-свойства после вставки (3 случая + зеркальные).
 * @param root Корень дерева.
 * @param z Только что вставленный узел.
 */
void fixInsert(RBNode *&root, RBNode *z)
{
    while (z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            RBNode *y = z->parent->parent->right; // дядя
            if (y->color == RED)
            {
                // случай 1: дядя красный — перекраска
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    // случай 2: зигзаг — поворот влево
                    z = z->parent;
                    rotateLeft(root, z);
                }
                // случай 3: поворот вправо
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotateRight(root, z->parent->parent);
            }
        }
        else
        {
            RBNode *y = z->parent->parent->left; // дядя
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
    root->color = BLACK;
}

/**
 * @brief Вставляет квартиру в красно-черное дерево.
 * @param root Корень дерева (может измениться).
 * @param key Ключ вставки.
 * @param apt Квартира для вставки.
 */
void rbInsert(RBNode *&root, const string &key, const Apartment &apt)
{
    RBNode *z = new RBNode;
    z->key = key;
    z->value = apt;
    z->color = RED;
    z->left = z->right = z->parent = NIL;

    RBNode *y = NIL, *x = root;
    while (x != NIL)
    {
        y = x;
        x = (key < x->key) ? x->left : x->right;
    }

    z->parent = y;
    if (y == NIL)          root = z;
    else if (key < y->key) y->left = z;
    else                   y->right = z;

    fixInsert(root, z);
}

/**
 * @brief Ищет первый узел с заданным ключом в КЧ-дереве.
 * @param node Корень поддерева.
 * @param key Искомый ключ.
 * @return Указатель на найденный узел или NIL.
 */
RBNode *rbSearch(RBNode *node, const string &key)
{
    if (node == NIL || node->key == key) return node;
    if (key < node->key) return rbSearch(node->left, key);
    return rbSearch(node->right, key);
}

/**
 * @brief Находит все квартиры с заданным ключом в КЧ-дереве.
 * @param root Корень дерева.
 * @param key Искомый ключ.
 * @return Вектор всех найденных квартир.
 */
void rbSearchAllRec(RBNode *node, const string &key, vector<Apartment> &result)
{
    if (node == NIL) return;

    if (key < node->key)
        rbSearchAllRec(node->left, key, result);
    else if (key > node->key)
        rbSearchAllRec(node->right, key, result);
    else
    {
        result.push_back(node->value);
        rbSearchAllRec(node->left, key, result);
        rbSearchAllRec(node->right, key, result);
    }
}

vector<Apartment> rbSearchAll(RBNode *root, const string &key)
{
    vector<Apartment> result;
    rbSearchAllRec(root, key, result);
    return result;
}

/**
 * @brief Освобождает память всего КЧ-дерева.
 * @param node Корень поддерева.
 */
void rbFree(RBNode *node)
{
    if (node == NIL) return;
    rbFree(node->left);
    rbFree(node->right);
    delete node;
}

// хэш таблица

const int TABLE_SIZE = 100003; /**< Размер хэш-таблицы (простое число) */

/**
 * @struct HashNode
 * @brief Узел цепочки в хэш-таблице.
 */
struct HashNode
{
    string key;       /**< Ключ */
    Apartment value;  /**< Хранимая квартира */
    HashNode *next;   /**< Следующий узел цепочки */
};

HashNode *hashTable[TABLE_SIZE]; /**< Хэш-таблица */
int collisionCount = 0;          /**< Счетчик коллизий */

/**
 * @brief Вычисляет хэш строки (polynomial hash, P=31).
 * @param s Входная строка.
 * @return Индекс в диапазоне [0, TABLE_SIZE).
 */
int hashFunc(const string &s)
{
    long long h = 0, p_pow = 1;
    const int p = 31;
    for (unsigned char c : s)
    {
        h = (h + c * p_pow) % TABLE_SIZE;
        p_pow = (p_pow * p) % TABLE_SIZE;
    }
    return (int)h;
}

/**
 * @brief Вставляет квартиру в хэш-таблицу. При коллизии использует метод цепочек.
 * @param key Ключ вставки.
 * @param apt Квартира для вставки.
 */
void hashInsert(const string &key, const Apartment &apt)
{
    int h = hashFunc(key);
    if (hashTable[h] != nullptr)
        collisionCount++;
    hashTable[h] = new HashNode{key, apt, hashTable[h]};
}

/**
 * @brief Находит все квартиры с заданным ключом в хэш-таблице.
 * @param key Искомый ключ.
 * @return Вектор всех найденных квартир.
 */
vector<Apartment> hashSearchAll(const string &key)
{
    vector<Apartment> result;
    HashNode *cur = hashTable[hashFunc(key)];
    while (cur)
    {
        if (cur->key == key) result.push_back(cur->value);
        cur = cur->next;
    }
    return result;
}

/**
 * @brief Очищает хэш-таблицу и сбрасывает счетчик коллизий.
 */
void hashClear()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode *cur = hashTable[i];
        while (cur)
        {
            HashNode *next = cur->next;
            delete cur;
            cur = next;
        }
        hashTable[i] = nullptr;
    }
    collisionCount = 0;
}

/**
 * @brief Загружает данные, строит все структуры и замеряет время поиска.
 *
 * Для каждого метода выполняет 5 прогонов и выводит среднее время в мкс.
 * Также выводит число коллизий хэш-таблицы для данного размера.
 *
 * @param n Размер массива (число квартир).
 */
void RunSearch(long n)
{
    vector<Apartment> apartments;

    string path = "aparts_" + to_string(n) + ".txt";
    ifstream testf(path);
    if (!testf.good()) path = "../" + path;
    testf.close();

    readFromFile(path, apartments);

    if (apartments.empty())
    {
        cout << "Skipping n=" << n << " (file not found or empty)" << endl;
        return;
    }

    string key = apartments[0].owner;

    // строим все структуры данных (время не замеряется)
    BSTNode *bstRoot = nullptr;
    for (auto &apt : apartments)
        bstRoot = bstInsert(bstRoot, apt.owner, apt);

    RBNode *rbRoot = NIL;
    for (auto &apt : apartments)
        rbInsert(rbRoot, apt.owner, apt);

    hashClear();
    for (auto &apt : apartments)
        hashInsert(apt.owner, apt);

    multimap<string, Apartment> mm;
    for (auto &apt : apartments)
        mm.insert({apt.owner, apt});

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

    float t;

    // linear
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        linearSearch(apartments, key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "linear:   " << t / 5 << endl;

    // BST
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        bstSearchAll(bstRoot, key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "bst:      " << t / 5 << endl;

    // RBT
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        rbSearchAll(rbRoot, key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "rbt:      " << t / 5 << endl;

    // hash
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        hashSearchAll(key);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "hash:     " << t / 5 << endl;

    // multimap
    t = 0;
    for (int j = 0; j < 5; j++)
    {
        auto t1 = chrono::high_resolution_clock::now();
        auto range = mm.equal_range(key);
        vector<Apartment> found;
        for (auto it = range.first; it != range.second; ++it)
            found.push_back(it->second);
        auto t2 = chrono::high_resolution_clock::now();
        t += chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    }
    cout << "multimap: " << t / 5 << endl;

    bstFree(bstRoot);
    rbFree(rbRoot);
}

/**
 * @brief Точка входа. Инициализирует NIL-узел КЧ-дерева и запускает замеры.
 * @return 0 при успешном завершении.
 */
int main()
{
    NIL = new RBNode();
    NIL->color = BLACK;
    NIL->left = NIL->right = NIL->parent = NIL;

    vector<long> sizes = {100, 200, 400, 800, 2000, 5000, 10000, 20000, 50000, 75000, 100000, 500000, 1000000};

    for (int i = 0; i < (int)sizes.size(); i++)
        RunSearch(sizes[i]);

    hashClear();
    delete NIL;

    return 0;
}
