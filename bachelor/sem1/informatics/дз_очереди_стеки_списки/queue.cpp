#include <iostream>
using namespace std;
// ОДНОСВЯЗНАЯ ОЧЕРЕДЬ
struct Node
{
    int data;
    Node* next;
};
struct Queue
{
    Node* head = NULL;
    Node* tail = NULL;
    int size = 0;
};
// Добавление в очередь
void push(Queue& q, int x)
{
    Node* p = new Node{x, NULL};
    if (q.tail != NULL) q.tail->next = p;
    else q.head = p;
    q.tail = p;
    q.size++;
}
// Извлечение из очереди (очередь не пуста)
int pop(Queue& q)
{
    Node* p = q.head;
    int x = p->data;
    q.head = p->next;
    if (q.head == NULL) q.tail = NULL;
    delete p;
    q.size--;
    return x;
}
// ДВУСВЯЗНАЯ ОЧЕРЕДЬ
struct DNode
{
    int data;
    DNode* next;
    DNode* prev;
};
struct DQueue
{
    DNode* head = NULL;
    DNode* tail = NULL;
    int size = 0;
};
// Добавление в очередь
void push(DQueue& q, int x)
{
    DNode* p = new DNode{x, NULL, q.tail};
    if (q.tail != NULL) q.tail->next = p;
    else q.head = p;
    q.tail = p;
    q.size++;
}
// Извлечение из очереди (очередь не пуста)
int pop(DQueue& q)
{
    DNode* p = q.head;
    int x = p->data;
    q.head = p->next;
    if (q.head != NULL) q.head->prev = NULL;
    else q.tail = NULL;
    delete p;
    q.size--;
    return x;
}
// Добавление в начало
template <class Q>
void pushFront(Q& q, int x)
{
    int n = q.size;
    push(q, x);
    for (int i = 0; i < n; i++) push(q, pop(q));
}
// Добавление по индексу
template <class Q>
void insertAt(Q& q, int k, int x)
{
    if (k < 0) return;
    int n = q.size;
    if (k > n) k = n;
    for (int i = 0; i <= n; i++)
    {
        if (i == k) push(q, x);
        if (i < n) push(q, pop(q));
    }
}
// Добавление до элемента
template <class Q>
void insertBefore(Q& q, int a, int x)
{
    int n = q.size;
    bool done = false;
    for (int i = 0; i < n; i++)
    {
        int v = pop(q);
        if (!done && v == a)
        {
            push(q, x);
            done = true;
        }
        push(q, v);
    }
}
// Добавление после элемента
template <class Q>
void insertAfter(Q& q, int a, int x)
{
    int n = q.size;
    bool done = false;
    for (int i = 0; i < n; i++)
    {
        int v = pop(q);
        push(q, v);
        if (!done && v == a)
        {
            push(q, x);
            done = true;
        }
    }
}
// Удаление k элементов, начиная с индекса
template <class Q>
void eraseK(Q& q, int k, int count)
{
    if (k < 0) return;
    int n = q.size;
    for (int i = 0; i < n; i++)
    {
        int v = pop(q);
        if (i < k || i >= k + count) push(q, v);
    }
}
// Сортировка вставками
template <class Q>
void sortQueue(Q& q, bool asc)
{
    Q s;
    while (q.size > 0)
    {
        int x = pop(q);
        int n = s.size;
        bool done = false;
        for (int i = 0; i < n; i++)
        {
            int v = pop(s);
            if (!done && (asc ? x < v : x > v))
            {
                push(s, x);
                done = true;
            }
            push(s, v);
        }
        if (!done) push(s, x);
    }
    q = s;
}
// Вывод очереди
template <class Q>
void print(Q& q)
{
    int n = q.size;
    for (int i = 0; i < n; i++)
    {
        int v = pop(q);
        cout << v << " ";
        push(q, v);
    }
    cout << endl;
}
// Удаление очереди
template <class Q>
void clear(Q& q)
{
    while (q.size > 0) pop(q);
}
// ГЛАВНАЯ ФУНКЦИЯ
int main() 
{
    Queue q;
    DQueue d;
    int n, x, k, count, a;
    cout << "The number of elements: ";
    cin >> n;

    cout << "elements: ";
    for (int i = 0; i < n; i++) 
    {
        cin >> x;
        push(q, x);
        push(d, x);
    }

    cout << "\nInitial queues:\n";
    print(q);
    print(d);

    cout << "\nAdding to the beginning: ";
    cin >> x;
    pushFront(q, x);
    pushFront(d, x);
    print(q);
    print(d);

    cout << "Adding to the end: ";
    cin >> x;
    push(q, x);
    push(d, x);
    print(q);
    print(d);

    cout << "Index and number for insertion: ";
    cin >> k >> x;
    insertAt(q, k, x);
    insertAt(d, k, x);
    print(q);
    print(d);

    cout << "The number, before which to insert, and the new number: ";
    cin >> a >> x;
    insertBefore(q, a, x);
    insertBefore(d, a, x);
    print(q);
    print(d);

    cout << "The number, after which to insert, and the new number: ";
    cin >> a >> x;
    insertAfter(q, a, x);
    insertAfter(d, a, x);
    print(q);
    print(d);

    cout << "Index and the number of elements to be deleted: ";
    cin >> k >> count;
    eraseK(q, k, count);
    eraseK(d, k, count);
    print(q);
    print(d);

    cout << "Index and the number of elements to be added: ";
    cin >> k >> count;
    cout << "The elements: ";
    for (int i = 0; i < count; i++) 
    {
        cin >> x;
        insertAt(q, k + i, x);
        insertAt(d, k + i, x);
    }
    print(q);
    print(d);

    cout << "\nSorting in ascending order:\n";
    sortQueue(q, true);
    sortQueue(d, true);
    print(q);
    print(d);

    cout << "Sorting in descending order:\n";
    sortQueue(q, false);
    sortQueue(d, false);
    print(q);
    print(d);

    cout << "Deleting the queues:\n";
    clear(q);
    clear(d);
    print(q);
    print(d);
    cout << "The queues are deleted" << endl;

    return 0;
}
