#include "Board.h"
#include <algorithm>
#include <chrono>
// Конструктор: инициализирует доску с заданным количеством строк, столбцов и мин, размещает мины
Board::Board(int rows, int cols, int mines)
    : rows_(rows), cols_(cols), mines_(mines), mineMap_(rows*cols, false), neighborCounts_(rows*cols, 0)
{
    rng_.seed(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count()));
    placeMines();
}
// Сбрасывает доску: очищает мины и соседние счетчики, затем заново размещает мины
void Board::reset()
{
    std::fill(mineMap_.begin(), mineMap_.end(), false);
    std::fill(neighborCounts_.begin(), neighborCounts_.end(), 0);
    placeMines();
}
// Размещает мины случайным образом на доске и вычисляет количество соседних мин для каждой клетки
void Board::placeMines()
{
    int total = rows_ * cols_;
    std::vector<int> indices(total);
    for (int i = 0; i < total; ++i) indices[i] = i;
    std::shuffle(indices.begin(), indices.end(), rng_);
    for (int i = 0; i < mines_ && i < total; ++i) {
        mineMap_[indices[i]] = true;
    }
	
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (isMine(r,c)) { neighborCounts_[index(r,c)] = -1; continue; }
            int count = 0;
            for (int dr = -1; dr <= 1; ++dr) for (int dc = -1; dc <= 1; ++dc) {
                if (dr==0 && dc==0) continue;
                int nr = r + dr, nc = c + dc;
                if (nr>=0 && nr<rows_ && nc>=0 && nc<cols_ && isMine(nr,nc)) ++count;
            }
            neighborCounts_[index(r,c)] = count;
        }
    }
}
// Проверяет, есть ли мина в клетке с координатами (r, c)
bool Board::isMine(int r, int c) const
{
    return mineMap_[index(r,c)];
}
// Возвращает количество мин в соседних клетках для клетки (r, c)
int Board::neighborMines(int r, int c) const
{
    return neighborCounts_[index(r,c)];
}
