#include "all.h"

using namespace std;
using namespace advent;

using tinput = vector<int64_t>;

tinput parse_input(istream&& is) {
    tinput result;

    for (string s; getline(is, s); ) {
        if (s.empty()) { continue; }

        int64_t v;
        char sign;

        if (sscanf(s.data(), "%c%ld", &sign, &v) == 2) {
        } else {
            throw runtime_error("invalid input");
        }

        result.emplace_back(v * (sign == 'L' ? -1 : 1));
    }

    return result;
}

tinput parse_input(istream& is) {
    return parse_input(move(is));
}

stringstream test{R"(L68
L30
R48
L5
R60
L55
L1
L99
R14
L82
)"};

int64_t solution1(const tinput& data) {
    int64_t pos = 50;
    int64_t result{0};

    for (const auto d : data) {
        pos += d;
        pos %= 100;
        if (pos == 0) {
            ++result;
        }
    }

    return result;
}

int64_t solution2(const tinput& data) {
    int64_t pos = 50;
    int64_t result{0};

    for (auto d : data) {
        result += abs(d / 100);
        d += 100 * (d / 100);

        auto newpos = (pos + d) % 100;
        if ((newpos == 0 && d != 0) || (newpos - pos) * sign(d) > 0) {
            ++result;
        }
        pos = newpos;
    }

    return result;
}

int main() {
    const auto& testi = parse_input(test);
    cout << solution2(testi) << endl;

    const auto& cini = parse_input(cin);
    cout << solution2(cini) << endl;
}
