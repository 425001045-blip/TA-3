#ifndef HASHTABLE_H_INCLUDED
#define HASHTABLE_H_INCLUDED

#include <iostream>
#include <vector>
#include <list>
#include "Asset.h"
using namespace std;

class HashTable {
private:
    static const int SIZE = 10;

    vector<list<Asset*> > table;

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        table.resize(SIZE);
    }

    void insertAsset(Asset* asset) {
        int index = hashFunction(asset->id);

        table[index].push_back(asset);
    }

    Asset* searchAsset(int id, int& steps) {
        int index = hashFunction(id);

        steps = 0;

        for (Asset* asset : table[index]) {
            steps++;

            if (asset->id == id) {
                return asset;
            }
        }

        return NULL;
    }

    void displayTable() {
        for (int i = 0; i < SIZE; i++) {
            cout << "Bucket " << i << ": ";

            for (Asset* asset : table[i]) {
                cout << asset->id << " -> ";
            }

            cout << "NULL" << endl;
        }
    }
};




#endif // HASHTABLE_H_INCLUDED
