#ifndef ASSETINDEXES_H_INCLUDED
#define ASSETINDEXES_H_INCLUDED

#include <iostream>
#include <map>
#include <vector>
#include "Asset.h"
#include "BST.h"
#include "HASHTABLE.h"
using namespace std;

class AssetIndexes {
private:
    // Stores the original asset records
    map<int, Asset> assets;

    BST bst;
    HashTable hashTable;

public:
    bool addAsset(Asset asset) {

        // Reject duplicate IDs first
        if (assets.find(asset.id) != assets.end()) {
            cout << "Duplicate ID rejected: "
                 << asset.id << endl;

            return false;
        }

        // Store the asset
        map<int, Asset>::iterator result =
            assets.insert(make_pair(asset.id, asset)).first;

        // Get the address of the original record
        Asset* record = &(result->second);

        // Insert the same record into both indexes
        bst.insertAsset(record);
        hashTable.insertAsset(record);

        cout << "Asset successfully added: "
             << asset.id << endl;

        return true;
    }

    Asset* searchBST(int id, int& steps) {
        return bst.searchAsset(id, steps);
    }

    Asset* searchHash(int id, int& steps) {
        return hashTable.searchAsset(id, steps);
    }

    void displayBST() {
        bst.displayInorder();
    }

    void displayHash() {
        hashTable.displayTable();
    }

     //sorted report read every stored record.
    void getAllAssets(vector<const Asset*>& out) const {
        for (map<int, Asset>::const_iterator it = assets.begin(); it != assets.end(); ++it) {
            out.push_back(&(it->second));
        }
    }
};



#endif
