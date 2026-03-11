#include "ProcessingData.h"
#include <iostream>

// 輔助函數：去除字串前後空白
string ProcessingData::trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// 輔助函數：替換所有子字串
string ProcessingData::replaceAll(string str, const string& from, const string& to) {
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
    return str;
}

// 讀取檔案
vector<string> ProcessingData::readFile(const string& readfilename) {
    vector<string> lines_s;
    ifstream file(readfilename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << readfilename << endl;
        return lines_s;
    }

    string line;
    while (getline(file, line)) {
        lines_s.push_back(trim(line));
    }
    file.close();
    return lines_s;
}

// 將數組寫入檔案
void ProcessingData::writeFile(const vector<string>& lines_s, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot create file " << filename << endl;
        return;
    }

    for (size_t i = 0; i < lines_s.size(); i++) {
        file << i << "\t" << lines_s[i] << "\n";
    }
    file.close();
}

// 項集去重排序
pair<vector<string>, vector<string>> ProcessingData::itemSorted(const vector<string>& items) {
    vector<string> items_no_repeat;
    for (const auto& item : items) {
        if (find(items_no_repeat.begin(), items_no_repeat.end(), item) == items_no_repeat.end()) {
            items_no_repeat.push_back(item);
        }
    }

    vector<string> sort_items = items_no_repeat;
    sort(sort_items.begin(), sort_items.end());

    return make_pair(sort_items, items_no_repeat);
}

// 建立數據字典
map<string, vector<vector<int>>> ProcessingData::itemToDict(const vector<string>& sort_items, int len_lines) {
    map<string, vector<vector<int>>> S;
    for (const auto& item : sort_items) {
        S[item] = vector<vector<int>>(len_lines);
    }
    return S;
}

// 替換字符串為項集
vector<string> ProcessingData::replaceSeq(vector<string> lines_s, const vector<string>& sort_item) {
    bool flag = true;
    for (size_t i = 0; i < sort_item.size(); i++) {
        for (size_t j = 0; j < lines_s.size(); j++) {
            if (flag) {
                lines_s[j] += " ";
            }

            string pattern = " " + sort_item[i] + " ";
            string replacement = " " + to_string(i) + "* ";
            regex re(pattern);
            lines_s[j] = regex_replace(lines_s[j], re, replacement);
        }
        flag = false;
    }

    for (size_t i = 0; i < lines_s.size(); i++) {
        lines_s[i] = replaceAll(lines_s[i], "*", "");
    }
    return lines_s;
}

// 分割字符串數組
pair<vector<string>, vector<vector<string>>> ProcessingData::splitArray(string lines) {
    lines = replaceAll(lines, "  ", " ");
    lines = trim(lines);

    if (lines.empty()) {
        return make_pair(vector<string>(), vector<vector<string>>());
    }

    vector<string> items_array;
    stringstream ss(lines);
    string item;
    while (ss >> item) {
        items_array.push_back(item);
    }

    if (items_array.empty()) {
        return make_pair(items_array, vector<vector<string>>());
    }

    vector<vector<string>> s_array;
    s_array.push_back(vector<string>());
    int i = 0;

    for (const auto& item : items_array) {
        if (item != "-1") {
            s_array[i].push_back(item);
        }
        else {
            // 只有在不是最後一個元素時才加入新的空陣列
            i++;
            s_array.push_back(vector<string>());
        }
    }

    // 移除最後的空陣列(如果存在)
    while (!s_array.empty() && s_array.back().empty()) {
        s_array.pop_back();
    }

    return make_pair(items_array, s_array);
}

// 統計項目
vector<string> ProcessingData::statisticsItems(string lines, vector<string> items) {
    lines = replaceAll(lines, "  ", " ");
    lines = trim(lines);

    stringstream ss(lines);
    string item;
    while (ss >> item) {
        if (item != "-1" && find(items.begin(), items.end(), item) == items.end()) {
            items.push_back(item);
        }
    }
    return items;
}

// 生成數據字典格式
void ProcessingData::generalSn(const vector<string>& lines_s, map<string, vector<vector<int>>>& S) {
    for (size_t i = 0; i < lines_s.size(); i++) {
        auto [items_array, s_array] = splitArray(lines_s[i]);

        if (items_array.empty()) continue;

        auto [sort_item, items_no_repeat] = itemSorted(items_array);

        for (const auto& item : sort_item) {
            if (item != "-1" && S.find(item) != S.end()) {
                for (size_t k = 0; k < s_array.size(); k++) {
                    if (find(s_array[k].begin(), s_array[k].end(), item) != s_array[k].end()) {
                        if (i < S[item].size()) {
                            S[item][i].push_back(k);
                        }
                    }
                }
            }
        }
    }
}

// 主要數據處理函數
tuple<int, map<string, vector<vector<int>>>, vector<string>> ProcessingData::datap(const string& readFileName) {
    // 讀取檔案
    vector<string> lines_s = readFile(readFileName);

    // 統計項目
    vector<string> items;
    for (const auto& lines : lines_s) {
        items = statisticsItems(lines, items);
    }

    // 排序去重
    auto [sort_item, items_no_repeat] = itemSorted(items);

    // 寫入檔案
    writeFile(sort_item, "sort_item.txt");

    // 建立字典
    map<string, vector<vector<int>>> S = itemToDict(sort_item, lines_s.size());

    // 生成數據字典
    generalSn(lines_s, S);

    return make_tuple(lines_s.size(), S, sort_item);
}

// 效用處理
void ProcessingData::utilityp(const string& readFileName, map<string, string>& U) {
    vector<string> lines_s = readFile(readFileName);
    for (const auto& lines : lines_s) {
        stringstream ss(trim(lines));
        string key, value;
        ss >> key >> value;
        U[key] = value;
    }
}