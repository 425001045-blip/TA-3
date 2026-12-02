#ifndef ASSET_H_INCLUDED
#define ASSET_H_INCLUDED

#include <string>
using namespace std;

struct Asset {
    int id;
    string name;
    char location;
    string status;

    Asset(int assetID, string assetName,
          char assetLocation, string assetStatus) {

        id = assetID;
        name = assetName;
        location = assetLocation;
        status = assetStatus;
    }
};


#endif // ASSET_H_INCLUDED
