#include <iostream>

using namespace std;

typedef int DataType;

class List {
protected:
    struct Node {
        DataType info;
        Node* next;
    };
    Node* head;

    void copyFrom(const List& other);

public:
    List() : head(nullptr) {}
    List(const List& other);
    const List& operator=(const List& other);
    virtual ~List();

    void addFirst(const DataType& val);
    void addLast(const DataType& val);
    bool delFirst();
    bool delLast();
    bool delByVal(const DataType& val);
    bool findVal(const DataType& val, int& comps) const;

    const DataType top() const;
    void erase();
    void printList() const;

    void forEach(void (*fun)(const DataType&)) const;
    void forEach(void (*fun)(DataType&));
};

void List::copyFrom(const List& other) {
    Node* p = other.head;
    Node* tail = nullptr;
    while (p != nullptr) {
        Node* q = new Node;
        q->info = p->info;
        q->next = nullptr;
        if (tail == nullptr) {
            head = q;
        } else {
            tail->next = q;
        }
        tail = q;
        p = p->next;
    }
}

List::List(const List& other) : head(nullptr) {
    copyFrom(other);
}

const List& List::operator=(const List& other) {
    if (this == &other) {
        return *this;
    }
    erase();
    copyFrom(other);
    return *this;
}

List::~List() {
    erase();
}

void List::erase() {
    Node* p = head;
    while (p != nullptr) {
        Node* nextNode = p->next;
        delete p;
        p = nextNode;
    }
    head = nullptr;
}

void List::addFirst(const DataType& val) {
    Node* p = new Node;
    p->info = val;
    p->next = head;
    head = p;
}

void List::addLast(const DataType& val) {
    Node* p = new Node;
    p->info = val;
    p->next = nullptr;

    if (head == nullptr) {
        head = p;
        return;
    }

    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = p;
}

bool List::delFirst() {
    if (head == nullptr) {
        return false;
    }
    Node* p = head;
    head = head->next;
    delete p;
    return true;
}

bool List::delLast() {
    if (head == nullptr) {
        return false;
    }
    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return true;
    }
    Node* cur = head;
    while (cur->next->next != nullptr) {
        cur = cur->next;
    }
    delete cur->next;
    cur->next = nullptr;
    return true;
}

bool List::delByVal(const DataType& val) {
    if (head == nullptr) {
        return false;
    }
    if (head->info == val) {
        return delFirst();
    }
    Node* prev = head;
    Node* cur = head->next;
    while (cur != nullptr) {
        if (cur->info == val) {
            prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

bool List::findVal(const DataType& val, int& comps) const {
    comps = 0;
    Node* cur = head;
    while (cur != nullptr) {
        comps++;
        if (cur->info == val) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

const DataType List::top() const {
    if (head == nullptr) {
        throw "Список пустой!";
    }
    return head->info;
}

void List::printList() const {
    if (head == nullptr) {
        cout << "[список пуст]" << endl;
        return;
    }
    Node* cur = head;
    while (cur != nullptr) {
        cout << cur->info << " -> ";
        cur = cur->next;
    }
    cout << "NULL" << endl;
}

void List::forEach(void (*fun)(const DataType&)) const {
    Node* cur = head;
    while (cur != nullptr) {
        fun(cur->info);
        cur = cur->next;
    }
}

void List::forEach(void (*fun)(DataType&)) {
    Node* cur = head;
    while (cur != nullptr) {
        fun(cur->info);
        cur = cur->next;
    }
}

void showElem(const DataType& x) {
    cout << "[" << x << "] ";
}

void multTwo(DataType& x) {
    x *= 2;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "1. Создание пустого списка L:" << endl;
    List L;
    L.printList();

    cout << "\n2. Вставка в начало (20, 10) и в конец (30, 40, 50):" << endl;
    L.addFirst(20);
    L.addFirst(10);
    L.addLast(30);
    L.addLast(40);
    L.addLast(50);
    L.printList();

    cout << "\n3. Проверка конструктора копирования (List M = L):" << endl;
    List M = L;
    cout << "Список M: ";
    M.printList();

    cout << "\n4. Поиск элемента 30 и элемента 99 в списке L:" << endl;
    int comps = 0;
    if (L.findVal(30, comps)) {
        cout << "Элемент 30 найден! Число сравнений: " << comps << endl;
    } else {
        cout << "Элемент 30 не найден. Число сравнений: " << comps << endl;
    }
    if (L.findVal(99, comps)) {
        cout << "Элемент 99 найден! Число сравнений: " << comps << endl;
    } else {
        cout << "Элемент 99 не найден. Число сравнений: " << comps << endl;
    }

    cout << "\n5. Просмотр с изменением элементов (умножение на 2) через callback:" << endl;
    L.forEach(multTwo);
    L.printList();

    cout << "\n6. Просмотр без изменения элементов через callback:" << endl;
    L.forEach(showElem);
    cout << endl;

    cout << "\n7. Удаление первого элемента списка L:" << endl;
    L.delFirst();
    L.printList();

    cout << "\n8. Удаление последнего элемента списка L:" << endl;
    L.delLast();
    L.printList();

    cout << "\n9. Удаление элемента по значению (60) из списка L:" << endl;
    if (L.delByVal(60)) {
        cout << "Элемент 60 удален. Список L: ";
    } else {
        cout << "Элемент 60 не найден. Список L: ";
    }
    L.printList();

    cout << "\n10. Проверка оператора присваивания (M = L):" << endl;
    M = L;
    cout << "Список M после присваивания: ";
    M.printList();

    cout << "\n11. Очистка списка и попытка удалить из пустого:" << endl;
    L.erase();
    L.printList();
    if (!L.delLast()) {
        cout << "Удаление из пустого списка невозможно (вернуло false)." << endl;
    }

    try {
        cout << "Пробуем вызвать top() для пустого списка:" << endl;
        cout << L.top() << endl;
    } catch (const char* err) {
        cout << "Поймано исключение: " << err << endl;
    }

    return 0;
}
