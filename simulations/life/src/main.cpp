#include <array>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

namespace {
constexpr int width = 40;
constexpr int height = 20;
using Grid = std::array<std::array<bool, width>, height>;

int neighbors(const Grid& grid, int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            const int nx = (x + dx + width) % width;
            const int ny = (y + dy + height) % height;
            count += grid[ny][nx] ? 1 : 0;
        }
    }
    return count;
}

void draw(const Grid& grid, int generation) {
    std::cout << "\x1b[2J\x1b[H"
              << "Conway's Game of Life | generation " << generation << "\n+";
    for (int x = 0; x < width; ++x) std::cout << '-';
    std::cout << "+\n";
    for (const auto& row : grid) {
        std::cout << '|';
        for (bool alive : row) std::cout << (alive ? '#' : ' ');
        std::cout << "|\n";
    }
    std::cout << '+';
    for (int x = 0; x < width; ++x) std::cout << '-';
    std::cout << "+\nCtrl+C to stop.\n" << std::flush;
}
}

int main(int argc, char** argv) {
    int generations = 100;
    if (argc > 1) {
        char* end = nullptr;
        const long parsed = std::strtol(argv[1], &end, 10);
        if (*end != '\0' || parsed < 1 || parsed > 100000) {
            std::cerr << "Usage: life [generations: 1..100000]\n";
            return 2;
        }
        generations = static_cast<int>(parsed);
    }

    Grid current{};
    current[2][3] = true;
    current[3][4] = true;
    current[4][2] = true;
    current[4][3] = true;
    current[4][4] = true;

    for (int generation = 0; generation < generations; ++generation) {
        draw(current, generation);
        Grid next{};
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const int n = neighbors(current, x, y);
                next[y][x] = current[y][x] ? (n == 2 || n == 3) : (n == 3);
            }
        }
        current = next;
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
    }
    draw(current, generations);
    return 0;
}
