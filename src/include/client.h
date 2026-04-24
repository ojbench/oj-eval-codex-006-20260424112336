#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <utility>
#include <vector>
#include <random>

// Simple client state
static std::vector<std::string> view; // what we read from PrintMap
static std::mt19937 rng(123456);

extern int rows;         // The count of rows of the game map.
extern int columns;      // The count of columns of the game map.
extern int total_mines;  // The count of mines of the game map.

// You MUST NOT use any other external variables except for rows, columns and total_mines.

/**
 * @brief The definition of function Execute(int, int, bool)
 *
 * @details This function is designed to take a step when player the client's (or player's) role, and the implementation
 * of it has been finished by TA. (I hope my comments in code would be easy to understand T_T) If you do not understand
 * the contents, please ask TA for help immediately!!!
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 * @param type The type of operation to a certain block.
 * If type == 0, we'll execute VisitBlock(row, column).
 * If type == 1, we'll execute MarkMine(row, column).
 * If type == 2, we'll execute AutoExplore(row, column).
 * You should not call this function with other type values.
 */
void Execute(int r, int c, int type);

/**
 * @brief The definition of function InitGame()
 *
 * @details This function is designed to initialize the game. It should be called at the beginning of the game, which
 * will read the scale of the game map and the first step taken by the server (see README).
 */
void InitGame() {
  // TODO (student): Initialize all your global variables!
  int first_row, first_column;
  std::cin >> first_row >> first_column;
  Execute(first_row, first_column, 0);
}

/**
 * @brief The definition of function ReadMap()
 *
 * @details This function is designed to read the game map from stdin when playing the client's (or player's) role.
 * Since the client (or player) can only get the limited information of the game map, so if there is a 3 * 3 map as
 * above and only the block (2, 0) has been visited, the stdin would be
 *     ???
 *     12?
 *     01?
 */
void ReadMap() {
  view.assign(rows, std::string(columns, '?'));
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch;
      std::cin >> ch;
      view[i][j] = ch;
    }
  }
}

/**
 * @brief The definition of function Decide()
 *
 * @details This function is designed to decide the next step when playing the client's (or player's) role. Open up your
 * mind and make your decision here! Caution: you can only execute once in this function.
 */
void Decide() {
  // Basic logic pass:
  // 1) If a number cell has exactly k unknown neighbors and its value equals k, mark all neighbors.
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (view[i][j] >= '1' && view[i][j] <= '8') {
        int target = view[i][j] - '0';
        int unknown = 0;
        std::vector<std::pair<int,int>> neigh;
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= columns) continue;
            if (view[nr][nc] == '?') { unknown++; neigh.emplace_back(nr, nc); }
            if (view[nr][nc] == '@') { target--; }
          }
        }
        if (unknown > 0 && unknown == target) {
          auto [r, c] = neigh[0];
          Execute(r, c, 1);
          return;
        }
      }
    }
  }
  // 2) If a number cell has target==0 after accounting for @, visit all unknown neighbors (take one).
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (view[i][j] >= '0' && view[i][j] <= '8') {
        int target = view[i][j] - '0';
        std::pair<int,int> cand{-1,-1};
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= columns) continue;
            if (view[nr][nc] == '@') { target--; }
            if (view[nr][nc] == '?') { cand = {nr, nc}; }
          }
        }
        if (target == 0 && cand.first != -1) {
          Execute(cand.first, cand.second, 0);
          return;
        }
      }
    }
  }
  // 3) Try auto-explore on any visited non-mine cell with @ matching its number
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (view[i][j] >= '0' && view[i][j] <= '8') {
        int target = view[i][j] - '0';
        int marked = 0;
        for (int dr = -1; dr <= 1; ++dr) {
          for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = i + dr, nc = j + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= columns) continue;
            if (view[nr][nc] == '@') marked++;
          }
        }
        if (marked == target) {
          Execute(i, j, 2);
          return;
        }
      }
    }
  }
  // 4) Fallback: random unknown cell visit
  std::vector<std::pair<int,int>> unknowns;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (view[i][j] == '?') unknowns.emplace_back(i, j);
    }
  }
  if (!unknowns.empty()) {
    std::uniform_int_distribution<int> dist(0, (int)unknowns.size() - 1);
    auto [r, c] = unknowns[dist(rng)];
    Execute(r, c, 0);
    return;
  }
}

#endif
