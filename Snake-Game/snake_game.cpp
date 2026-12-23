#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib> 
using namespace std;


const int width = 20;
const int height = 20;


struct Node {
    int x, y;
    Node* next;
};

struct StackNode {
    int x, y;
    StackNode* next;
};


struct FoodNode {
    int x, y;
    FoodNode* next;
};


Node* head = nullptr;
Node* tail = nullptr;

StackNode* topStack = nullptr;      
FoodNode* frontFood = nullptr;      
FoodNode* rearFood = nullptr;

char dir;
bool gameOver;
int score = 0; 


void insertAtHead(int x, int y) {
    Node* newNode = new Node();
    newNode->x = x;
    newNode->y = y;
    newNode->next = head;
    head = newNode;
    if (!tail) tail = newNode;
}

void deleteTail() {
    if (!head) return;
    if (head == tail) {
        delete head;
        head = tail = nullptr;
        return;
    }
    Node* temp = head;
    while (temp->next != tail) temp = temp->next;
    delete tail;
    tail = temp;
    tail->next = nullptr;
}



void pushStack(int x, int y) {
    StackNode* node = new StackNode();
    node->x = x;
    node->y = y;
    node->next = topStack;
    topStack = node;
}

void popStack(int &x, int &y) {
    if (!topStack) return;
    x = topStack->x;
    y = topStack->y;
    StackNode* temp = topStack;
    topStack = topStack->next;
    delete temp;
}


void enqueueFood(int x, int y) {
    FoodNode* node = new FoodNode();
    node->x = x;
    node->y = y;
    node->next = nullptr;
    if (!rearFood) frontFood = rearFood = node;
    else {
        rearFood->next = node;
        rearFood = node;
    }
}

void dequeueFood(int &x, int &y) {
    if (!frontFood) return;
    x = frontFood->x;
    y = frontFood->y;
    FoodNode* temp = frontFood;
    frontFood = frontFood->next;
    if (!frontFood) rearFood = nullptr;
    delete temp;
}


void Draw() {
    system("cls");
    cout << "Score: " << score << endl; 

    
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) cout << "#";
            bool printed = false;

            // Snake
            Node* temp = head;
            while (temp) {
                if (temp->x == j && temp->y == i) {
                    if (temp == head) cout << "O";
                    else cout << "o";
                    printed = true;
                    break;
                }
                temp = temp->next;
            }

            // Food (first in queue)
            if (!printed && frontFood && frontFood->x == j && frontFood->y == i) {
                cout << "F";
                printed = true;
            }

            if (!printed) cout << " ";

            if (j == width - 1) cout << "#";
        }
        cout << endl;
    }

    
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;
}


void Input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'w': dir = 'W'; break;
            case 's': dir = 'S'; break;
            case 'a': dir = 'A'; break;
            case 'd': dir = 'D'; break;
            case 'u': {
                int lastX, lastY;
                popStack(lastX, lastY);
                if (head) {
                    deleteTail();               
                    insertAtHead(lastX, lastY); 
                }
                break;
            }
            case 'x': gameOver = true; break;
        }
    }
}



bool checkSelfCollision(int x, int y) {
    Node* temp = head;
    while (temp) {
        if (temp != head && temp->x == x && temp->y == y) return true;
        temp = temp->next;
    }
    return false;
}


void Logic() {
    
    int newX = head->x;
    int newY = head->y;
    switch (dir) {
        case 'W': newY--; break;
        case 'S': newY++; break;
        case 'A': newX--; break;
        case 'D': newX++; break;
    }

   
    if (newX < 0 || newX >= width || newY < 0 || newY >= height) {
        gameOver = true;
        return;
    }

   
    if (checkSelfCollision(newX, newY)) {
        gameOver = true;
        return;
    }

   
    pushStack(head->x, head->y);


    insertAtHead(newX, newY);

   
    if (frontFood && newX == frontFood->x && newY == frontFood->y) {
        int fx, fy;
        dequeueFood(fx, fy); 
        score++;             
        
        enqueueFood(rand() % (width - 2) + 1, rand() % (height - 2) + 1);
    } else {
        deleteTail(); 
    }
}


void Setup() {
    gameOver = false;
    dir = 'D'; 
    insertAtHead(width / 2, height / 2);

   
    for (int i = 0; i < 3; i++)
        enqueueFood(rand() % (width - 2) + 1, rand() % (height - 2) + 1);
}


int main() {
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(100); 
    }

    cout << "\nGame Over! Final Score: " << score << endl;
    return 0;
}
