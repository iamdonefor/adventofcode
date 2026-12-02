#include "all.h"

using namespace std;
using namespace advent;

using tinput = vector<int>;

tinput parse_input(istream&& is) {
    tinput result;
    int64_t x;

    for (string s; getline(is, s); ) {
        if (s.empty()) { continue; }
        if (sscanf(s.data(), "%ld", &x) == 1) {
            result.push_back(x);
        } else {
            throw runtime_error("invalid input");
        }
    }

    return result;
}

tinput parse_input(istream& is) {
    return parse_input(move(is));
}

stringstream test{R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)"};

int64_t solution1(const tinput& data) {
    unordered_map<int64_t, int64_t> counter;
    const auto top = 3;

    for (const auto& x : data) {
        ++counter[x];
    }

    vector<pair<int64_t, int64_t>> tmp;
    for (const auto& [k, v] : counter) {
        tmp.push_back(make_pair(k, v));
    }


    partial_sort(tmp.begin(), tmp.begin() + 3, tmp.end(), [](const auto& l, const auto& r) { 
        return l.second > r.second;
    });

    int64_t result = 1;
    for (int i=0; i<top; ++i) {
        result *= tmp[i].first;
    }

    return result;
}

int64_t solution2(const tinput& data) {
    unordered_map<int64_t, int64_t> counter;
    const auto top = 3;

    for (const auto& x : data) {
        ++counter[x];
    }

    vector<pair<int64_t, int64_t>> tmp;
    for (const auto& [k, v] : counter) {
        tmp.push_back(make_pair(k, v));
    }

    partial_sort(tmp.begin(), tmp.begin() + 3, tmp.end(), [](const auto& l, const auto& r) { 
        return l.second < r.second;
    });

    int64_t result = 1;
    for (int i=0; i<top; ++i) {
        result *= tmp[i].first;
    }

    return result;
}


int main() {
    const auto& testi = parse_input(test);
    const auto& cini = parse_input(cin);

    {
        cout << "part1" << endl;
        cout << solution1(testi) << endl;
        cout << solution1(cini) << endl;
    }

    {
        cout << "part2" << endl;
        cout << solution2(testi) << endl;
        cout << solution2(cini) << endl;
    }
}
