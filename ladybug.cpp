#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
using namespace std;

#define SIZE 24
#define ITER 10000

typedef struct{
    int key;
    int value;
} entry;

class node{
    private:
    int hour;
    node* cw;
    node* ccw;
    bool colored;

    public:
    node(int h){
        hour = h;
        colored = false;
    };
    void setCW(node* n){
        cw = n;
    };
    void setCCW(node* n){
        ccw = n;
    };
    void setColor(){
        colored = true;
    }
    void resetColor(){
        colored = false;
    }
    node* CW();
    node* CCW();
    int getHour(){return hour;};
    bool getColor(){return colored;};

};

class CircleQueue{
    private:
    node* first;
    node* point;

    public:
    CircleQueue(){
        first = nullptr;
        point = nullptr;
    }
    CircleQueue(node* n){
        n->setCW(n);
        n->setCCW(n);
        first = n;
        point = n;
    };
    void addNode(node* n){ //adding node to the right
        if(first == nullptr){
        n->setCW(n);
        n->setCCW(n);
        first = n;
        point = n;
        } 
        else {
        point->setCW(n);
        n->setCCW(point);
        n->setCW(first);
        first->setCCW(n);
        point = n;
        }
    };
    node* getFirst(){
        return first;
    }
    node* resetClock(){
        if(first != nullptr){
            node* ptr = first;
            do {
            ptr->resetColor();
            ptr = ptr->CW();
        } while(ptr != first);
        return first->CCW();
        }
        else return nullptr;
    }
    
};

node* node::CW(){
    return cw;
}

node* node::CCW(){
    return ccw;
}

int clockPuzzle(node* n, int size){
    
    int numC = 0;
    int rv;
    int last = 0;
    while(numC < size){
        rv = rand() % 2;
        //cout << "@ hour " << n->getHour() << " ";
        if(n->getColor() == false){
            n->setColor();
            numC+=1;
            last = n->getHour();
        }
        if(rv == 1) n = n->CW();
        else n = n->CCW();
    }
    cout << endl;
    return last;
}

void createHist(int num, node* n, CircleQueue& c, int size){
    entry hash[size];
    int result = 0;
    for(int i = 0; i < size ; i++)
        hash[i] = {i + 1, 0};
    
    for(int i = 0; i<num; i++){
        result = clockPuzzle(n, size);
        hash[result - 1].value++;
        cout << "\rProgress: " << (i*100/num) << "%     " << flush;
        n = c.resetClock();
    }
    cout << endl;
    double p = 0;
    for(auto &x : hash){
        p = static_cast<double>(x.value)/num;
        cout << "Hour " << x.key << ": " << x.value << "; Probability = %" << (p*100) << endl;
    }
}

int main(){
    std::cout.sync_with_stdio(false);
std::cout.setf(std::ios::unitbuf); // auto-flush after every <<
    CircleQueue cq = CircleQueue();
    for(int i = 1; i < (SIZE + 1); i++){
        node* h = new node(i);
        cq.addNode(h);
    }
    node* ladybug = cq.getFirst();
    ladybug = ladybug->CCW();
    srand(time(0)); //seed
    //int res = clockPuzzle(ladybug);
    //cout << res << endl;
    createHist(ITER, ladybug, cq, SIZE);
    return 0;
}