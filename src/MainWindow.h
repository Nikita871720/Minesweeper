#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QVector>
#include <QLabel>
#include <QTimer>
#include <QGridLayout>
#include "Board.h"
#include "Stats.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    /**
     * @brief Конструктор: инициализирует главное окно, доску, статистику и интерфейс
     * @param dataPath Путь для сохранения статистики
     * @param parent Родительский виджет
     */
    explicit MainWindow(const QString &dataPath, QWidget *parent = nullptr);

private slots:
    /**
     * @brief Обрабатывает клик по клетке: раскрывает клетку, проверяет на мину
     */
    void onTileClicked();

    /**
     * @brief Запускает новую игру: сбрасывает доску и интерфейс
     */
    void newGame();

    /**
     * @brief Обновляет таймер: увеличивает счётчик секунд и отображает время
     */
    void updateTimer();

private:
    /**
     * @brief Создаёт пользовательский интерфейс: сетку кнопок и панель статистики
     */
    void buildUi();

    /**
     * @brief Рекурсивно раскрывает соседние клетки, если в текущей нет мин рядом
     * @param r Номер строки
     * @param c Номер столбца
     */
    void floodReveal(int r, int c);

    /**
     * @brief Раскрывает все клетки, показывая мины и числа
     */
    void revealAll();

    /**
     * @brief Проверяет, выиграл ли игрок, и завершает игру при победе
     */
    void checkWin();

    /**
     * @brief Обновляет отображение статистики: мины и время
     */
    void updateStats();

    QWidget *centralWidget_;
    QGridLayout *grid_;
    QVector<QPushButton*> buttons_;
    Board board_;
    Stats stats_;
    QString dataPath_;

    // Статистика и таймер
    QLabel *minesLabel_;
    QLabel *flagsLabel_;
    QLabel *timeLabel_;
    QTimer *timer_;
    int elapsedSeconds_;
};

#endif // MAINWINDOW_H