#ifndef RECOMMEND_H
#define RECOMMEND_H

#include <vector>
#include <string>
#include "entity.h"

using namespace std;

/**
 * 功能：获取热度最高的前K个景点
 * 参数：
 *     spots - 景点列表
 *     k     - 推荐数量
 * 返回：
 *     热度最高的K个景点
 */
vector<ScenicSpot> getTopKSpotsByPopularity(vector<ScenicSpot> spots, int k);

/**
 * 功能：获取评分最高的前K个景点
 */
vector<ScenicSpot> getTopKSpotsByScore(vector<ScenicSpot> spots, int k);

/**
 * 功能：获取热度最高的前K个美食
 */
vector<Food> getTopKFoodsByPopularity(vector<Food> foods, int k);

/**
 * 功能：获取评分最高的前K个美食
 */
vector<Food> getTopKFoodsByScore(vector<Food> foods, int k);

/**
 * 功能：获取距离最近的前K个美食
 */
vector<Food> getTopKFoodsByDistance(vector<Food> foods, int k);

/**
 * 功能：根据关键字查询景点
 * 查询范围：
 *     景点名称
 *     景点类别
 */
vector<ScenicSpot> searchSpotsByKeyword(vector<ScenicSpot> spots, string keyword);

/**
 * 功能：根据关键字查询美食
 * 查询范围：
 *     美食名称
 *     菜系名称
 *     店铺名称
 */
vector<Food> searchFoodsByKeyword(vector<Food> foods, string keyword);

/**
 * 功能：根据类别或名称查询服务设施
 * 支持模糊匹配
 * 查询结果按距离升序排列
 */
vector<Facility> searchFacilitiesByType(vector<Facility> facilities, string type);

/**
 * 功能：根据菜系筛选美食
 * 示例：
 *     川菜
 *     京菜
 *     闽菜
 */
vector<Food> filterFoodsByCuisine(vector<Food> foods, string cuisine);

#endif