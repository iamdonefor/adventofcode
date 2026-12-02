#include "all.h"

using namespace std;
using namespace advent;

using tinput = vector<int>;

const unordered_map<char, int> colors2ints{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};
const int N = colors2ints.size();

tinput parse_input(istream&& is) {
    tinput result;

    for (string s; getline(is, s); ) {
        if (s.empty()) { continue; }

        for (const auto c : s) {
            result.push_back(colors2ints.at(c));
        }
    }

    return result;
}

tinput parse_input(istream& is) {
    return parse_input(move(is));
}

stringstream test{R"(rybryb
)"};

int64_t solution1(const tinput& data) {
    int64_t result{0};
    int current{0};

    for(const auto& next : data) {
        auto step = next - current;
        step = step > 0 ? step : step + N;
        // cout << result << " " << step << " - " << next << " " << current << endl;
        result += step;
        current = next;
    }

    return result;
}

int64_t solution2(const tinput& data) {
    int64_t result{0};
    unordered_map<int, int64_t> counter;

    for (const auto d : data) {
        ++counter[d];
    }

    result = counter[0] * 6;
    int prev = 0;
    for(const int kk : {5, 4, 3, 2, 1}) {
        int k = counter[kk];
        if (!k) {
            continue;
        }
        result += (kk - prev + N) % N;
        result += 6 * (k - 1);

        prev = kk;
    }

    return result;
}

int main() {
    const auto& testi = parse_input(test);
    const auto& cini = parse_input(cin);

    cout << solution1(testi) << endl;
    cout << solution1(cini) << endl;

    cout << solution2(testi) << endl;
    cout << solution2(cini) << endl;
}
