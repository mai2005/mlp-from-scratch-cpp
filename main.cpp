#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <fstream>
#include "list/listheader.h"
#include "hash/xMapDemo.h"
#include "heap/HeapDemo.h"
#include "hash/xMap.h"
#include "heap/heap.h"

using namespace std;

int main(int argc, char** argv)
{
    ofstream outFile("outputhash.txt");

    if (!outFile)
    {
        cerr << "Khong the mo file ghi!" << endl;
        return 1;
    }

//    void (*hashDemos[])() = {0, hashDemo1, hashDemo2, hashDemo3, hashDemo4, hashDemo5, hashDemo6, hashDemo7};
//    void (*heapDemos[])() = {0, heapDemo1, heapDemo2, heapDemo3};
    outFile << "TEST DEMO:" << endl;

//    for (int i=1; i<=3; i++)
    {
        outFile << "Demo" << "6" << endl;
        outFile << endl;

        streambuf* coutBuffer = cout.rdbuf();
        cout.rdbuf(outFile.rdbuf()); 
        test6();
        cout.rdbuf(coutBuffer);
    } 

    outFile.close();  
    
    return 0;
}