#include "all.h"

using namespace std;
using namespace advent;

using tinput = vector<vector<int>>;

tinput parse_input(istream&& is) {
    tinput result;

    for (string s; getline(is, s); ) {
        if (s.empty()) { continue; }
        result.emplace_back();
        auto& row = result.back();
        row.reserve(s.size());
        for (char c : s) {
            row.push_back(c == '#');
        }
    }

    return result;
}

tinput parse_input(istream& is) {
    return parse_input(move(is));
}

stringstream test{R"(
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..
)"};

int check_cell(const tinput& data, int64_t y, int64_t x, int64_t cell_size) {
    const int64_t X = data.front().size();
    const int64_t Y = data.size();

    if ((y + cell_size >= Y) || (x + cell_size >= X)) {
        return 0;
    }

    if (!data[y][x + cell_size]) {
        return 0;
    }
    if (!data[y + cell_size][x + cell_size]) {
        return 0;
    }
    if (!data[y + cell_size][x]) {
        return 0;
    }

    return 1;
};

int check_cell_with_rotations(const tinput& data, int64_t y, int64_t x, int64_t cell_size) {
    int result{0};
    const int64_t X = data.front().size();
    const int64_t Y = data.size();


    for (int r=0; r < cell_size; ++r) {
        array<tcoords, 3> candidates{{
            {y + r, x + cell_size - r}, // top right
            {y + cell_size, x + cell_size - 2*r}, // bottom right
            {y + cell_size - r, x - r}, // bottom left
        }};

        if (!all_of(
            candidates.begin(),
            candidates.end(),
            [X, Y, &data](const auto& c) {
                return c.x >= 0 && c.x < X && c.y >= 0 && c.y < Y
                && data[c.y][c.x];
            }
        )) {
            continue;
        };

        ++result;
    }

    return result;
}

int64_t solution1(const tinput& data) {
    int64_t result{0};
    if (data.empty()) { return result; }

    const int64_t X = data.front().size();
    const int64_t Y = data.size();

    for (int y=0; y<Y; ++y) {
    for (int x=0; x<X; ++x) {
        if (data[y][x]) {
            const auto max_cell_size = min(
                X - x - 1,
                Y - y - 1
            );
            if (max_cell_size <= 0) {
                continue;
            }
            for (int i=1; i<= max_cell_size; ++i) {
                if (check_cell(data, y, x, i)) {
                    // cout << y << " " << x << " " << i << endl;
                    ++result;
                }
            }
        }
    }}

    return result;
}

int64_t solution2(const tinput& data) {
    int64_t result{0};
    if (data.empty()) { return result; }

    const int64_t X = data.front().size();
    const int64_t Y = data.size();

    // check_cell_with_rotations(data, 1, 4, 4);
    // return 0;

    for (int y=0; y<Y; ++y) {
    for (int x=0; x<X; ++x) {
        if (data[y][x]) {
            const auto max_cell_size = min(X, Y);
            if (max_cell_size <= 0) {
                continue;
            }
            for (int i=1; i <= max_cell_size; ++i) {
                result += check_cell_with_rotations(data, y, x, i);
            }
        }
    }}

    return result;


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

