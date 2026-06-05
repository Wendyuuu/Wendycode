#include "data.h"
#include <fstream>
#include <iostream>

using namespace std;

vector<ScenicSpot> loadSpots(string filename) {
    vector<ScenicSpot> spots;
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "景点数据文件打开失败：" << filename << endl;
        return spots;
    }

    ScenicSpot spot;
    while (fin >> spot.id >> spot.name >> spot.category >> spot.popularity >> spot.score) {
        spots.push_back(spot);
    }

    fin.close();
    return spots;
}

vector<Food> loadFoods(string filename) {
    vector<Food> foods;
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "美食数据文件打开失败：" << filename << endl;
        return foods;
    }

    Food food;
    while (fin >> food.id >> food.name >> food.cuisine >> food.restaurant
               >> food.popularity >> food.score >> food.distance) {
        foods.push_back(food);
    }

    fin.close();
    return foods;
}

vector<Facility> loadFacilities(string filename) {
    vector<Facility> facilities;
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "服务设施数据文件打开失败：" << filename << endl;
        return facilities;
    }

    Facility facility;
    while (fin >> facility.id >> facility.name >> facility.type
               >> facility.locationId >> facility.distance) {
        facilities.push_back(facility);
    }

    fin.close();
    return facilities;
}