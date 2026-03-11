#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <chrono>
#include <sstream>
#include "ProcessingData.h"

using namespace std;

// 全域變數
int CanNum = 0;  // 候選模式數量
int SeqNum = 0;
int minsup = 0;
map<string, vector<vector<int>>> S;
vector<string> sort_item;

// 模式類型
using Pattern = vector<vector<string>>;

// 將 Pattern 轉為字串 key
string patternToString(const Pattern& p) {
    string result = "[";
    for (size_t i = 0; i < p.size(); i++) {
        result += "[";
        for (size_t j = 0; j < p[i].size(); j++) {
            result += "'" + p[i][j] + "'";
            if (j < p[i].size() - 1) result += ", ";
        }
        result += "]";
        if (i < p.size() - 1) result += ", ";
    }
    result += "]";
    return result;
}

// 將 vector<string> 轉為字串 (用於 Hash)
string itemsetToString(const vector<string>& items) {
    string result;
    for (size_t i = 0; i < items.size(); i++) {
        result += items[i];
        if (i < items.size() - 1) result += ",";
    }
    return result;
}

// Matching_I: I-Extension匹配
pair<int, vector<vector<int>>> Matching_I(const vector<vector<int>>& list1, const vector<vector<int>>& list2) {
    int actualSize = min((int)list1.size(), (int)list2.size());
    actualSize = min(actualSize, SeqNum);

    vector<vector<int>> list3(SeqNum);
    int count = 0;

    for (int i = 0; i < actualSize; i++) {
        set<int> s1(list1[i].begin(), list1[i].end());
        set<int> s2(list2[i].begin(), list2[i].end());
        vector<int> intersection;
        set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(intersection));
        list3[i] = intersection;
        count += intersection.size();
    }

    return make_pair(count, list3);
}

// Matching_S: S-Extension匹配
pair<int, vector<vector<int>>> Matching_S(const vector<vector<int>>& list1, const vector<vector<int>>& list2) {
    int actualSize = min((int)list1.size(), (int)list2.size());
    actualSize = min(actualSize, SeqNum);

    vector<vector<int>> list3(SeqNum);
    int count = 0;

    for (int i = 0; i < actualSize; i++) {
        int flag = 0;
        for (size_t j = 0; j < list1[i].size(); j++) {
            if (flag >= (int)list2[i].size()) break;

            for (int k = flag; k < (int)list2[i].size(); k++) {
                if (list2[i][k] > list1[i][j]) {
                    list3[i].push_back(list2[i][k]);
                    count++;
                    flag = k + 1;
                    break;
                }
                if (k == (int)list2[i].size() - 1) {
                    flag = list2[i].size();
                }
            }
        }
    }

    return make_pair(count, list3);
}

// 優化版 Join_I: 使用 Hash Map
void Join_I(vector<Pattern>& FP, vector<Pattern> ExpSet, map<string, vector<vector<int>>>& ItemS) {
    while (!ExpSet.empty()) {
        vector<Pattern> Temp;

        // 建立 prefix 索引: prefix -> 所有具有該 prefix 的 patterns
        unordered_map<string, vector<Pattern>> prefixMap;
        for (const auto& q : ExpSet) {
            if (q.size() == 1 && q[0].size() > 1) {
                vector<string> preQ(q[0].begin(), q[0].end() - 1);
                prefixMap[itemsetToString(preQ)].push_back(q);
            }
        }

        // 對每個 pattern p, 用其 suffix 查找可 join 的 q
        for (const auto& p : ExpSet) {
            if (p.size() == 1 && p[0].size() > 1) {
                vector<string> items = p[0];
                vector<string> sufP(items.begin() + 1, items.end());
                string sufKey = itemsetToString(sufP);

                // 直接查找所有符合的 q
                if (prefixMap.count(sufKey)) {
                    for (const auto& q : prefixMap[sufKey]) {
                        vector<string> newItems = items;
                        newItems.push_back(q[0].back());
                        Pattern pattern = { newItems };
                        CanNum++;

                        Pattern lastItem = { {q[0].back()} };
                        auto [count, positions] = Matching_I(ItemS[patternToString(p)], ItemS[patternToString(lastItem)]);
                        ItemS[patternToString(pattern)] = positions;

                        if (count >= minsup) {
                            FP.push_back(pattern);
                            Temp.push_back(pattern);
                        }
                        else {
                            ItemS.erase(patternToString(pattern));
                        }
                    }
                }
            }
        }
        ExpSet = Temp;
    }
}

// Gen_I: 生成I-Extension
void Gen_I(vector<Pattern>& FP, map<string, vector<vector<int>>>& ItemS) {
    vector<Pattern> Item;
    // 只選擇單項模式
    for (const auto& p : FP) {
        if (p.size() == 1 && p[0].size() == 1) {
            Item.push_back(p);
        }
    }

    vector<Pattern> ExpSet;

    for (size_t i = 0; i < Item.size(); i++) {
        for (size_t j = i + 1; j < Item.size(); j++) {
            string item1 = Item[i][0][0];
            string item2 = Item[j][0][0];
            Pattern p = { {item1, item2} };

            CanNum++;
            auto [count, positions] = Matching_I(ItemS[patternToString(Item[i])], ItemS[patternToString(Item[j])]);
            ItemS[patternToString(p)] = positions;

            if (count >= minsup) {
                FP.push_back(p);
                ExpSet.push_back(p);
            }
            else {
                ItemS.erase(patternToString(p));
            }
        }
    }

    Join_I(FP, ExpSet, ItemS);
}

// Mine_ItemS: 挖掘單項集
void Mine_ItemS(vector<Pattern>& FP, map<string, vector<vector<int>>>& ItemS) {
    for (const auto& i : sort_item) {
        CanNum++;
        int count = 0;
        for (int j = 0; j < SeqNum; j++) {
            count += S[i][j].size();
        }

        if (count >= minsup) {
            Pattern p = { {i} };
            FP.push_back(p);
            ItemS[patternToString(p)] = S[i];
        }
    }

    Gen_I(FP, ItemS);
}

// 優化版 Join_S: 使用 Hash Map
void Join_S(vector<Pattern>& FP, vector<Pattern> ExpSet, map<string, vector<vector<int>>>& ItemS) {
    while (!ExpSet.empty()) {
        vector<Pattern> Temp;

        // 建立 prefix 索引: prefix -> 所有具有該 prefix 的 patterns
        unordered_map<string, vector<Pattern>> prefixMap;
        for (const auto& q : ExpSet) {
            if (q.size() > 1) {
                Pattern preQ(q.begin(), q.end() - 1);
                prefixMap[patternToString(preQ)].push_back(q);
            }
        }

        // 對每個 pattern p, 用其 suffix 查找可 join 的 q
        for (const auto& p : ExpSet) {
            if (p.size() > 1) {
                Pattern sufP(p.begin() + 1, p.end());
                string sufKey = patternToString(sufP);

                // 直接查找所有符合的 q
                if (prefixMap.count(sufKey)) {
                    for (const auto& q : prefixMap[sufKey]) {
                        Pattern pattern = p;
                        pattern.push_back(q.back());
                        CanNum++;

                        Pattern lastItemset = { q.back() };
                        auto [count, positions] = Matching_S(ItemS[patternToString(p)], ItemS[patternToString(lastItemset)]);
                        ItemS[patternToString(pattern)] = positions;

                        if (count >= minsup) {
                            FP.push_back(pattern);
                            Temp.push_back(pattern);
                        }
                        else {
                            ItemS.erase(patternToString(pattern));
                        }
                    }
                }
            }
        }
        ExpSet = Temp;
    }
}

// Mine_Pattern: 挖掘模式
void Mine_Pattern(vector<Pattern>& FP, map<string, vector<vector<int>>>& ItemS) {
    vector<Pattern> ExpSet;
    vector<Pattern> temp;

    // 只選擇單項集或I-extension項集
    for (const auto& p : FP) {
        if (p.size() == 1) {
            temp.push_back(p);
        }
    }

    // 建立 Hash Map 加速查找
    unordered_map<string, Pattern> patternMap;
    for (const auto& p : temp) {
        patternMap[patternToString(p)] = p;
    }

    for (const auto& pre : temp) {
        for (const auto& suf : temp) {
            Pattern pattern = { pre[0], suf[0] };
            CanNum++;

            auto [count, positions] = Matching_S(ItemS[patternToString(pre)], ItemS[patternToString(suf)]);
            ItemS[patternToString(pattern)] = positions;

            if (count >= minsup) {
                FP.push_back(pattern);
                ExpSet.push_back(pattern);
            }
            else {
                ItemS.erase(patternToString(pattern));
            }
        }
    }

    Join_S(FP, ExpSet, ItemS);
}

// Miner: 主挖掘函數
void Miner() {
    vector<Pattern> FP;
    map<string, vector<vector<int>>> ItemS;

    Mine_ItemS(FP, ItemS);
    Mine_Pattern(FP, ItemS);

    cout << "Frequent patterns: [";
    for (size_t i = 0; i < FP.size(); i++) {
        cout << patternToString(FP[i]);
        if (i < FP.size() - 1) cout << ", ";
    }
    cout << "]" << endl;

    cout << "Number of frequent patterns: " << FP.size() << endl;
    cout << "Number of candidate patterns: " << CanNum << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " <data_file> <minsup1> [minsup2] ..." << endl;
        return 1;
    }

    string readFileName = argv[1];

    // 數據處理
    ProcessingData pdata;
    auto [seqNum, dataS, sortItem] = pdata.datap(readFileName);
    SeqNum = seqNum;
    S = dataS;
    sort_item = sortItem;

    // 對每個最小支持度進行挖掘
    for (int i = 2; i < argc; i++) {
        minsup = stoi(argv[i]);
        CanNum = 0;

        cout << "NFP-Miner: " << readFileName << " minsup= " << minsup << " :" << endl;

        auto starttime = chrono::high_resolution_clock::now();
        Miner();
        auto endtime = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::milliseconds>(endtime - starttime);
        cout << "Running time: " << duration.count() << "ms" << endl;
        cout << endl;
    }

    return 0;
}