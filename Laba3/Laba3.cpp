#include <iostream>
#include <random>
#include <map>
#include <stdlib.h>
#include <string>
#include <time.h>
#include <windows.h>

using namespace std;

static int countFly;                //Общее количество запросов
static int countReqPlaneinUp;       //Количество запросов на взлет
static int countReqPlaneinDown;     //Количество запросов на посадку
static int countAdoptedPlaneinUp=0;   //Количество принятых запросов на взлет
static int countAdoptedPlaneinDown=0; //Количество принятых запросов на посадку
static int countDevPlaneInUp;       //Количество отклоненных запросов на взлет
static int countDevPlaneInDown;     //Количество отклоненных запросов на посадку
static int countPlaneFlyUp=0;         //Количество взлетевших самолетов
static int countPlaneFlyDown=0;       //Количество приземлившихся самолетов
static int countPlaneinQueueUp;     //Количество самолетов оставшихся в очереди на взлет
static int countPlaneinQueueDown;   //Количество самолетов оставшихся в очереди на посадку
static int avarageReqinUp;          //Среднее количество поступивших запрсов на взлет
static int avarageReqinDown;        //Среднее количество поступивших запрсов на посадку



template<typename T>
class Stack {
    template<typename T>
    class Node {
    public:
        T data;
        Node* next;
        Node(T data = T(), Node* next = nullptr) {
            this->data = data;
            this->next = next;
        }
    };
    Node<T>* head;
    Node<T>* top;
    int Size;
public:
    Stack();
    void push_back(T data);
    void pop_back();
    void cout_top();
    T get_top();
    void cout_stack();
    bool check_stack();
    void clear_stack();
    void copy_stack(Stack<T>& newStack);
    int GetSize() { return Size; }
    T& operator [] (const int index);
};
template<typename T>
Stack<T>::Stack() {
    Size = 0;
    head = nullptr;
    top = nullptr;
}

template<typename T>
void Stack<T>::push_back(T data) {
    if (Size == 0) {
        head = new Node<T>(data);
        top = head;
        Size++;
    }
    else {
        top->next = new Node<T>(data);
        top = top->next;
        Size++;
    }
}

template<typename T>
void Stack<T>::cout_top() {
    cout << "Верхний элемент стека: " << top->data;
}

template<typename T>
bool Stack<T>::check_stack() {
    if (head == nullptr) {
        return false;
    }
    else {
        return true;
    }
}
template<typename T>
void Stack<T>::clear_stack() {
    while (Size != 0) {
        this->pop_back();
    }
}

template<typename T>
void Stack<T>::copy_stack(Stack<T>& newStack) {
    T value;
    for (int i = 0; i <= Size; i++) {
        value = (*this)[i];
        newStack.push_back(value);
    }
}


template<typename T>
void Stack<T>::pop_back() {
    if (Size == 1) {
        head = nullptr;
        Size--;
    }
    else if (Size == 0) {
        cout << "Стек пуст" << endl;
    }
    else {
        Node<T>* current = head;
        Node<T>* current_delete;
        for (int i = 1; i < Size - 1; i++) {
            current = current->next;
        }
        current_delete = current->next;
        delete current_delete;
        current->next = nullptr;
        top = current;
        Size--;
    }
}
template<typename T>
void Stack<T>::cout_stack() {
    int tempSize = Size;
    Node<T>* current;
    while (tempSize != 0) {
        current = head;
        for (int i = 1; i < tempSize; i++) {
            current = current->next;
        }
        cout << current->data << "\t";
        tempSize--;
    }
}

template<typename T>
T& Stack<T>::operator[](const int index)
{
    int counter = 0;
    Node<T>* current = this->head;
    while (current != nullptr) {
        if (counter == index) {
            return current->data;
        }
        current = current->next;
        counter++;
    }
}

template<typename T>
T Stack<T>::get_top() {
    return top->data;
}


template<typename T>
class Queue {
    template<typename T>
    class Node {
    public:
        T data;
        Node* next;
        Node(T data = T(), Node* next = nullptr) {
            this->data = data;
            this->next = next;
        }
    };
    Node<T>* head;
    Node<T>* top;
    int Size;
public:
    Queue();
    void enQueue(T data);
    void deQueue();
    T get_front();
    void cout_queue();
    void clear_queue();
    void copy_queue(Queue<T>& newStack);
    int GetSize() { return Size; }
    T& operator [] (const int index);
};
template<typename T>
Queue<T>::Queue() {
    Size = 0;
    head = nullptr;
    top = nullptr;
}

template<typename T>
void Queue<T>::enQueue(T data) {
    if (Size == 0) {
        head = new Node<T>(data);
        top = head;
        Size++;
    }
    else {
        top->next = new Node<T>(data);
        top = top->next;
        Size++;
    }
}

template<typename T>
void Queue<T>::clear_queue() {
    while (Size != 0) {
        this->deQueue();
    }
}

template<typename T>
void Queue<T>::copy_queue(Queue<T>& newStack) {
    T value;
    for (int i = 0; i <= Size; i++) {
        value = (*this)[i];
        newStack.enQueue(value);
    }
}

template<typename T>
void Queue<T>::deQueue() {
    if (Size == 1) {
        head = nullptr;
        Size--;
    }
    else if (Size == 0) {
        cout << "Очередь пуста" << endl;
    }
    else {
        Node<T>* current_delete = head;
        head = head->next;
        delete current_delete;
        Size--;
    }
}
template<typename T>
void Queue<T>::cout_queue() {
    Node<T>* current;
    current = head;
    for (int i = 0; i < Size; i++) {
        cout << current->data << "\t";
        current = current->next;
    }
}

template<typename T>
T& Queue<T>::operator[](const int index)
{
    int counter = 0;
    Node<T>* current = this->head;
    while (current != nullptr) {
        if (counter == index) {
            return current->data;
        }
        current = current->next;
        counter++;
    }
}

template<typename T>
T Queue<T>::get_front() {
    return head->data;
}

class Time {
    int minut, hour;
    int pastTime = 0;
public:
    void setMinut(int minut) { this->minut = minut; }
    void setHour(int hour) { this->hour = hour; }
    void add_time(int minut) {
        int count = hour * 60 + this->minut + minut;
        hour = count / 60;
        this->minut = count % 60;
        pastTime += minut;
    }
    int cout_display() {
        if (minut < 10) {
            string minute_string;
            minute_string = "0" + to_string(minut);
            cout << hour << ":" << minute_string;
            return 0;
        }
        cout << hour << ":" << minut;
        return 0;
    }
    int GetPast() { return pastTime; }
};

class Plane {
    int number;             //Номер самолета
    string NameCity;        //Место отправления/прибытия
public:
    Plane(string city = "", int number = 0) {
        this->NameCity = city;
        this->number = number;
    }
    int get_Number() { return number; }
    string get_NameCity() { return NameCity; }
};



class Runway{
    Queue<Plane> PlaneUp;               //Очередь на взлет
    Queue<Plane> PlaneDown;             //Очередь на посадку
    Queue<Plane> QueuePlaneInUp;        //Очередь в очередь на взлет
    Plane pop_plane;
    int MaxCountPlaneUp;                //Максимальное кол-во самолетов в очереди на взлет
    int MaxCountPlaneDown;              //Максимальное кол-во самолетов в очереди на посадку
    int SpeedCountaitrplane;            //Кол-во прилетающих и взлетающих самолетов
    int numberPlane=1;                  //Индивидульаный номер самолета
    Time time;
    bool fistPlay=false;
    bool statusPlane;
public:
    Runway() {
        cout << "Введите максимальное кол-во самолётов в очереди на взлёт: ";
        cin >> MaxCountPlaneUp;
        cout << "Введите максимальное кол-во самолётов в очереди на посадку: ";
        cin >> MaxCountPlaneDown;
        cout << "Введите предполагаемое число прилетающих и взлетающих самолётов в единицу времени: ";
        cin >> SpeedCountaitrplane;
        time.setHour(12);
        time.setMinut(00);
    }
    void Display(){                     //Вывод в консоль очереди на взлет и посадку
        system("cls");
        cout << "Время\t|\tНомер\t|\tМаршрут\t\t\t|\t\tСтатус" << endl;
        cout << "-------------------------------------------------------------------------------------" << endl;
        for (int i = 0; i < PlaneDown.GetSize(); i++) {
            time.cout_display();
            cout << "\t|\t№T0" << PlaneDown[i].get_Number() << "\t|\t" << PlaneDown[i].get_NameCity() << " - Астрахань \t|\t" << "В очереди на посадку." << endl;
            cout << "-------------------------------------------------------------------------------------" << endl;
        }
        for (int i = 0; i < PlaneUp.GetSize(); i++) {
            time.cout_display();
            cout << "\t|\t№T0" << PlaneUp[i].get_Number() << "\t|\t" << PlaneUp[i].get_NameCity() << " - Астрахань \t|\t" << "В очереди на взлет." << endl;
            cout << "-------------------------------------------------------------------------------------" << endl;
        }
        cout << "|";
        time.cout_display();
        if (statusPlane)
            cout << ". Самолет №T0" << pop_plane.get_Number() << " Астрахань - " << pop_plane.get_NameCity() << " совершил взлет." << "\t\t\t\t|" << endl;
        else
            cout << ". Самолет №T0" << pop_plane.get_Number() << " " << pop_plane.get_NameCity() <<" - Астрахань совершил посадку." << "\t\t\t\t|" << endl;
        cout << "-------------------------------------------------------------------------------------" << endl;
        countPlaneinQueueDown = PlaneDown.GetSize();
        countPlaneinQueueUp = PlaneUp.GetSize();
        fistPlay = true;

    }                    
    void AddPlane() {
        int countPlaneUp;
        int countPlaneDown;
        string namaCity[]{ "Москва","Токио","Найроби","Рио","Берлин","Денвер","Хельсинки",
                            "Стокгольм", "Осло","Лиссабон","Манила", "Палермо","Богота","Марсель" };
        random_device rd;
        mt19937 gen(rd());
        poisson_distribution<> rnd(SpeedCountaitrplane);
        countPlaneUp = rnd(gen);
        countPlaneDown = rnd(gen);
        if (MaxCountPlaneDown == 0)
            countPlaneDown = 0;
        if (MaxCountPlaneUp == 0)
            countPlaneUp = 0;
        countFly = countFly + countPlaneUp + countPlaneDown;
        countReqPlaneinUp += countPlaneUp;
        countReqPlaneinDown += countPlaneDown;

        for (int i = 0; i < countPlaneUp; i++) {
            if (PlaneUp.GetSize() < MaxCountPlaneUp) {
                countAdoptedPlaneinUp++;
                Plane plane(namaCity[rand() % 14], numberPlane);
                PlaneUp.enQueue(plane);
                numberPlane++;
            }
            else {
                Plane plane(namaCity[rand() % 14], numberPlane);
                QueuePlaneInUp.enQueue(plane);
                numberPlane++;
            }
            if (fistPlay)
                time.add_time(5);
        }
        for (int i = 0; i < countPlaneDown; i++) {
            if (PlaneDown.GetSize() < MaxCountPlaneDown) {
                countAdoptedPlaneinDown++;
                Plane plane(namaCity[rand() % 14], numberPlane);
                PlaneDown.enQueue(plane);
                numberPlane++;
            }
            else {
                Plane plane(namaCity[rand() % 14], numberPlane);
                numberPlane++;
                if (fistPlay) {
                    time.cout_display();
                    cout << ". Самолет №T0" << plane.get_Number() << " " << plane.get_NameCity() << "-Астрахань " << "отправлен в другой аэропорт." << endl;
                }
                Sleep(1000);
            }
            if (fistPlay)
                time.add_time(5);
        }
    }
    void changeQueueInUp() {
        if (QueuePlaneInUp.GetSize() != 0) {
            for (int i = 0; i < QueuePlaneInUp.GetSize() && PlaneUp.GetSize() < MaxCountPlaneUp; i++) {
                Plane plane = QueuePlaneInUp.get_front();
                QueuePlaneInUp.deQueue();
                PlaneUp.enQueue(plane);
            }
        }
        time.add_time(10);
    }

    int mainProcces() {
        if (PlaneDown.GetSize() != 0) {
            countPlaneFlyDown++;
            pop_plane = PlaneDown.get_front();
            PlaneDown.deQueue();
            time.add_time(15);
            statusPlane = false;
            return 0;
        }
        if (PlaneUp.GetSize() != 0) {
            countPlaneFlyUp++;
            pop_plane = PlaneUp.get_front();
            PlaneUp.deQueue();
            time.add_time(15);
            statusPlane = true;
            return 0;
        }
        
    }
    bool GetTime(int interval){
        if (time.GetPast() > interval)
            return false;
        return true;
    }
};

bool ExamExs2(Queue<char>& que, Stack<char>& stack) {
    for (int i = 0; i < que.GetSize(); i++) {
        if (que.get_front() != stack.get_top())
            return false;
        stack.pop_back();
        que.deQueue();
    }
    return true;
}

int main()
{
    setlocale(LC_ALL, "RUS");
    cout << "Канбетов Р.Б. ДИПРБ-21. Лабораторная работа №3" << endl;
    int way=1;
    while (way != 0) {
        cout << "Выберите задание(чтобы выйти введите 0): ";
        cin >> way;
        if (way == 1) {
            int IntervalTime;                   //Интервал времени для моделирования
            cout << "Введите интервал времени для моделирования(в минутах): ";
            cin >> IntervalTime;
            cout << endl;
            Runway airport;
            for (int i = 0; airport.GetTime(IntervalTime); ) {
                airport.AddPlane();
                airport.mainProcces();
                airport.changeQueueInUp();
                airport.Display();
                Sleep(5000);
            }
            cout << endl;
            cout << "Общее кол-во обработанных запросов: " << countFly << endl;
            cout << "Кол-во запросов на взлёт " << countReqPlaneinUp << endl;
            cout << "Кол-во запросов на посадку " << countReqPlaneinDown << endl;
            cout << "Кол-во принятых запросов на взлёт " << countAdoptedPlaneinUp << endl;
            cout << "Кол-во принятых запросов на посадку " << countAdoptedPlaneinDown << endl;
            cout << "Кол-во отклонённых запросов на взлёт " << countReqPlaneinUp - countAdoptedPlaneinUp << endl;
            cout << "Кол-во отклонённых запросов на посадку " << countReqPlaneinDown - countAdoptedPlaneinDown << endl;
            cout << "Кол-во взлетевших самолётов " << countPlaneFlyUp << endl;
            cout << "Кол-во приземлившихся самолётов " << countPlaneFlyDown << endl;
            cout << "Кол -во самолётов, оставшихся в очереди на взлёт " << countPlaneinQueueUp << endl;
            cout << "Кол -во самолётов, оставшихся в очереди на посадку " << countPlaneinQueueDown << endl;
            cout << "Среднее кол-во поступивших запросов на взлёт " << countReqPlaneinUp / (IntervalTime / 15) << endl;
            cout << "Среднее кол-во поступивших запросов на приземление " << countReqPlaneinDown / (IntervalTime / 15) << endl;
        }
        if (way == 2) {
            string lineStr;
            Queue<char> que;
            Stack<char> stack;
            cout << "Введите строку текста:" << endl;
            cin >> lineStr;
            for (int i = 0; i < lineStr.size(); i++) {
                que.enQueue(lineStr[i]);
                stack.push_back(lineStr[i]);
            }
            if (ExamExs2(que, stack)) {
                cout << "Строка палиндром." << endl;
            }
            else
                cout << "Строка не является палиндромом." << endl;
        }
    }
    cout << "Всего хорошего" << endl;
}
