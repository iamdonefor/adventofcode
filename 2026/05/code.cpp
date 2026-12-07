#include "all.h"

using namespace std;
using namespace advent;

enum ecommand {
    NONE = 0,
    VALUE,
    MUL,
    DIV,
    REPLACE,
    OCT,
    BKSP,
};

struct tcommand {
    ecommand command = NONE;
    int64_t arg = 0;
    int64_t arg2 = 0;
};

using tinput = vector<tcommand>;
using tcommands = vector<reference_wrapper<const tcommand>>;

template <typename tcontainer>
int64_t run(const tcontainer& commands, int64_t state_ = 0) {
    int64_t state = state_;

    for (const auto& c : commands) {
        // cout << state << " " << command.command << endl;
        const auto& command = c.get();
        switch (command.command) {
            case BKSP: {
                state = state / 10;
                break;
            }
            case VALUE: {
                state = state * 10 + command.arg;
                break;
            }
            case MUL: {
                state = state * command.arg;
                break;
            }
            case DIV: {
                state = state / command.arg;
                break;
            }
            case REPLACE: {
                auto s = to_string(state);
                ranges::replace(s, static_cast<char>(command.arg), static_cast<char>(command.arg2));
                state = stoll(s);
                break;
            }
            case OCT: {
                char buf[32];
                auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), state, 8);
                *ptr = '\0';
                state = atoll(buf);
                break;
            }
            default: {
                throw runtime_error("invalid pcode");
            }
        }
    }

    return state;
}


tinput parse_input(istream&& is) {
    tinput result;

    int64_t x, y;

    for (string s; getline(is, s, ' '); ) {
        erase(s, '\n');
        if (s.empty()) { continue; }

        if (s == "[oct]") {
            result.push_back({OCT,});
            continue;
        }

        if (s == "[bksp]") {
            result.push_back({BKSP,});
            continue;
        }

        if (sscanf(s.data(), "[%ld->%ld]", &x, &y) == 2) {
            result.push_back({REPLACE, x + 0x30, y + 0x30});
            continue;
        }

        if (sscanf(s.data(), "[/%ld]", &x) == 1) {
            result.push_back({DIV, x});
            continue;
        }

        if (sscanf(s.data(), "[*%ld]", &x) == 1) {
            result.push_back({MUL, x});
            continue;
        }

        if (sscanf(s.data(), "[%ld]", &x) == 1) {
            result.push_back({VALUE, x});
            continue;
        }

        throw runtime_error("invalid input: " + s);
    }

    return result;
}

tinput parse_input(istream& is) {
    return parse_input(move(is));
}

stringstream test{R"(
[9] [*9] [/2] [1->9] [oct] [bksp]
)"};

int64_t solution1(const tinput& data) {
    int64_t result{0};

    unordered_set<int64_t> seen;
    seen.insert(0);

    if (data.empty()) { return result; }

    for (int n=1; n<=3; ++n) {
        tcommands commands(n, std::cref(data.front()));
        vector<int64_t> pows;
        for (int i=0; i<n; ++i) {
            pows.push_back(pow(data.size(), i));
        }

        const auto total = pow(data.size(), n);
        for (int i=0; i<total; ++i) {
            for (int j=0; j<n; ++j) {
                const auto command_index = i / pows[j] % data.size();
                commands[j] = cref(data[command_index]);
            }
            seen.insert(run(commands));
        }
    }

    return accumulate(seen.begin(), seen.end(), 0);
}

int64_t solution2(const tinput& data) {
    int64_t result{0};

    unordered_set<int64_t> seen;
    deque<int64_t> q;
    seen.insert(0);
    q.push_back(0);

    if (data.empty()) { return result; }

    while (!q.empty()) {
        cout << "XXX " << seen.size() << endl;

        const auto n = q.size();
        for (int i=0; i<n; ++i) {
            const auto seen_value = q.front();
            q.pop_front();

            for (const auto& command : data) {
                const auto value = run(std::array{cref(command)}, seen_value);
                if (value > 9999) {
                    continue;
                }

                const auto [_, is_new] = seen.insert(value);
                if (is_new) {
                    q.push_back(value);
                }
            }
        }
    }

    return accumulate(seen.begin(), seen.end(), 0);
}

int main() {
    const auto& testi = parse_input(test);
    const auto& cini = parse_input(cin);

    cout << solution1(testi) << endl;
    cout << solution1(cini) << endl;

    cout << solution2(testi) << endl;
    cout << solution2(cini) << endl;
}
