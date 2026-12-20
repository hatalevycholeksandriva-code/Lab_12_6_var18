#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Node
{
    string data;
    Node* next;
};

struct Queue
{
    Node* front;
    Node* rear;
};

// Ініціалізує порожню чергу
void InitQueue(Queue& q)
{
    q.front = q.rear = nullptr;
}

// Додає елемент у кінець черги
void Enqueue(Queue& q, const string& value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    if (q.rear == nullptr)
        q.front = q.rear = newNode;
    else
    {
        q.rear->next = newNode;
        q.rear = newNode;
    }
}

// Виводить чергу
void PrintQueue(const Queue& q)
{
    cout << "Черга слів:\n";
    Node* current = q.front;
    int pos = 1;
    while (current != nullptr)
    {
        cout << pos++ << ". " << current->data << endl;
        current = current->next;
    }
}

// Зчитує слова з файлу в чергу
void ReadFromFile(Queue& q, const string& filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }
    string word;
    while (file >> word)
        Enqueue(q, word);
    file.close();
}

// Підраховує кількість елементів
int CountElements(const Queue& q)
{
    int count = 0;
    Node* current = q.front;
    while (current != nullptr)
    {
        count++;
        current = current->next;
    }
    return count;
}

// Виводить слова заданої довжини
void PrintByLength(const Queue& q, int length)
{
    cout << "\nСлова довжиною " << length << ":\n";
    Node* current = q.front;
    bool found = false;
    while (current != nullptr)
    {
        if ((int)current->data.length() == length)
        {
            cout << current->data << endl;
            found = true;
        }
        current = current->next;
    }
    if (!found)
        cout << "Таких слів немає.\n";
}

// Знищує чергу
void DestroyQueue(Queue& q)
{
    while (q.front != nullptr)
    {
        Node* temp = q.front;
        q.front = q.front->next;
        delete temp;
    }
    q.rear = nullptr;
    cout << "Чергу знищено.\n";
}

int main()
{
    Queue q;
    InitQueue(q);

    string filename;
    cout << "Ім’я файлу зі словами: ";
    cin >> filename;

    ReadFromFile(q, filename);
    PrintQueue(q);

    int count = CountElements(q);
    cout << "\nКількість елементів у черзі: " << count << endl;

    int len;
    cout << "Введіть довжину слова для пошуку: ";
    cin >> len;
    PrintByLength(q, len);

    char ans;
    cout << "\nЗнищити чергу? (y/n): ";
    cin >> ans;
    if (ans == 'y' || ans == 'Y')
        DestroyQueue(q);

    return 0;
}
