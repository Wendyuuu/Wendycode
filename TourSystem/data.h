#ifndef DATA_H
#define DATA_H

#include <vector>
#include <string>
#include "entity.h"

using namespace std;

vector<ScenicSpot> loadSpots(string filename);
vector<Food> loadFoods(string filename);
vector<Facility> loadFacilities(string filename);

#endif