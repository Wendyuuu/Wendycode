#ifndef ENTITY_H
#define ENTITY_H

#include <string>
using namespace std;

struct ScenicSpot {
    int id;
    string name;
    string category;
    int popularity;
    double score;
};

struct Food {
    int id;
    string name;
    string cuisine;
    string restaurant;
    int popularity;
    double score;
    double distance;
};

struct Facility {
    int id;
    string name;
    string type;
    int locationId;
    double distance;
};

struct Location {
    int id;
    string name;
};

struct Road {
    int from;
    int to;
    double distance;
    double congestion;
};

struct User {
    int id;
    string username;
    string password;
};

struct Diary {
    int id;
    string title;
    string content;
    int views;
    double score;
};

#endif