#pragma once

#include <string>

/**
 * @brief Статистика - собирает и сохраняет простые игровые показатели
 */
class Stats {
public:
    /**
     * @brief Конструктор: инициализирует статистику с путём для сохранения
     * @param dataPath Путь для сохранения статистики
     */
    explicit Stats(const std::string &dataPath);

    /**
     * @brief Записывает результат игры: увеличивает счётчик игр, фиксирует победу и лучшее время
     * @param win Флаг победы
     * @param durationSeconds Время игры в секундах
     */
    void recordGame(bool win, int durationSeconds);

    /**
     * @brief Возвращает общее количество сыгранных игр
     */
    int gamesPlayed() const noexcept { return gamesPlayed_; }

    /**
     * @brief Возвращает количество побед
     */
    int wins() const noexcept { return wins_; }

    /**
     * @brief Возвращает лучшее время игры (в секундах)
     */
    int bestTime() const noexcept { return bestTime_; }

private:
    /**
     * @brief Загружает статистику из файла
     */
    void load();

    /**
     * @brief Сохраняет статистику в файл
     */
    void save() const;

    std::string path_;
    int gamesPlayed_ = 0;
    int wins_ = 0;
    int bestTime_ = -1; // -1 означает, что не установлено
};