#include <windows.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include "entity.h"
#include "recommend.h"
#include "data.h"

using namespace std;

/**
 * 功能：景点推荐与查询模块
 *
 * 实现功能：
 * 1. 按热度推荐Top10景点
 * 2. 按评分推荐Top10景点
 * 3. 根据关键字查询景点
 * 4. 对查询结果进行排序
 *
 * 涉及算法：
 * Top-K堆排序
 * 顺序查找
 * 排序算法
 */
void showSpotMenu(vector<ScenicSpot> spots) {
    int choice;

    cout << "\n===== 景点推荐 =====" << endl;
    cout << "1. 按热度推荐Top10" << endl;
    cout << "2. 按评分推荐Top10" << endl;
    cout << "3. 按关键字查询景点" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "请选择：";
    cin >> choice;

    // 按热度推荐景点
    if (choice == 1) {
        vector<ScenicSpot> result = getTopKSpotsByPopularity(spots, 10);

        for (auto spot : result) {
            cout << spot.name << " 类别：" << spot.category
                 << " 热度：" << spot.popularity
                 << " 评分：" << spot.score << endl;
        }
    }

    // 按评分推荐景点
    else if (choice == 2) {
        vector<ScenicSpot> result = getTopKSpotsByScore(spots, 10);

        for (auto spot : result) {
            cout << spot.name << " 类别：" << spot.category
                 << " 热度：" << spot.popularity
                 << " 评分：" << spot.score << endl;
        }
    }

    // 景点关键字查询
    else if (choice == 3) {

        string keyword;

        cout << "请输入景点名称/类别关键字：";
        cin >> keyword;

        // 根据关键字查找景点
        vector<ScenicSpot> result =
            searchSpotsByKeyword(spots, keyword);

        if (result.empty()) {
            cout << "未找到相关景点。" << endl;
        } else {

            int sortChoice;

            cout << "\n请选择查询结果排序方式：" << endl;
            cout << "1. 按热度排序" << endl;
            cout << "2. 按评分排序" << endl;
            cout << "0. 不排序" << endl;
            cout << "请选择：";

            cin >> sortChoice;

            // 根据用户选择对查询结果排序
            if (sortChoice == 1) {
                sort(result.begin(), result.end(),
                     [](ScenicSpot a, ScenicSpot b) {
                         return a.popularity > b.popularity;
                     });
            }
            else if (sortChoice == 2) {
                sort(result.begin(), result.end(),
                     [](ScenicSpot a, ScenicSpot b) {
                         return a.score > b.score;
                     });
            }

            cout << "\n查询结果如下：" << endl;

            for (auto spot : result) {
                cout << spot.name << " 类别：" << spot.category
                     << " 热度：" << spot.popularity
                     << " 评分：" << spot.score << endl;
            }
        }
    }
}

/**
 * 功能：美食推荐与查询模块
 *
 * 实现功能：
 * 1. 按热度推荐Top10美食
 * 2. 按评分推荐Top10美食
 * 3. 按距离推荐Top10美食
 * 4. 根据关键字查询美食
 * 5. 根据菜系筛选美食
 *
 * 涉及算法：
 * Top-K堆排序
 * 顺序查找
 * 排序算法
 */
void showFoodMenu(vector<Food> foods) {

    int choice;

    cout << "\n===== 美食推荐 =====" << endl;
    cout << "1. 按热度推荐Top10" << endl;
    cout << "2. 按评分推荐Top10" << endl;
    cout << "3. 按距离推荐Top10" << endl;
    cout << "4. 按关键字查询美食" << endl;
    cout << "5. 按菜系筛选美食" << endl;
    cout << "0. 返回主菜单" << endl;
    cout << "请选择：";

    cin >> choice;

    // 按热度推荐
    if (choice == 1) {

        vector<Food> result =
            getTopKFoodsByPopularity(foods, 10);

        for (auto food : result) {
            cout << food.name << " 菜系：" << food.cuisine
                 << " 店铺：" << food.restaurant
                 << " 热度：" << food.popularity
                 << " 评分：" << food.score
                 << " 距离：" << food.distance << "km" << endl;
        }
    }

    // 按评分推荐
    else if (choice == 2) {

        vector<Food> result =
            getTopKFoodsByScore(foods, 10);

        for (auto food : result) {
            cout << food.name << " 菜系：" << food.cuisine
                 << " 店铺：" << food.restaurant
                 << " 热度：" << food.popularity
                 << " 评分：" << food.score
                 << " 距离：" << food.distance << "km" << endl;
        }
    }

    // 按距离推荐
    else if (choice == 3) {

        vector<Food> result =
            getTopKFoodsByDistance(foods, 10);

        for (auto food : result) {
            cout << food.name << " 菜系：" << food.cuisine
                 << " 店铺：" << food.restaurant
                 << " 热度：" << food.popularity
                 << " 评分：" << food.score
                 << " 距离：" << food.distance << "km" << endl;
        }
    }

    // 关键字查询
    else if (choice == 4) {

        string keyword;

        cout << "请输入美食名称/菜系/店铺关键字：";
        cin >> keyword;

        // 根据关键字查找美食
        vector<Food> result =
            searchFoodsByKeyword(foods, keyword);

        if (result.empty()) {
            cout << "未找到相关美食。" << endl;
        } else {

            int sortChoice;

            cout << "\n请选择查询结果排序方式：" << endl;
            cout << "1. 按热度排序" << endl;
            cout << "2. 按评分排序" << endl;
            cout << "3. 按距离排序" << endl;
            cout << "0. 不排序" << endl;
            cout << "请选择：";

            cin >> sortChoice;

            // 按用户要求排序
            if (sortChoice == 1) {
                sort(result.begin(), result.end(),
                     [](Food a, Food b) {
                         return a.popularity > b.popularity;
                     });
            }
            else if (sortChoice == 2) {
                sort(result.begin(), result.end(),
                     [](Food a, Food b) {
                         return a.score > b.score;
                     });
            }
            else if (sortChoice == 3) {
                sort(result.begin(), result.end(),
                     [](Food a, Food b) {
                         return a.distance < b.distance;
                     });
            }

            cout << "\n查询结果如下：" << endl;

            for (auto food : result) {
                cout << food.name << " 菜系：" << food.cuisine
                     << " 店铺：" << food.restaurant
                     << " 热度：" << food.popularity
                     << " 评分：" << food.score
                     << " 距离：" << food.distance << "km" << endl;
            }
        }
    }

    // 菜系筛选
    else if (choice == 5) {

        string cuisine;

        cout << "请输入菜系名称（如：川菜/京菜/闽菜）：";
        cin >> cuisine;

        // 根据菜系筛选美食
        vector<Food> result =
            filterFoodsByCuisine(foods, cuisine);

        if (result.empty()) {
            cout << "未找到该菜系的美食。" << endl;
        } else {

            cout << "\n筛选结果如下：" << endl;

            for (auto food : result) {
                cout << food.name << " 菜系：" << food.cuisine
                     << " 店铺：" << food.restaurant
                     << " 热度：" << food.popularity
                     << " 评分：" << food.score
                     << " 距离：" << food.distance << "km" << endl;
            }
        }
    }
}

/**
 * 功能：场所查询模块
 *
 * 实现功能：
 * 1. 根据设施类别查询
 * 2. 根据设施名称模糊查询
 * 3. 按距离从近到远排序输出
 */
void showFacilityMenu(vector<Facility> facilities) {

    string type;

    cout << "\n===== 场所查询 =====" << endl;
    cout << "请输入要查询的设施类别（如：洗手间/超市/食堂/咖啡馆）：";

    cin >> type;

    // 查询符合条件的设施
    vector<Facility> result =
        searchFacilitiesByType(facilities, type);

    if (result.empty()) {
        cout << "未找到该类别的设施。" << endl;
    } else {

        cout << "\n查询结果如下：" << endl;

        for (auto facility : result) {
            cout << facility.name
                 << " 类型：" << facility.type
                 << " 位置编号：" << facility.locationId
                 << " 距离：" << facility.distance << "km" << endl;
        }
    }
}

/**
 * 主函数
 *
 * 功能：
 * 1. 初始化控制台编码
 * 2. 加载系统数据
 * 3. 显示主菜单
 * 4. 调用各功能模块
 *
 * A模块负责人：
 * 景点推荐
 * 美食推荐
 * 场所查询
 */
int main() {

    // 设置控制台UTF-8编码，解决中文乱码问题
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // 从文件加载系统数据
    vector<ScenicSpot> spots =
        loadSpots("data/spots.txt");

    vector<Food> foods =
        loadFoods("data/foods.txt");

    vector<Facility> facilities =
        loadFacilities("data/facilities.txt");

    int choice;

    // 系统主循环
    while (true) {

        cout << "\n===== 个性化旅游系统 =====" << endl;
        cout << "1. 景点推荐与查询" << endl;
        cout << "2. 美食推荐与查询" << endl;
        cout << "3. 场所查询" << endl;
        cout << "4. 路线规划" << endl;
        cout << "5. 旅游日记" << endl;
        cout << "0. 退出系统" << endl;
        cout << "请选择功能：";

        cin >> choice;

        if (choice == 1) {
            showSpotMenu(spots);
        }
        else if (choice == 2) {
            showFoodMenu(foods);
        }
        else if (choice == 3) {
            showFacilityMenu(facilities);
        }
        else if (choice == 4) {
            cout << "路线规划模块由B同学负责。" << endl;
        }
        else if (choice == 5) {
            cout << "旅游日记模块由C同学负责。" << endl;
        }
        else if (choice == 0) {
            cout << "系统已退出。" << endl;
            break;
        }
        else {
            cout << "输入错误，请重新选择。" << endl;
        }
    }

    return 0;
}