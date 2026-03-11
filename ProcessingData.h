#ifndef PROCESSING_DATA_H
#define PROCESSING_DATA_H

#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <regex>

using namespace std;

class ProcessingData {
public:
    ProcessingData() {}
    ~ProcessingData() {}

    // 讀取檔案
    vector<string> readFile(const string& readfilename);

    // 將數組寫入檔案
    void writeFile(const vector<string>& lines_s, const string& filename);

    // 項集去重排序
    pair<vector<string>, vector<string>> itemSorted(const vector<string>& items);

    // 建立數據字典
    map<string, vector<vector<int>>> itemToDict(const vector<string>& sort_items, int len_lines);

    // 替換字符串為項集
    vector<string> replaceSeq(vector<string> lines_s, const vector<string>& sort_item);

    // 分割字符串數組
    pair<vector<string>, vector<vector<string>>> splitArray(string lines);

    // 統計項目
    vector<string> statisticsItems(string lines, vector<string> items);

    // 生成數據字典格式
    void generalSn(const vector<string>& lines_s, map<string, vector<vector<int>>>& S);

    // 主要數據處理函數
    tuple<int, map<string, vector<vector<int>>>, vector<string>> datap(const string& readFileName);

    // 效用處理
    void utilityp(const string& readFileName, map<string, string>& U);

private:
    string trim(const string& str);
    string replaceAll(string str, const string& from, const string& to);
};

#endif // PROCESSING_DATA_H