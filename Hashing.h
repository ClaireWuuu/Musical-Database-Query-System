//
//  Hashing.h
//  22C_Team Project
//
//  Created by Patricia Wu on 6/18/19.
//  Copyright © 2019 Patricia Wu. All rights reserved.
//

#ifndef Hashing_h
#define Hashing_h
#include "HashList.h"
#include <fstream>
#include <string>
#include <cmath>
using namespace std;

template<class T>
class Hashing
{
private:
    HashList<T> *hashTable;
    int occupied;
    double loadFactor;
    int longestPath;
    int totalCo;
    int size;
    string key;
    void reHashing(string decided,string _extractKey(T));
    long decidedIn(string, string);
    bool findPrime(int);
    long GoodHashFunction(string key);
    long BadHashFunction(string key);
    
public:
    //hash operation
    Hashing();
    Hashing(int SIZE);
    int NextPrime(int);
    void displayHash(string _extractKey(T));
    void setSize(int si){size = NextPrime(si);}
    int getSize() const {return size;}
    double getLoad()const{return loadFactor;}
    void insert(T, string, string,string _extractKey(T));
    bool searchHash(T &dataOut, T, string, long &, string, int _compare(T,T));
    bool deleteHash(T &dataOut, string, string);
    //    void displayHash(void display(T &dataOut));
    void Stat();
    void writetoFile(string filename);
    
    ~Hashing(){delete [] hashTable;}
};
#endif /* Hashing_h */


template<class T>
Hashing<T>::Hashing()
{
    occupied = 0;
    loadFactor = 0;
    size = 0;
    hashTable = new HashList<T>[size];
    
}


template<class T>
Hashing<T>::Hashing(int SIZE)
{
    occupied = 0;
    loadFactor = 0;
    size = SIZE;
    hashTable = new HashList<T>[size];
}
//determine hashTable size
template<class T>
int Hashing<T>::NextPrime(int deal)
{
    while(findPrime(deal) == false)
        deal++;
    return deal;
}
//determine if the key is prime
template<class T>
bool Hashing<T>::findPrime(int key)
{
    int deal = sqrt(key);
    for(int i = 2; i <= deal; i++)
        if(key % i == 0)
            return false;
    return true;
}
//decided to use good hash or bad hash function
template<class T>
long Hashing<T>::decidedIn(string key, string decided)
{
    long index;
    if(decided == "good")
    {
        index = GoodHashFunction(key);
    }
    else
    {
        index = BadHashFunction(key);
    }
    
    return index;
}

//Calculte the sum of the every character with coffienct of order from key
template<class T>
long Hashing<T>::GoodHashFunction(string key)
{
    long length = key.length();
    long index = 0;
    for(int i = 0; i < length; i++)
        index += key[i] * i;
    return index % size ;
}

//Calculte the sum of the last four character from key
template<class T>
long Hashing<T>::BadHashFunction(string key)
{
    long length = key.length();
    long index = 0;
    for(int i = 3; i < length - 4; i++)
        index += key[i];
    return index % size;
}
//insert in hashTable
template<class T>
void Hashing<T>::insert(T dataIn, string key, string decided,string _extractKey(T))
{
    long index = decidedIn(key,decided);
    if(hashTable[index].getCount() == 0)
        occupied++;
    hashTable[index].insert(dataIn);
    loadFactor = 1.0 * occupied / size;
    if (loadFactor > 0.75)
    {
        reHashing(decided,_extractKey);
    }
}

//search
template<class T>
bool Hashing<T>::searchHash(T &dataOut, T dataIn, string key, long & indexReturn,string decided,int _compare(T,T))
{
    long index = decidedIn(key,decided);
    indexReturn = index;
    return hashTable[index].search(dataIn, dataOut,_compare);
}

template<class T>
bool Hashing<T>::deleteHash(T &dataOut, string key,string decided)
{
    bool deleted = false;
    long index = decidedIn(key,decided);
    
    deleted = hashTable[index].deleteNode(dataOut);
    if(hashTable[index].getCount() == 0)
        occupied--;
    return deleted;
}
//Some number from hash Table
template<class T>
void Hashing<T>::Stat()
{
    totalCo = 0;
    loadFactor = 1.0 * occupied / size;
    longestPath = hashTable[0].getCount();
    for(int i = 0; i < size; i++){
        if(longestPath < hashTable[i].getCount())
            longestPath = hashTable[i].getCount();
        if(hashTable[i].getCount() > 1)
            totalCo += hashTable[i].getCount() - 1;
    }
    cout << "-------STAT-------" <<endl;
    cout << "Size " << size << endl;
    cout << "LoadFactor: " << loadFactor << endl;
    cout << "LongestPath: " << longestPath << endl;
    cout << "Total Collsion: " << totalCo << endl;
    cout << "-------STAT-------" <<endl;
}

//rehashing(SIZE is for the old HashingTable, function pointer to pass key in)
template<class T>
void Hashing<T>::reHashing(string decided,string _extractKey(T))
{
    long index;
    
    T item;
    string itemkey;
    bool flag = false;
    int SIZE = size;
    int _occupied = 0;
    
    setSize(size*2);
    
    HashList<T> *tempTable = new HashList<T> [size];
    for(int i = 0; i < SIZE; i++)
    {
        while(hashTable[i].getCount() != 0)
        {
            
            item = hashTable[i].getEndItem();
            itemkey = extractKey(item);
            flag = true;
            index = decidedIn(itemkey,decided);
            tempTable[index].insert(item);
            hashTable[i].deleteNode(item);
        }
        if(flag)
        {if(tempTable[index].getCount() == 1)
            _occupied++;
         if(tempTable[index].getCount() > 1)
          totalCo += tempTable[index].getCount() - 1;
        }
    }
    occupied = _occupied;
    delete [] hashTable;
    hashTable = tempTable;
    cout << "Rehashed!\n";

}

//display Hash per LinkedList
template<class T>
void Hashing<T>::displayHash(string _extractKey(T))
{
    cout << "~~~Display Hash Table~~~~" << endl;
    cout << "Bucket  Item    ID\n";
    cout << "======  ====  ===========\n";
    for(int i = 0; i < size; i++)
    {
        cout  << setw(3) << i << setw(7) << hashTable[i].getCount() << setw(14);
        hashTable[i].displayList(_extractKey);
        cout << endl;
    }
}

//write to out file
template <class T>
void Hashing<T>::writetoFile(string filename)
{
    {
        ofstream outfile;
        outfile.open(filename);
        for(int i = 0; i < size; i++)
        {
            outfile << hashTable[i];
        }
        outfile.close();
    }
}
