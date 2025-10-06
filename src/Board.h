#pragma once
#include <vector>
#include <random>

/**
 * @brief Доска - хранит расположение мин и количество соседних мин
 */
class Board {
public:
    /**
     * @brief Конструктор: инициализирует доску с заданным количеством строк, столбцов и мин
     * @param rows Количество строк
     * @param cols Количество столбцов
     * @param mines Количество мин
     */
    Board(int rows = 9, int cols = 9, int mines = 10);
	/**
     * @brief Возвращает количество строк на доске
     */
    int rows() const noexcept { return rows_; }
	/**
     * @brief Возвращает количество столбцов на доске
     */
    int cols() const noexcept { return cols_; }

    /**
     * @brief Сбрасывает доску: очищает и заново размещает мины случайным образом
     */
    void reset();
	/**
     * @brief Проверяет, есть ли мина в клетке с координатами (r, c)
     */
    bool isMine(int r, int c) const;
	/**
     * @brief Возвращает количество мин в соседних клетках для клетки (r, c)
     */
    int neighborMines(int r, int c) const;
	/**
     * @brief Возвращает общее количество мин на доске
     */
	int numMines() const { return mines_; }
    

private:
    void placeMines();
	/**
     * @brief Размещает мины случайным образом и вычисляет соседние счетчики
     */
    int index(int r, int c) const { return r * cols_ + c; }
    int rows_;
    int cols_;
    int mines_;
    std::vector<bool> mineMap_;
    std::vector<int> neighborCounts_;
    std::mt19937 rng_;
};
