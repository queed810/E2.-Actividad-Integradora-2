#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>
#include <sstream>
#include <cctype>
#include <algorithm>

struct Pt { double x; double y; };

inline std::vector<double> parseAllNumbers(const std::string &s) {
    std::vector<double> nums;
    size_t i = 0, n = s.size();
    while (i < n) {
        if (!(std::isdigit((unsigned char)s[i]) || s[i]=='+' || s[i]=='-' || s[i]=='.')) { ++i; continue; }
        size_t j = i;
        if (s[j] == '+' || s[j] == '-') ++j;
        bool hasDigits = false;
        while (j < n && std::isdigit((unsigned char)s[j])) { ++j; hasDigits = true; }
        if (j < n && s[j]=='.') { ++j; while (j < n && std::isdigit((unsigned char)s[j])) { ++j; hasDigits = true; } }
        if (hasDigits && j < n && (s[j]=='e' || s[j]=='E')) {
            size_t k = j+1;
            if(k < n && (s[k]=='+' || s[k]=='-')) ++k;
            bool expDigits = false;
            while(k < n && std::isdigit((unsigned char)s[k])) { ++k; expDigits = true; }
            if(expDigits) j = k;
        }
        std::string token = s.substr(i, j - i);
        try {
            double v = std::stod(token);
            nums.push_back(v);
        } catch(...) { /* ignore */ }
        i = (j>i? j : i+1);
    }
    return nums;
}

inline std::string idxToLabel(int idx) {
    std::string s;
    idx++;
    while(idx>0){
        int m = (idx-1) % 26;
        s.push_back(char('A' + m));
        idx = (idx-1) / 26;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

#endif 
