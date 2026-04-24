#ifndef SERVER_H
#define SERVER_H

#include <cstdlib>
#include <iostream>
#include <deque>
#include <utility>

/*
 * You may need to define some global variables for the information of the game map here.
 * Although we don't encourage to use global variables in real cpp projects, you may have to use them because the use of
 * class is not taught yet. However, if you are member of A-class or have learnt the use of cpp class, member functions,
 * etc., you're free to modify this structure.
 */
int rows;         // The count of rows of the game map. You MUST NOT modify its name.
int columns;      // The count of columns of the game map. You MUST NOT modify its name.
int total_mines;  // The count of mines of the game map. You MUST NOT modify its name. You should initialize this
                  // variable in function InitMap. It will be used in the advanced task.
int game_state;  // The state of the game, 0 for continuing, 1 for winning, -1 for losing. You MUST NOT modify its name.

/**
 * @brief The definition of function InitMap()
 *
 * @details This function is designed to read the initial map from stdin. For example, if there is a 3 * 3 map in which
 * mines are located at (0, 1) and (1, 2) (0-based), the stdin would be
 *     3 3
 *     .X.
 *     ...
 *     ..X
 * where X stands for a mine block and . stands for a normal block. After executing this function, your game map
 * would be initialized, with all the blocks unvisited.
 */
// Internal representations
static bool has_mine[35][35];
static bool visited[35][35];
static bool marked[35][35];
static int mine_cnt[35][35];
static int unvisited_safe;  // remaining non-mine cells to visit

static bool in_bounds(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < columns; }

static int count_adj(int r, int c) {
  int cnt = 0;
  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr, nc = c + dc;
      if (in_bounds(nr, nc) && has_mine[nr][nc]) ++cnt;
    }
  }
  return cnt;
}

void InitMap() {
  std::cin >> rows >> columns;
  game_state = 0;
  total_mines = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      has_mine[i][j] = false;
      visited[i][j] = false;
      marked[i][j] = false;
    }
  }
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char ch;
      std::cin >> ch;
      has_mine[i][j] = (ch == 'X');
      if (has_mine[i][j]) ++total_mines;
    }
  }
  // precompute counts
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      mine_cnt[i][j] = count_adj(i, j);
    }
  }
  unvisited_safe = rows * columns - total_mines;
}

/**
 * @brief The definition of function VisitBlock(int, int)
 *
 * @details This function is designed to visit a block in the game map. We take the 3 * 3 game map above as an example.
 * At the beginning, if you call VisitBlock(0, 0), the return value would be 0 (game continues), and the game map would
 * be
 *     1??
 *     ???
 *     ???
 * If you call VisitBlock(0, 1) after that, the return value would be -1 (game ends and the players loses) , and the
 * game map would be
 *     1X?
 *     ???
 *     ???
 * If you call VisitBlock(0, 2), VisitBlock(2, 0), VisitBlock(1, 2) instead, the return value of the last operation
 * would be 1 (game ends and the player wins), and the game map would be
 *     1@1
 *     122
 *     01@
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 *
 * @note You should edit the value of game_state in this function. Precisely, edit it to
 *    0  if the game continues after visit that block, or that block has already been visited before.
 *    1  if the game ends and the player wins.
 *    -1 if the game ends and the player loses.
 *
 * @note For invalid operation, you should not do anything.
 */
static void try_visit(int r, int c) {
  if (!in_bounds(r, c) || visited[r][c] || marked[r][c]) return;
  visited[r][c] = true;
  if (!has_mine[r][c]) {
    --unvisited_safe;
  }
}

void VisitBlock(int r, int c) {
  if (game_state != 0) return;
  if (!in_bounds(r, c) || visited[r][c] || marked[r][c]) {
    game_state = (game_state == 0 ? 0 : game_state);
    return;
  }
  if (has_mine[r][c]) {
    visited[r][c] = true;  // reveal mine
    game_state = -1;
    return;
  }
  // BFS/DFS flood fill for zero-count cells
  std::deque<std::pair<int, int>> dq;
  try_visit(r, c);
  dq.emplace_back(r, c);
  while (!dq.empty()) {
    auto [cr, cc] = dq.front();
    dq.pop_front();
    if (has_mine[cr][cc]) continue;  // safety
    if (mine_cnt[cr][cc] == 0) {
      for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
          if (dr == 0 && dc == 0) continue;
          int nr = cr + dr, nc = cc + dc;
          if (!in_bounds(nr, nc) || marked[nr][nc]) continue;
          if (!visited[nr][nc]) {
            try_visit(nr, nc);
            // Only propagate further if zero or non-mine (we visited already)
            if (!has_mine[nr][nc]) dq.emplace_back(nr, nc);
          }
        }
      }
    }
  }
  if (unvisited_safe == 0) game_state = 1; else game_state = 0;
}

/**
 * @brief The definition of function MarkMine(int, int)
 *
 * @details This function is designed to mark a mine in the game map.
 * If the block being marked is a mine, show it as "@".
 * If the block being marked isn't a mine, END THE GAME immediately. (NOTE: This is not the same rule as the real
 * game) And you don't need to
 *
 * For example, if we use the same map as before, and the current state is:
 *     1?1
 *     ???
 *     ???
 * If you call MarkMine(0, 1), you marked the right mine. Then the resulting game map is:
 *     1@1
 *     ???
 *     ???
 * If you call MarkMine(1, 0), you marked the wrong mine(There's no mine in grid (1, 0)).
 * The game_state would be -1 and game ends immediately. The game map would be:
 *     1?1
 *     X??
 *     ???
 * This is different from the Minesweeper you've played. You should beware of that.
 *
 * @param r The row coordinate (0-based) of the block to be marked.
 * @param c The column coordinate (0-based) of the block to be marked.
 *
 * @note You should edit the value of game_state in this function. Precisely, edit it to
 *    0  if the game continues after visit that block, or that block has already been visited before.
 *    1  if the game ends and the player wins.
 *    -1 if the game ends and the player loses.
 *
 * @note For invalid operation, you should not do anything.
 */
void MarkMine(int r, int c) {
  if (game_state != 0) return;
  if (!in_bounds(r, c) || visited[r][c] || marked[r][c]) {
    game_state = 0;
    return;
  }
  if (has_mine[r][c]) {
    marked[r][c] = true;
    // marking doesn't change visited count
    if (unvisited_safe == 0) game_state = 1; else game_state = 0;
  } else {
    // Wrong mark leads to immediate failure
    game_state = -1;
  }
}

/**
 * @brief The definition of function AutoExplore(int, int)
 *
 * @details This function is designed to auto-visit adjacent blocks of a certain block.
 * See README.md for more information
 *
 * For example, if we use the same map as before, and the current map is:
 *     ?@?
 *     ?2?
 *     ??@
 * Then auto explore is available only for block (1, 1). If you call AutoExplore(1, 1), the resulting map will be:
 *     1@1
 *     122
 *     01@
 * And the game ends (and player wins).
 */
void AutoExplore(int r, int c) {
  if (game_state != 0) return;
  if (!in_bounds(r, c)) return;
  if (!visited[r][c] || has_mine[r][c]) return;  // only on visited non-mine
  int need = mine_cnt[r][c];
  int marked_around = 0;
  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr, nc = c + dc;
      if (in_bounds(nr, nc) && marked[nr][nc]) ++marked_around;
    }
  }
  if (marked_around != need) return;  // no effect
  // Visit all non-mine neighbors
  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr, nc = c + dc;
      if (!in_bounds(nr, nc) || marked[nr][nc] || visited[nr][nc]) continue;
      if (has_mine[nr][nc]) {
        // Visiting a mine due to wrong marks causes failure immediately
        visited[nr][nc] = true;
        game_state = -1;
        return;
      }
      // visit safe neighbor with flood fill behavior
      VisitBlock(nr, nc);
      if (game_state != 0) return;
    }
  }
  if (unvisited_safe == 0) game_state = 1; else game_state = 0;
}

/**
 * @brief The definition of function ExitGame()
 *
 * @details This function is designed to exit the game.
 * It outputs a line according to the result, and a line of two integers, visit_count and marked_mine_count,
 * representing the number of blocks visited and the number of marked mines taken respectively.
 *
 * @note If the player wins, we consider that ALL mines are correctly marked.
 */
void ExitGame() {
  if (game_state == 1) {
    std::cout << "YOU WIN!" << std::endl;
  } else if (game_state == -1) {
    std::cout << "GAME OVER!" << std::endl;
  } else {
    // Should not happen in normal flow
    std::cout << "GAME OVER!" << std::endl;
  }
  int visited_non_mine = 0;
  int marked_mine_count = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (visited[i][j] && !has_mine[i][j]) ++visited_non_mine;
      if (marked[i][j] && has_mine[i][j]) ++marked_mine_count;
    }
  }
  if (game_state == 1) marked_mine_count = total_mines;
  std::cout << visited_non_mine << " " << marked_mine_count << std::endl;
  exit(0);  // Exit the game immediately
}

/**
 * @brief The definition of function PrintMap()
 *
 * @details This function is designed to print the game map to stdout. We take the 3 * 3 game map above as an example.
 * At the beginning, if you call PrintMap(), the stdout would be
 *    ???
 *    ???
 *    ???
 * If you call VisitBlock(2, 0) and PrintMap() after that, the stdout would be
 *    ???
 *    12?
 *    01?
 * If you call VisitBlock(0, 1) and PrintMap() after that, the stdout would be
 *    ?X?
 *    12?
 *    01?
 * If the player visits all blocks without mine and call PrintMap() after that, the stdout would be
 *    1@1
 *    122
 *    01@
 * (You may find the global variable game_state useful when implementing this function.)
 *
 * @note Use std::cout to print the game map, especially when you want to try the advanced task!!!
 */
void PrintMap() {
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      char out = '?';
      if (game_state == 1) {
        // victory: show @ for all mines, numbers for visited non-mines, ? for unvisited non-mines
        if (has_mine[i][j]) out = '@';
        else if (visited[i][j]) out = static_cast<char>('0' + mine_cnt[i][j]);
        else out = '?';
      } else if (game_state == -1) {
        // on failure: rules per README
        if (visited[i][j]) {
          if (has_mine[i][j]) out = 'X';
          else out = static_cast<char>('0' + mine_cnt[i][j]);
        } else if (marked[i][j]) {
          if (has_mine[i][j]) out = '@';
          else out = 'X';  // wrong marking visualization in examples
        } else {
          out = '?';
        }
      } else {
        // ongoing game
        if (visited[i][j]) {
          if (has_mine[i][j]) out = 'X';
          else out = static_cast<char>('0' + mine_cnt[i][j]);
        } else if (marked[i][j]) {
          if (has_mine[i][j]) out = '@';
          else out = 'X';
        } else {
          out = '?';
        }
      }
      std::cout << out;
    }
    std::cout << std::endl;
  }
}

#endif
