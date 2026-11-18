#pragma once

#include <SFML/Graphics/Rect.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <random>
#include <vector>

inline constexpr int TILE_SIZE = 32;
inline constexpr int HEIGHT_MAP = 23;
inline constexpr int WIDTH_MAP = 40;
inline constexpr int PLAYER_START_ROW = HEIGHT_MAP - 3;
inline constexpr int PLAYER_START_COLUMN = WIDTH_MAP / 2;

inline std::array<std::array<char, WIDTH_MAP>, HEIGHT_MAP> TileMap{};

inline char tileAt(int row, int column)
{
    if (row < 0 || row >= HEIGHT_MAP || column < 0 || column >= WIDTH_MAP) return '0';
    return TileMap[row][column];
}

inline bool touchesTile(const sf::FloatRect& hitbox, char type)
{
    const int firstRow = static_cast<int>(std::floor(hitbox.top / TILE_SIZE));
    const int lastRow = static_cast<int>(std::ceil((hitbox.top + hitbox.height) / TILE_SIZE)) - 1;
    const int firstColumn = static_cast<int>(std::floor(hitbox.left / TILE_SIZE));
    const int lastColumn = static_cast<int>(std::ceil((hitbox.left + hitbox.width) / TILE_SIZE)) - 1;
    for (int row = firstRow; row <= lastRow; ++row) {
        for (int column = firstColumn; column <= lastColumn; ++column) {
            if (tileAt(row, column) != type) continue;
            // Only the visible center of a mine is dangerous.
            if (type != 'b' || hitbox.intersects(sf::FloatRect(
                column * TILE_SIZE + 8.f, row * TILE_SIZE + 8.f, 16.f, 16.f))) return true;
        }
    }
    return false;
}

inline void RandomMapGenerate(int level)
{
    static std::mt19937 random(std::random_device{}());
    const int exitColumn = std::uniform_int_distribution<int>(1, WIDTH_MAP - 2)(random);
    for (int row = 0; row < HEIGHT_MAP; ++row) {
        for (int column = 0; column < WIDTH_MAP; ++column) {
            const bool border = row == 0 || row == HEIGHT_MAP - 1 || column == 0 || column == WIDTH_MAP - 1;
            TileMap[row][column] = border ? '0' : ' ';
        }
    }
    TileMap[1][exitColumn] = 'e';

    // Reserve a continuous orthogonal route before placing any mines.
    std::array<std::array<bool, WIDTH_MAP>, HEIGHT_MAP> safeRoute{};
    int row = PLAYER_START_ROW;
    int column = PLAYER_START_COLUMN;
    safeRoute[row][column] = true;
    while (row > 1 || column != exitColumn) {
        if (row > 1 && (column == exitColumn || std::bernoulli_distribution{}(random))) {
            --row;
        } else {
            column += column < exitColumn ? 1 : -1;
        }
        safeRoute[row][column] = true;
    }

    struct Cell { int row; int column; };
    std::vector<Cell> candidates;
    // Leave space around the start and exit, as in the original playing field.
    for (int y = 3; y < PLAYER_START_ROW - 1; ++y) {
        for (int x = 1; x < WIDTH_MAP - 1; ++x) {
            if (!safeRoute[y][x]) candidates.push_back({y, x});
        }
    }
    std::shuffle(candidates.begin(), candidates.end(), random);
    const int mineCount = std::min(50 + 5 * (std::clamp(level, 1, 41) - 1),
        static_cast<int>(candidates.size()));
    for (int i = 0; i < mineCount; ++i) {
        TileMap[candidates[i].row][candidates[i].column] = 'b';
    }
}
