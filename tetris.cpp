#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <atomic>
#include <windows.h>
#include <algorithm>
using namespace std;

atomic<int> gamestate = 1;
vector<vector<int>> matrix = {};
vector<vector<int>> matrix_backup = {};

vector<vector<int>> block = {
    {1, 1, 0}, 
    {1, 1, 0},
    {0, 0, 0}
};
vector<vector<int>> g = {
    {1, 1, 0},
    {1, 0, 0},
    {1, 0, 0}
};
vector<vector<int>> line = {
    {0, 0, 0},
    {1, 1, 1},
    {0, 0, 0}
}; // line[0][2]

vector<vector<vector<int>>*> choices = {&block, &g, &line};
class detail {
    public: 
    vector<vector<int>> to_render;
    vector<vector<int>> coords;
};
vector<detail> active = {};
void _sleep_(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void rotate(detail& p, int rotation) {
    vector<vector<int>> ren = p.to_render;
    vector<vector<int>> buffer = ren;
    vector<vector<int>> new_ren = buffer;
  for (int i = 0; i < rotation; i++) {
        new_ren = {};
    for (int i = 2; i >= 0; i--) {
        vector<int> newline = {};
        for (int j = 0; j < 3; j++) {
            newline.push_back(buffer[j][i]);
        }
        new_ren.push_back(newline);
    }
    buffer = new_ren;
   }
   p.to_render = buffer;

}
void reset() {
    matrix = matrix_backup;
}

void init() {
    for (int j = 0; j < 30; j++) {
        vector<int> line = {};
        for (int i = 0; i < 15; i++) {
            line.push_back(0);
        }
        matrix.push_back(line);
    }
    for (int j = 0; j < 30; j++) {
        vector<int> line = {};
        for (int i = 0; i < 15; i++) {
            line.push_back(0);
        }
        matrix_backup.push_back(line);
    }
}


void render() {
    for (vector<int> i : matrix) {
        for (int j : i) {
            std::cout << j;
        }
        std::cout << '\n';
    }
}
void spawn(detail& p) {
    vector<vector<int>> c;
    p.coords = {};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (p.to_render[i][j] == 1) {
                c.push_back({i, j});
            }
        }
    }
    p.coords = c;
}

int move(detail& p, int dir) {
    for (vector<int> i : p.coords) {
        int x = i[1];
        int y = i[0];
        int next = x + dir;
        if ((next > matrix[0].size() - 1) || (next < 0) || (matrix_backup[y][next] == 1)) { 
            return 0;
        }
    }
    for (vector<int>& i : p.coords) {
        int& x = i[1];
        int& y = i[0];
        
        x+=dir;
    }
    return 1;
}

int gravity(detail& p) {
    
    if ((p.coords[p.coords.size() - 1][0] != matrix.size() - 1)) {
        for (vector<int> i : p.coords) {
        int y = i[0] + 1;
        int x = i[1];
        if (matrix_backup[y][x] == 1) {
            return 0;
        }
    }
    vector<vector<int>>& t = p.coords;
    for (vector<int>& i : t) {
        i[0]++;
    }
    return 1;
}   else {
    return 0;
}
}

void render_detail(detail p) {
    for (vector<int> t : p.coords) {
        int y = t[0];
        int x = t[1];

        matrix[y][x] = 1;
    }
}
void return_cursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(hOut, {0, 0});
}
void write_to(detail p) {
    for (vector<int> i : p.coords) {
        int y = i[0];
        int x = i[1];

        matrix_backup[y][x] = 1;
    }
}
detail detail1;
void listener() {
   while (gamestate == 1) {
    if ((GetAsyncKeyState('D') & 0x8000)) {
        move(detail1, 1);
        _sleep_(200);
    }
    if ((GetAsyncKeyState('A') & 0x8000)) {
        move(detail1, -1);
        _sleep_(200);
    }
}
}
void destr() {
    while (gamestate == 1) {
    vector<int> compare;
    for (int i = 0; i < matrix[0].size(); i++) {
    compare.push_back(1);
    }
    for (int i = 0; i < matrix.size(); i++) {
        if (matrix_backup[i] == compare) {
            matrix_backup.erase(matrix_backup.begin() + i);
            matrix_backup.insert(matrix_backup.begin(), {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0});
        }
    }
    _sleep_(80);
}
}
void game() {
    thread key_input(listener);
    thread anim(destr);
    detail1.to_render = line;
    spawn(detail1);

    while (gamestate == 1) {
        return_cursor();
        reset();
        int success = gravity(detail1);
        if (success == 1) {
        render_detail(detail1);
        render();
        _sleep_(150);
        } else {
            write_to(detail1);
            int rotatio = rand() % 5;
            int choice = rand() % 3;
            detail1.to_render = *choices[choice];
            rotate(detail1, rotatio);
            spawn(detail1);
            render_detail(detail1);
            render();
        }
    }
    key_input.join();
    anim.join();
}

int main() {
    init();
    game();

    
    return 0;
}
