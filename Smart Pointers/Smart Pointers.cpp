#include <iostream>
#include <string>
#include <memory>
#include <vector>

using namespace std;

// Базовий клас LibraryItem (для поліморфізму)
class LibraryItem {
protected:
    int id;
    string title;

public:
    LibraryItem(int id, const string& title) : id(id), title(title) {}
    virtual ~LibraryItem() {}

    virtual void print() const = 0;
    virtual int getId() const { return id; }
    virtual string getTitle() const { return title; }

    // Оператори порівняння для роботи з id
    virtual bool operator<(const LibraryItem& other) const {
        return this->id < other.id;
    }

    virtual bool operator>(const LibraryItem& other) const {
        return this->id > other.id;
    }

    virtual bool operator==(const LibraryItem& other) const {
        return this->id == other.id;
    }

    virtual bool operator<(int otherId) const {
        return this->id < otherId;
    }

    virtual bool operator>(int otherId) const {
        return this->id > otherId;
    }

    virtual bool operator==(int otherId) const {
        return this->id == otherId;
    }
};

// Клас Book
class Book : public LibraryItem {
private:
    string author;

public:
    Book(int id, const string& title, const string& author)
        : LibraryItem(id, title), author(author) {
    }

    void print() const override {
        cout << "Книга [ID: " << id << ", Назва: \"" << title
            << "\", Автор: \"" << author << "\"]" << endl;
    }

    string getAuthor() const { return author; }
};

// Клас Magazine (додатковий тип для поліморфізму)
class Magazine : public LibraryItem {
private:
    int issueNumber;
    string publisher;

public:
    Magazine(int id, const string& title, int issueNumber, const string& publisher)
        : LibraryItem(id, title), issueNumber(issueNumber), publisher(publisher) {
    }

    void print() const override {
        cout << "Журнал [ID: " << id << ", Назва: \"" << title
            << "\", Випуск: " << issueNumber
            << ", Видавець: \"" << publisher << "\"]" << endl;
    }

    int getIssueNumber() const { return issueNumber; }
    string getPublisher() const { return publisher; }
};

// Клас вузла дерева
template<typename T>
class TreeNode {
public:
    T* data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(T* data) : data(data), left(nullptr), right(nullptr) {}
    ~TreeNode() {
        delete data;  // Видаляємо об'єкт, на який вказує вузол
    }
};

// Клас BinarySearchTree
template<typename T>
class BinarySearchTree {
private:
    TreeNode<T>* root;
    int size;

    // Приватні рекурсивні методи
    TreeNode<T>* insertRec(TreeNode<T>* node, T* data) {
        if (node == nullptr) {
            return new TreeNode<T>(data);
        }

        if (*data < *(node->data)) {
            node->left = insertRec(node->left, data);
        }
        else if (*data > *(node->data)) {
            node->right = insertRec(node->right, data);
        }
        else {
            // Якщо ID вже існує, видаляємо новий об'єкт і не додаємо дублікат
            delete data;
            return node;
        }

        return node;
    }

    T* searchRec(TreeNode<T>* node, int id) const {
        if (node == nullptr) {
            return nullptr;
        }

        if (id == *(node->data)) {
            return node->data;
        }
        else if (id < *(node->data)) {
            return searchRec(node->left, id);
        }
        else {
            return searchRec(node->right, id);
        }
    }

    TreeNode<T>* findMin(TreeNode<T>* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    TreeNode<T>* removeRec(TreeNode<T>* node, int id) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < *(node->data)) {
            node->left = removeRec(node->left, id);
        }
        else if (id > *(node->data)) {
            node->right = removeRec(node->right, id);
        }
        else {
            // Знайшли вузол для видалення

            // Випадок 1: Вузол без дітей
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }

            // Випадок 2: Вузол з одним нащадком
            if (node->left == nullptr) {
                TreeNode<T>* temp = node->right;
                node->right = nullptr;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                TreeNode<T>* temp = node->left;
                node->left = nullptr;
                delete node;
                return temp;
            }

            // Випадок 3: Вузол з двома нащадками
            TreeNode<T>* minNode = findMin(node->right);
            T* minData = minNode->data;

            // Створюємо копію даних мінімального вузла
            // (передбачається, що клас T має конструктор копіювання)
            T* newData = new T(*minData);

            // Видаляємо мінімальний вузол з правого піддерева
            node->right = removeRec(node->right, minData->getId());

            // Замінюємо дані поточного вузла
            delete node->data;
            node->data = newData;
        }

        return node;
    }

    void inorderRec(TreeNode<T>* node) const {
        if (node) {
            inorderRec(node->left);
            node->data->print();
            inorderRec(node->right);
        }
    }

    void clearRec(TreeNode<T>* node) {
        if (node) {
            clearRec(node->left);
            clearRec(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr), size(0) {}

    ~BinarySearchTree() {
        clear();
    }

    // Основні методи
    void insert(T* data) {
        if (!data) return;
        root = insertRec(root, data);
        size++;
    }

    T* search(int id) const {
        return searchRec(root, id);
    }

    void remove(int id) {
        root = removeRec(root, id);
        size--;
    }

    void inorderTraversal() const {
        if (root == nullptr) {
            cout << "Дерево порожнє" << endl;
            return;
        }
        cout << "Вміст дерева (відсортовано за ID):" << endl;
        inorderRec(root);
    }

    void clear() {
        clearRec(root);
        root = nullptr;
        size = 0;
    }

    bool isEmpty() const { return root == nullptr; }
    int getSize() const { return size; }
};

// Функція для демонстрації роботи
void demonstrateBST() {
    cout << "=== ДЕМОНСТРАЦІЯ РОБОТИ БІНАРНОГО ДЕРЕВА ПОШУКУ ===" << endl;
    cout << endl;

    // Створення дерева для книг
    BinarySearchTree<Book> bookTree;

    // Додавання книг
    cout << "Додавання книг у дерево:" << endl;
    bookTree.insert(new Book(5, "1984", "Джордж Орвелл"));
    bookTree.insert(new Book(2, "Гаррі Поттер", "Джоан Роулінг"));
    bookTree.insert(new Book(8, "Володар перснів", "Джон Р.Р. Толкін"));
    bookTree.insert(new Book(1, "Майстер і Маргарита", "Михайло Булгаков"));
    bookTree.insert(new Book(3, "Злочин і кара", "Федор Достоєвський"));
    bookTree.insert(new Book(6, "Гордість і упередження", "Джейн Остін"));
    bookTree.insert(new Book(4, "Великий Гетсбі", "Френсіс Скотт Фіцджеральд"));
    bookTree.insert(new Book(7, "Убити пересмішника", "Гарпер Лі"));

    cout << "Додано 8 книг" << endl << endl;

    // Виведення всіх книг
    bookTree.inorderTraversal();
    cout << endl;

    // Пошук книги
    cout << "Пошук книги з ID=4:" << endl;
    Book* foundBook = bookTree.search(4);
    if (foundBook) {
        foundBook->print();
    }
    else {
        cout << "Книгу не знайдено" << endl;
    }
    cout << endl;

    cout << "Пошук книги з ID=10 (не існує):" << endl;
    Book* notFoundBook = bookTree.search(10);
    if (notFoundBook) {
        notFoundBook->print();
    }
    else {
        cout << "Книгу не знайдено" << endl;
    }
    cout << endl;

    // Видалення книги
    cout << "Видалення книги з ID=3:" << endl;
    bookTree.remove(3);
    cout << "Книгу видалено" << endl << endl;

    cout << "Видалення книги з ID=5:" << endl;
    bookTree.remove(5);
    cout << "Книгу видалено" << endl << endl;

    // Виведення оновленого дерева
    cout << "Дерево після видалення:" << endl;
    bookTree.inorderTraversal();
    cout << endl;

    // Демонстрація поліморфізму - дерево з різними типами
    cout << "=== ПОЛІМОРФІЗМ - РІЗНІ ТИПИ ОБ'ЄКТІВ ===" << endl;
    cout << endl;

    // Використовуємо базовий тип LibraryItem
    BinarySearchTree<LibraryItem> libraryTree;

    libraryTree.insert(new Book(1, "Кобзар", "Тарас Шевченко"));
    libraryTree.insert(new Book(3, "Лісова пісня", "Леся Українка"));
    libraryTree.insert(new Magazine(2, "National Geographic", 45, "National Geographic Society"));
    libraryTree.insert(new Magazine(4, "Science", 12, "AAAS"));
    libraryTree.insert(new Book(5, "Кайдашева сім'я", "Іван Нечуй-Левицький"));

    libraryTree.inorderTraversal();
}

int main() {
    demonstrateBST();
    return 0;
}#include <iostream>
#include <string>
#include <memory>
#include <vector>

using namespace std;

class LibraryItem {
protected:
    int id;
    string title;

public:
    LibraryItem(int id, const string& title) : id(id), title(title) {}
    virtual ~LibraryItem() {}

    virtual void print() const = 0;
    virtual int getId() const { return id; }
    virtual string getTitle() const { return title; }

    virtual bool operator<(const LibraryItem& other) const {
        return this->id < other.id;
    }

    virtual bool operator>(const LibraryItem& other) const {
        return this->id > other.id;
    }

    virtual bool operator==(const LibraryItem& other) const {
        return this->id == other.id;
    }

    virtual bool operator<(int otherId) const {
        return this->id < otherId;
    }

    virtual bool operator>(int otherId) const {
        return this->id > otherId;
    }

    virtual bool operator==(int otherId) const {
        return this->id == otherId;
    }
};

class Book : public LibraryItem {
private:
    string author;

public:
    Book(int id, const string& title, const string& author)
        : LibraryItem(id, title), author(author) {
    }

    void print() const override {
        cout << "Книга [ID: " << id << ", Назва: \"" << title
            << "\", Автор: \"" << author << "\"]" << endl;
    }

    string getAuthor() const { return author; }
};

class Magazine : public LibraryItem {
private:
    int issueNumber;
    string publisher;

public:
    Magazine(int id, const string& title, int issueNumber, const string& publisher)
        : LibraryItem(id, title), issueNumber(issueNumber), publisher(publisher) {
    }

    void print() const override {
        cout << "Журнал [ID: " << id << ", Назва: \"" << title
            << "\", Випуск: " << issueNumber
            << ", Видавець: \"" << publisher << "\"]" << endl;
    }

    int getIssueNumber() const { return issueNumber; }
    string getPublisher() const { return publisher; }
};

template<typename T>
class TreeNode {
public:
    T* data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(T* data) : data(data), left(nullptr), right(nullptr) {}
    ~TreeNode() {
        delete data;
    }
};

template<typename T>
class BinarySearchTree {
private:
    TreeNode<T>* root;
    int size;

    TreeNode<T>* insertRec(TreeNode<T>* node, T* data) {
        if (node == nullptr) {
            return new TreeNode<T>(data);
        }

        if (*data < *(node->data)) {
            node->left = insertRec(node->left, data);
        }
        else if (*data > *(node->data)) {
            node->right = insertRec(node->right, data);
        }
        else {
            delete data;
            return node;
        }

        return node;
    }

    T* searchRec(TreeNode<T>* node, int id) const {
        if (node == nullptr) {
            return nullptr;
        }

        if (id == *(node->data)) {
            return node->data;
        }
        else if (id < *(node->data)) {
            return searchRec(node->left, id);
        }
        else {
            return searchRec(node->right, id);
        }
    }

    TreeNode<T>* findMin(TreeNode<T>* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    TreeNode<T>* removeRec(TreeNode<T>* node, int id) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < *(node->data)) {
            node->left = removeRec(node->left, id);
        }
        else if (id > *(node->data)) {
            node->right = removeRec(node->right, id);
        }
        else {
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }

            if (node->left == nullptr) {
                TreeNode<T>* temp = node->right;
                node->right = nullptr;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                TreeNode<T>* temp = node->left;
                node->left = nullptr;
                delete node;
                return temp;
            }

            TreeNode<T>* minNode = findMin(node->right);
            T* minData = minNode->data;

            T* newData = new T(*minData);

            node->right = removeRec(node->right, minData->getId());

            delete node->data;
            node->data = newData;
        }

        return node;
    }

    void inorderRec(TreeNode<T>* node) const {
        if (node) {
            inorderRec(node->left);
            node->data->print();
            inorderRec(node->right);
        }
    }

    void clearRec(TreeNode<T>* node) {
        if (node) {
            clearRec(node->left);
            clearRec(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr), size(0) {}

    ~BinarySearchTree() {
        clear();
    }

    void insert(T* data) {
        if (!data) return;
        root = insertRec(root, data);
        size++;
    }

    T* search(int id) const {
        return searchRec(root, id);
    }

    void remove(int id) {
        root = removeRec(root, id);
        size--;
    }

    void inorderTraversal() const {
        if (root == nullptr) {
            cout << "Дерево порожнє" << endl;
            return;
        }
        cout << "Вміст дерева (відсортовано за ID):" << endl;
        inorderRec(root);
    }

    void clear() {
        clearRec(root);
        root = nullptr;
        size = 0;
    }

    bool isEmpty() const { return root == nullptr; }
    int getSize() const { return size; }
};

void demonstrateBST() {
    cout << "=== ДЕМОНСТРАЦІЯ РОБОТИ БІНАРНОГО ДЕРЕВА ПОШУКУ ===" << endl;
    cout << endl;

    BinarySearchTree<Book> bookTree;

    cout << "Додавання книг у дерево:" << endl;
    bookTree.insert(new Book(5, "1984", "Джордж Орвелл"));
    bookTree.insert(new Book(2, "Гаррі Поттер", "Джоан Роулінг"));
    bookTree.insert(new Book(8, "Володар перснів", "Джон Р.Р. Толкін"));
    bookTree.insert(new Book(1, "Майстер і Маргарита", "Михайло Булгаков"));
    bookTree.insert(new Book(3, "Злочин і кара", "Федор Достоєвський"));
    bookTree.insert(new Book(6, "Гордість і упередження", "Джейн Остін"));
    bookTree.insert(new Book(4, "Великий Гетсбі", "Френсіс Скотт Фіцджеральд"));
    bookTree.insert(new Book(7, "Убити пересмішника", "Гарпер Лі"));

    cout << "Додано 8 книг" << endl << endl;

    bookTree.inorderTraversal();
    cout << endl;

    cout << "Пошук книги з ID=4:" << endl;
    Book* foundBook = bookTree.search(4);
    if (foundBook) {
        foundBook->print();
    }
    else {
        cout << "Книгу не знайдено" << endl;
    }
    cout << endl;

    cout << "Пошук книги з ID=10 (не існує):" << endl;
    Book* notFoundBook = bookTree.search(10);
    if (notFoundBook) {
        notFoundBook->print();
    }
    else {
        cout << "Книгу не знайдено" << endl;
    }
    cout << endl;

    cout << "Видалення книги з ID=3:" << endl;
    bookTree.remove(3);
    cout << "Книгу видалено" << endl << endl;

    cout << "Видалення книги з ID=5:" << endl;
    bookTree.remove(5);
    cout << "Книгу видалено" << endl << endl;

    cout << "Дерево після видалення:" << endl;
    bookTree.inorderTraversal();
    cout << endl;

    cout << "=== ПОЛІМОРФІЗМ - РІЗНІ ТИПИ ОБ'ЄКТІВ ===" << endl;
    cout << endl;

    BinarySearchTree<LibraryItem> libraryTree;

    libraryTree.insert(new Book(1, "Кобзар", "Тарас Шевченко"));
    libraryTree.insert(new Book(3, "Лісова пісня", "Леся Українка"));
    libraryTree.insert(new Magazine(2, "National Geographic", 45, "National Geographic Society"));
    libraryTree.insert(new Magazine(4, "Science", 12, "AAAS"));
    libraryTree.insert(new Book(5, "Кайдашева сім'я", "Іван Нечуй-Левицький"));

    libraryTree.inorderTraversal();
}

int main() {
    demonstrateBST();
    return 0;
}