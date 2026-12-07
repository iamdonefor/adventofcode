#include "all.h"
#include <string_view>

using namespace std;
using namespace advent;

using tinput = vector<string>;

tinput parse_input(istream&& is) {
    tinput result;

    for (string s; getline(is, s); ) {
        if (s.empty()) { continue; }
        result.push_back(move(s));
    }

    return result;
}

tinput parse_input(istream& is) {
    return parse_input(move(is));
}

stringstream test{R"(
rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r
)"};

int64_t find_pattern(const string& input) {
    const auto first = input.find_first_not_of('?');
    if (first == string::npos) {
        return 1;
    }
    const auto last = input.find_last_not_of('?');
    const auto s = string_view(input).substr(first, last - first + 1);

    vector<char> reminders(s.size());
    for (int try_length = 1; try_length < s.size(); ++try_length) {
        fill(reminders.begin(), reminders.end(), 0);
        bool ok{true};

        for (int i=0; i<s.size(); ++i) {
            if (s[i] == '?') {
                continue;
            }
            if (reminders[i % try_length] == 0) {
                reminders[i % try_length] = s[i];
                continue;
            }
            if (reminders[i % try_length] != s[i]) {
                ok = false;
                break;
            }
        }

        if (ok) {
            // cout << s << " oked " << try_length << endl;
            return try_length;
        }
    }

    // cout << s << " is " << (s.size() ? s.size() : 1) << endl;
    return s.size() ? s.size() : 1;
}

int64_t solution1(const tinput& data) {
    int64_t result{0};

    for (const auto& s : data) {
        result += find_pattern(s);
    }

    return result;
}

int64_t solution2(const tinput& data) {
    int64_t result{0};

    string barcode;
    for (const auto& s : data) {
        barcode += s;
    }

    return find_pattern(barcode);
}

int main() {
    const auto& testi = parse_input(test);
    const auto& cini = parse_input(cin);

    cout << solution1(testi) << endl;
    cout << solution1(cini) << endl;

    cout << solution2(testi) << endl;
    cout << solution2(cini) << endl;
}
