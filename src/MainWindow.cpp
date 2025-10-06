#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QMouseEvent>
// Конструктор: инициализирует главное окно, создаёт доску, статистику и интерфейс, запускает таймер
MainWindow::MainWindow(const QString &dataPath, QWidget *parent)
    : QMainWindow(parent), board_(9, 9, 10), stats_(dataPath.toStdString()), dataPath_(dataPath),
      elapsedSeconds_(0)
{
    centralWidget_ = new QWidget(this);
    setCentralWidget(centralWidget_);
    buildUi();

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, &MainWindow::updateTimer);
    timer_->start(1000); // обновление каждую секунду
}
// Создаёт пользовательский интерфейс: верхнюю панель с кнопкой "Новая игра" и статистикой, а также сетку кнопок для игрового поля
void MainWindow::buildUi()
{
    auto *vbox = new QVBoxLayout(centralWidget_);
    auto *top = new QHBoxLayout();
    auto *newGameBtn = new QPushButton("New game");
    connect(newGameBtn, &QPushButton::clicked, this, &MainWindow::newGame);

    minesLabel_ = new QLabel(QString("Mines: %1").arg(board_.numMines()));
    flagsLabel_ = new QLabel("Flags: 0");
    timeLabel_ = new QLabel("Time: 0");

    top->addWidget(newGameBtn);
    top->addStretch();
    top->addWidget(minesLabel_);
    //top->addWidget(flagsLabel_);
    top->addWidget(timeLabel_);

    vbox->addLayout(top);

    // --- Сетка кнопок ---
    grid_ = new QGridLayout();
    grid_->setSpacing(2);
    buttons_.resize(board_.rows() * board_.cols());
    for (int r = 0; r < board_.rows(); ++r) {
        for (int c = 0; c < board_.cols(); ++c) {
            int idx = r * board_.cols() + c;
            auto *btn = new QPushButton();
            btn->setFixedSize(28, 28);
            btn->setProperty("row", r);
            btn->setProperty("col", c);

            connect(btn, &QPushButton::clicked, this, &MainWindow::onTileClicked);
            btn->setContextMenuPolicy(Qt::CustomContextMenu);
            connect(btn, &QWidget::customContextMenuRequested, [this, btn](const QPoint &) {
                int r = btn->property("row").toInt();
                int c = btn->property("col").toInt();
                if (btn->isEnabled()) {
                    if (btn->text() == "🚩") btn->setText("");
                    else btn->setText("🚩");
                    updateStats();
                }
            });

            buttons_[idx] = btn;
            grid_->addWidget(btn, r, c);
        }
    }
    vbox->addLayout(grid_);
}
// Обрабатывает клик по клетке: раскрывает клетку, проверяет на мину, запускает flood reveal при необходимости
void MainWindow::onTileClicked()
{
    auto *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    int r = btn->property("row").toInt();
    int c = btn->property("col").toInt();

    if (btn->text() == "🚩") return;

    if (board_.isMine(r, c)) {
        btn->setText("💣");
        revealAll();
        stats_.recordGame(false, elapsedSeconds_);
        timer_->stop();
        QMessageBox::information(this, "Game over", "You stepped on a mine!");
        return;
    }

    int neighbors = board_.neighborMines(r, c);
    btn->setText(neighbors > 0 ? QString::number(neighbors) : "");
    btn->setEnabled(false);

    if (neighbors == 0) floodReveal(r, c);

    checkWin();
}
// Рекурсивно раскрывает соседние клетки, если в текущей клетке нет соседних мин
void MainWindow::floodReveal(int r, int c)
{
    std::vector<std::pair<int,int>> stack{{r,c}};
    while(!stack.empty()) {
        auto [cr, cc] = stack.back(); stack.pop_back();
        for (int dr=-1; dr<=1; ++dr) for (int dc=-1; dc<=1; ++dc) {
            int nr = cr + dr, nc = cc + dc;
            if (nr<0 || nc<0 || nr>=board_.rows() || nc>=board_.cols()) continue;
            int idx = nr * board_.cols() + nc;
            auto *nbBtn = buttons_[idx];
            if (!nbBtn->isEnabled() || nbBtn->text() == "🚩" || board_.isMine(nr,nc)) continue;
            int ncount = board_.neighborMines(nr,nc);
            nbBtn->setText(ncount > 0 ? QString::number(ncount) : "");
            nbBtn->setEnabled(false);
            if (ncount == 0) stack.emplace_back(nr,nc);
        }
    }
}
// Раскрывает все клетки на доске, показывая мины и числа соседних мин
void MainWindow::revealAll()
{
    for (int r=0; r<board_.rows(); ++r)
        for (int c=0; c<board_.cols(); ++c) {
            int idx = r * board_.cols() + c;
            auto *b = buttons_[idx];
            if (board_.isMine(r,c)) b->setText("💣");
            else {
                int n = board_.neighborMines(r,c);
                if (n>0) b->setText(QString::number(n));
            }
            b->setEnabled(false);
        }
}
// Запускает новую игру: сбрасывает доску, очищает кнопки и перезапускает таймер
void MainWindow::newGame()
{
    board_.reset();
    for (auto *b : buttons_) {
        b->setEnabled(true);
        b->setText("");
    }
    elapsedSeconds_ = 0;
    updateStats();
    timer_->start();
}
// Проверяет, выиграл ли игрок, и завершает игру при победе
void MainWindow::checkWin()
{
    bool won = true;
    for (int r=0; r<board_.rows(); ++r)
        for (int c=0; c<board_.cols(); ++c) {
            int idx = r*board_.cols() + c;
            if (!board_.isMine(r,c) && buttons_[idx]->isEnabled()) {
                won = false;
                break;
            }
        }

    if (won) {
        revealAll();
        stats_.recordGame(true, elapsedSeconds_);
        timer_->stop();
        QMessageBox::information(this, "Victory!", "You won!");
    }
    updateStats();
}
// Обновляет отображение статистики: количество оставшихся мин и время
void MainWindow::updateStats()
{
    int MinesCount = int(board_.numMines());
    //for (auto *b : buttons_) if (b->text() == "🚩") MinesCount--;
	minesLabel_->setText(QString("Mines: %1").arg(MinesCount));
	timeLabel_->setText(QString("Time: %1").arg(elapsedSeconds_));
}
// Обновляет таймер: увеличивает счётчик секунд и обновляет статистику
void MainWindow::updateTimer()
{
    elapsedSeconds_++;
    updateStats();
}
