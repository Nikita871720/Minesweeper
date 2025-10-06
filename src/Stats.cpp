#include "Stats.h"
#include <fstream>
#include <filesystem>
// Конструктор: инициализирует статистику, указывая путь для сохранения данных
Stats::Stats(const std::string &dataPath)
    : path_(dataPath + "/stats.json")
{
    load();
}
// Загружает статистику (игры, победы, лучшее время) из файла
void Stats::load()
{
    using namespace std::filesystem;
    path p = path_;
    if (!exists(p.parent_path())) {
        create_directories(p.parent_path());
    }
    std::ifstream in(path_);
    if (!in.good()) return;
    in >> gamesPlayed_ >> wins_ >> bestTime_;
}
// Сохраняет статистику (игры, победы, лучшее время) в файл
void Stats::save() const
{
    std::ofstream out(path_, std::ios::trunc);
    if (!out.good()) return;
    out << gamesPlayed_ << " " << wins_ << " " << bestTime_;
}
// Записывает результат игры: увеличивает счётчик игр, фиксирует победу и обновляет лучшее время при необходимости
void Stats::recordGame(bool win, int durationSeconds)
{
    ++gamesPlayed_;
    if (win) ++wins_;
    if (win) {
        if (bestTime_ == -1 || durationSeconds < bestTime_) bestTime_ = durationSeconds;
    }
    save();
}
