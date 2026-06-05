#include "recommend.h"
#include <algorithm>
#include <queue>
#include <functional>

/**
 * 功能：获取热度最高的前K个景点
 * 算法：Top-K小根堆
 */
vector<ScenicSpot> getTopKSpotsByPopularity(vector<ScenicSpot> spots, int k) {
    priority_queue<
        ScenicSpot,
        vector<ScenicSpot>,
        function<bool(ScenicSpot, ScenicSpot)>
    > heap([](ScenicSpot a, ScenicSpot b) {
        return a.popularity > b.popularity;  // 小根堆：热度小的在堆顶
    });

    for (auto spot : spots) {
        if (heap.size() < k) {
            heap.push(spot);
        } else if (spot.popularity > heap.top().popularity) {
            heap.pop();
            heap.push(spot);
        }
    }

    vector<ScenicSpot> result;

    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }

    // 最终结果按热度从高到低输出
    sort(result.begin(), result.end(), [](ScenicSpot a, ScenicSpot b) {
        return a.popularity > b.popularity;
    });

    return result;
}

/**
 * 功能：获取评分最高的前K个景点
 * 算法：Top-K小根堆
 */
vector<ScenicSpot> getTopKSpotsByScore(vector<ScenicSpot> spots, int k) {
    priority_queue<
        ScenicSpot,
        vector<ScenicSpot>,
        function<bool(ScenicSpot, ScenicSpot)>
    > heap([](ScenicSpot a, ScenicSpot b) {
        return a.score > b.score;  // 小根堆：评分低的在堆顶
    });

    for (auto spot : spots) {
        if (heap.size() < k) {
            heap.push(spot);
        } else if (spot.score > heap.top().score) {
            heap.pop();
            heap.push(spot);
        }
    }

    vector<ScenicSpot> result;

    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }

    sort(result.begin(), result.end(), [](ScenicSpot a, ScenicSpot b) {
        return a.score > b.score;
    });

    return result;
}

/**
 * 功能：获取热度最高的前K个美食
 * 算法：Top-K小根堆
 */
vector<Food> getTopKFoodsByPopularity(vector<Food> foods, int k) {
    priority_queue<
        Food,
        vector<Food>,
        function<bool(Food, Food)>
    > heap([](Food a, Food b) {
        return a.popularity > b.popularity;
    });

    for (auto food : foods) {
        if (heap.size() < k) {
            heap.push(food);
        } else if (food.popularity > heap.top().popularity) {
            heap.pop();
            heap.push(food);
        }
    }

    vector<Food> result;

    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }

    sort(result.begin(), result.end(), [](Food a, Food b) {
        return a.popularity > b.popularity;
    });

    return result;
}

/**
 * 功能：获取评分最高的前K个美食
 * 算法：Top-K小根堆
 */
vector<Food> getTopKFoodsByScore(vector<Food> foods, int k) {
    priority_queue<
        Food,
        vector<Food>,
        function<bool(Food, Food)>
    > heap([](Food a, Food b) {
        return a.score > b.score;
    });

    for (auto food : foods) {
        if (heap.size() < k) {
            heap.push(food);
        } else if (food.score > heap.top().score) {
            heap.pop();
            heap.push(food);
        }
    }

    vector<Food> result;

    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }

    sort(result.begin(), result.end(), [](Food a, Food b) {
        return a.score > b.score;
    });

    return result;
}

/**
 * 功能：获取距离最近的前K个美食
 * 算法：Top-K大根堆
 */
vector<Food> getTopKFoodsByDistance(vector<Food> foods, int k) {
    priority_queue<
        Food,
        vector<Food>,
        function<bool(Food, Food)>
    > heap([](Food a, Food b) {
        return a.distance < b.distance;  // 大根堆：距离大的在堆顶
    });

    for (auto food : foods) {
        if (heap.size() < k) {
            heap.push(food);
        } else if (food.distance < heap.top().distance) {
            heap.pop();
            heap.push(food);
        }
    }

    vector<Food> result;

    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }

    sort(result.begin(), result.end(), [](Food a, Food b) {
        return a.distance < b.distance;
    });

    return result;
}

/**
 * 功能：根据名称或类别关键字查询景点
 * 算法：顺序查找 + 字符串匹配
 */
vector<ScenicSpot> searchSpotsByKeyword(vector<ScenicSpot> spots, string keyword) {
    vector<ScenicSpot> result;

    for (auto spot : spots) {
        if (spot.name.find(keyword) != string::npos ||
            spot.category.find(keyword) != string::npos) {
            result.push_back(spot);
        }
    }

    return result;
}

/**
 * 功能：根据名称、菜系或店铺关键字查询美食
 * 算法：顺序查找 + 字符串匹配
 */
vector<Food> searchFoodsByKeyword(vector<Food> foods, string keyword) {
    vector<Food> result;

    for (auto food : foods) {
        if (food.name.find(keyword) != string::npos ||
            food.cuisine.find(keyword) != string::npos ||
            food.restaurant.find(keyword) != string::npos) {
            result.push_back(food);
        }
    }

    return result;
}

/**
 * 功能：根据设施类别或设施名称查询场所
 * 特点：支持模糊匹配，并按距离从近到远排序
 */
vector<Facility> searchFacilitiesByType(vector<Facility> facilities, string type) {
    vector<Facility> result;

    for (auto facility : facilities) {
        if (facility.type.find(type) != string::npos ||
            facility.name.find(type) != string::npos) {
            result.push_back(facility);
        }
    }

    sort(result.begin(), result.end(), [](Facility a, Facility b) {
        return a.distance < b.distance;
    });

    return result;
}

/**
 * 功能：根据菜系筛选美食
 * 示例：川菜、京菜、闽菜等
 */
vector<Food> filterFoodsByCuisine(vector<Food> foods, string cuisine) {
    vector<Food> result;

    for (auto food : foods) {
        if (food.cuisine == cuisine) {
            result.push_back(food);
        }
    }

    return result;
}