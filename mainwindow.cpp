#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QPixmap>
#include <QKeyEvent>
#include <QDebug>
#include <QTimer>
#include <QMessageBox>
#include <QtMath>
#include <random>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // --- 1. 遊戲基礎參數初始化 ---
    this->currentDifficulty = 0;
    ui->btnDifficulty->setText("模式：简单");
    currentLevel = 1;
    totalLevels = 10;
    score = 0;
    goalScore = 20;

    // --- 2. 角色與狀態初始化 ---
    pacmanX = 1; pacmanY = 1;
    pacmanDir = 0; pendingDir = 0;
    charIndex = 0;
    selectedPacmanPath = ":/new/prefix1/pacman2"; // 預設角色

    isPaused = false;
    isGhostFrozen = false;
    isInvincible = false;
    gameProp.active = false;
    ghostFrameCount = 0;

    // --- 3. 系統設定 ---
    this->setFocusPolicy(Qt::StrongFocus);
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::updateGame);

    // --- 4. 啟動顯示 ---
    // 強制先顯示主選單 (page)
    ui->stackedWidget->setCurrentWidget(ui->page);
    ui->page_2->setAttribute(Qt::WA_TranslucentBackground);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    // 1. 取得目前頁面 widget
    QWidget *currentWidget = ui->stackedWidget->currentWidget();

    // 2. [核心修正]：全體函式只建立「一個」 QPainter！
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    if (currentWidget == ui->page_2) {
        // [層級修正]：先塗黑整個背景，確保它是最底層
        painter.fillRect(this->rect(), Qt::black);

        // --- 1. 頂部資訊 ---
        painter.setPen(Qt::white);
        QFont font = painter.font();
        font.setPointSize(12);
        font.setBold(true);
        painter.setFont(font);

        QString info = QString("模式：%1 |关卡：%2 / %3")
                           .arg(currentDifficulty == 0 ? "简单" : "困难")
                           .arg(currentLevel)
                           .arg(totalLevels);
        QString stats = QString("积分：%1 / %2").arg(score).arg(goalScore);
        painter.drawText(30, 40, info);
        painter.drawText(30, 90, stats);

        // --- 2. 畫迷宮 ---
        int blockSize = 25;
        int offset_y = 140;
        int offset_x = 30;

        for (int r = 0; r < 20; r++) {
            for (int c = 0; c < 20; c++) {
                int x = c * blockSize + offset_x;
                int y = r * blockSize + offset_y;

                if (maze[r][c] == 1) { // 牆
                    painter.setBrush(Qt::blue);
                    painter.drawRoundedRect(x, y, blockSize-2, blockSize-2, 5, 5);
                } else if (maze[r][c] == 0) { // 豆豆
                    painter.setBrush(Qt::yellow);
                    painter.drawEllipse(x + 10, y + 10, 5, 5);
                }
            }
        }

        // --- 3. 畫隨機道具 ---
        if (gameProp.active) {
            QString path = QString(":/new/prefix1/food%1.png").arg(gameProp.type);
            QPixmap propImg(path);
            if(!propImg.isNull()) {
                painter.drawPixmap(gameProp.x * blockSize + offset_x, gameProp.y * blockSize + offset_y, blockSize, blockSize, propImg);
            } else {
                painter.setBrush(Qt::green);
                painter.drawEllipse(gameProp.x * blockSize + offset_x, gameProp.y * blockSize + offset_y, 20, 20);
            }
        }

        // --- 4. 畫 Pac-Man ---
        if (pacmanPixmap.load(selectedPacmanPath) && !pacmanPixmap.isNull()) {
            painter.drawPixmap(pacmanX * blockSize + offset_x, pacmanY * blockSize + offset_y, blockSize, blockSize, pacmanPixmap);
        } else {
            painter.setBrush(Qt::yellow);
            painter.drawEllipse(pacmanX * blockSize + offset_x, pacmanY * blockSize + offset_y, blockSize-2, blockSize-2);
        }

        // --- 5. 畫鬼魂 ---
        painter.setBrush(Qt::red);
        painter.setPen(Qt::NoPen);
        for(const Ghost &g : std::as_const(ghosts)){
            painter.drawEllipse(g.x * blockSize + offset_x, g.y * blockSize + offset_y, blockSize-2, blockSize-2);
        }

        // --- 6. 暫停畫面 ---
        if(isPaused){
            painter.setBrush(QColor(0, 0, 0, 180));
            painter.drawRect(this->rect());
            painter.setPen(Qt::yellow);
            QFont pFont = painter.font(); pFont.setPointSize(40); pFont.setBold(true);
            painter.setFont(pFont);
            painter.drawText(this->rect(), Qt::AlignCenter, "PAUSED\n(P 键继续)");
        }
        return;
    }

    // 其他頁面（如主選單）執行預設繪圖
    QMainWindow::paintEvent(event);
}




// ==============================================================================
// --- 按鈕 Slot 與頁面切換流程 ---
// ==============================================================================

void MainWindow::on_btnDifficulty_clicked() {
    currentDifficulty = (currentDifficulty == 0) ? 1 : 0;
    ui->btnDifficulty->setText(currentDifficulty == 1 ? "模式：困难" : "模式：简单");
    this->update();
}

void MainWindow::on_btnStart_clicked() {
    // 點擊開始後跳到道具說明頁 (page_5)
    ui->stackedWidget->setCurrentWidget(ui->page_5);
}

void MainWindow::on_btnGo_clicked() {
    //
    ui->stackedWidget->setCurrentWidget(ui->page_2);

    // 隱藏選單
    ui->btnStart->hide();
    ui->btnDifficulty->hide();
    ui->btnCharacter->hide();

    resetGame(); // 初始化地圖並 start timer
    this->setFocus();
}

void MainWindow::on_btnNextToHowToPlay_clicked() {
    // 從道具說明跳到移動操作說明
    ui->stackedWidget->setCurrentWidget(ui->page_3);
}

// ==============================================================================
// --- 核心遊戲運算 (updateGame, initMaze 等保持不變) ---
// ==============================================================================

void MainWindow::updateGame() {
    if (ui->stackedWidget->currentWidget() != ui->page_2 || isPaused) return;

    // Pac-Man 移動邏輯
    int nextX = pacmanX, nextY = pacmanY;
    if (pendingDir != 0) {
        int tx = pacmanX, ty = pacmanY;
        if (pendingDir == 1) ty--; else if (pendingDir == 2) ty++;
        else if (pendingDir == 3) tx--; else if (pendingDir == 4) tx++;
        if (tx >= 0 && tx < 20 && ty >= 0 && ty < 20 && maze[ty][tx] != 1) {
            pacmanDir = pendingDir; pendingDir = 0;
        }
    }
    if (pacmanDir == 1) nextY--; else if (pacmanDir == 2) nextY++;
    else if (pacmanDir == 3) nextX--; else if (pacmanDir == 4) nextX++;

    if (nextX >= 0 && nextX < 20 && nextY >= 0 && nextY < 20 && maze[nextY][nextX] != 1) {
        pacmanX = nextX; pacmanY = nextY;
        if (maze[pacmanY][pacmanX] == 0) { maze[pacmanY][pacmanX] = 2; score++; }
    }

    // 鬼魂移動與碰撞偵測
    ghostFrameCount++;
    int speedLimit = (currentDifficulty == 0) ? 4 : 6;
    if (!isGhostFrozen && (ghostFrameCount % speedLimit == 0)) {
        for(int i = 0; i < ghosts.size(); i++) moveIndividualGhost(i);
    }

    // 碰撞檢查
    for(Ghost &g : ghosts) {
        if(g.x == pacmanX && g.y == pacmanY) {
            if(isInvincible) { g.x = 10; g.y = 10; score += 8; }
            else {
                gameTimer->stop();
                if(QMessageBox::critical(this, "Game Over", "你被抓住了！", QMessageBox::Yes|QMessageBox::No) == QMessageBox::Yes) resetGame();
                else { ui->stackedWidget->setCurrentWidget(ui->page); ui->btnStart->show(); ui->btnDifficulty->show(); ui->btnCharacter->show(); }
                return;
            }
        }
    }

    // 食道具與生成道具
    if (gameProp.active && pacmanX == gameProp.x && pacmanY == gameProp.y) {
        gameProp.active = false;
        if (gameProp.type == 1) { // 加速
            gameTimer->setInterval(70); QTimer::singleShot(5000, this, [this](){ gameTimer->setInterval(150); });
        } else if (gameProp.type == 2) { // 無敵
            isInvincible = true; QTimer::singleShot(7000, this, [this](){ isInvincible = false; });
        } else if (gameProp.type == 3) { // 凍結
            isGhostFrozen = true; QTimer::singleShot(5000, this, [this](){ isGhostFrozen = false; });
        }
    }

    if (score >= goalScore) {
        gameTimer->stop();
        QMessageBox::information(this, "Level Clear", QString("恭喜通过第 %1 关！").arg(currentLevel++));
        initMaze(currentLevel, currentDifficulty);
        gameTimer->start(150);
    }

    if (!gameProp.active) checkAndSpawnProp();
    this->update();
}

void MainWindow::initMaze(int level, int difficulty) {
    score = 0; goalScore = 20 + (level * 5);
    ghosts.clear(); pacmanX = 1; pacmanY = 1; pacmanDir = 0; pendingDir = 0;
    gameProp.active = false; isInvincible = false; isGhostFrozen = false;
    gameTimer->setInterval(150);

    for(int r = 0; r < 20; r++)
        for(int c = 0; c < 20; c++)
            maze[r][c] = (r == 0 || r == 19 || c == 0 || c == 19) ? 1 : 2;

    for(int i = 0; i < 40 + level*5; i++) {
        int wr = rand() % 18 + 1, wc = rand() % 18 + 1;
        if (wr != 1 || wc != 1) maze[wr][wc] = 1;
    }
    for(int i = 0; i < goalScore + 10; i++) spawnSeed();

    int count = (difficulty == 1) ? 2 : 1;
    for (int i = 0; i < count; i++) {
        Ghost g;
        do { g.x = rand()%18+1; g.y = rand()%18+1; } while (maze[g.y][g.x] == 1 || (abs(g.x-pacmanX)<4));
        ghosts.append(g);
    }
}

void MainWindow::spawnSeed() {
    int r, c;
    do { r = rand()%18+1; c = rand()%18+1; } while (maze[r][c] != 2);
    maze[r][c] = 0;
}

void MainWindow::moveIndividualGhost(int i) {
    if (isGhostFrozen) return;
    int gx = ghosts[i].x, gy = ghosts[i].y;
    int nextX = gx, nextY = gy;
    int diffX = pacmanX - gx, diffY = pacmanY - gy;

    if (rand() % 100 < 85) { // 追蹤邏輯
        if (qAbs(diffX) >= qAbs(diffY)) {
            nextX = gx + (diffX > 0 ? 1 : -1);
            if (maze[gy][nextX] == 1) { nextX = gx; nextY = gy + (diffY != 0 ? (diffY > 0 ? 1 : -1) : 0); }
        } else {
            nextY = gy + (diffY > 0 ? 1 : -1);
            if (maze[nextY][gx] == 1) { nextY = gy; nextX = gx + (diffX != 0 ? (diffX > 0 ? 1 : -1) : 0); }
        }
    } else { // 隨機
        int dir = rand() % 4;
        if (dir == 0) nextY--; else if (dir == 1) nextY++;
        else if (dir == 2) nextX--; else if (dir == 3) nextX++;
    }

    if (nextX >= 0 && nextX < 20 && nextY >= 0 && nextY < 20 && maze[nextY][nextX] != 1) {
        ghosts[i].x = nextX; ghosts[i].y = nextY;
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) { this->close(); return; }
    if (event->key() == Qt::Key_P) { isPaused = !isPaused; this->update(); return; }
    if (event->key() == Qt::Key_W || event->key() == Qt::Key_Up) pendingDir = 1;
    else if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down) pendingDir = 2;
    else if (event->key() == Qt::Key_A || event->key() == Qt::Key_Left) pendingDir = 3;
    else if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right) pendingDir = 4;
}

void MainWindow::resetGame() {
    currentLevel = 1;
    initMaze(1, currentDifficulty);
    gameTimer->start(150);
}

void MainWindow::on_btnCharacter_clicked() {
    charIndex = (charIndex + 1) % 3;
    if (charIndex == 0) { selectedPacmanPath = ":/new/prefix1/pacman2"; ui->btnCharacter->setText("角色：德国牧羊犬"); }
    else if (charIndex == 1) { selectedPacmanPath = ":/new/prefix1/pacman3.png"; ui->btnCharacter->setText("角色：小黑狗"); }
    else { selectedPacmanPath = ":/new/prefix1/pacman4.png"; ui->btnCharacter->setText("角色：哈士奇"); }
    this->update();
}

void MainWindow::checkAndSpawnProp() {
    if (gameProp.active) return;
    if (rand() % 20 == 1) {
        int tx = rand() % 18 + 1, ty = rand() % 18 + 1;
        if (maze[ty][tx] != 1) {
            gameProp.x = tx; gameProp.y = ty;
            gameProp.type = (rand() % 3) + 1;
            gameProp.active = true;
            this->update();
        }
    }
}
void MainWindow::on_btnEasy_clicked() {
    this->currentDifficulty = 0; // 0 為簡單
    ui->btnDifficulty->setText("模式：简单");
    // 強制更新畫面
    this->update();
}

// 🚩 修復編譯錯誤：補回 Hard 按鈕的槽函式
void MainWindow::on_btnHard_clicked() {
    this->currentDifficulty = 1; // 1 為困難
    ui->btnDifficulty->setText("模式：困难");
    // 強制更新畫面
    this->update();
}