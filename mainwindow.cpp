#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QPixmap>
#include <QKeyEvent>
#include <QDebug>
#include <QTimer>
#include <QMessageBox>
#include <random>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 初始化遊戲狀態
    currentDifficulty = 0;
    currentLevel = 1;
    totalLevels = 10;
    isPaused = false;
    ghostFrameCount = 0;

    // 確保視窗接收鍵盤輸入
    this->setFocusPolicy(Qt::StrongFocus);

    // 初始化 Timer 但先唔好啟動
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::updateGame);

    // 預設跳去主選單 (Index 0)
    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// --- 繪圖邏輯 (解決重疊問題) ---
void MainWindow::paintEvent(QPaintEvent *event)
{
    if(ui->stackedWidget->currentIndex()!=1){
        return;
    }
    QPainter painter(this);
    int currentIndex = ui->stackedWidget->currentIndex();

    // 只有喺遊戲畫面 (Index 1) 先畫迷宮同角色
    if(currentIndex!=1) {
        QPainter painter(this);
        painter.fillRect(this->rect(), Qt::black);
        return;
    }

    painter.setRenderHint(QPainter::Antialiasing);
    // 1. 填滿黑色背景
    painter.fillRect(this->rect(), Qt::black);
    // 2. 顯示頂部資訊
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPointSize(12);
    font.setBold(true);
    painter.setFont(font);

    QString info = QString("模式：%1 | 關卡：%2 / %3")
                       .arg(currentDifficulty == 0 ? "簡單" : "困難")
                       .arg(currentLevel)
                       .arg(totalLevels);
    QString stats = QString("已收集豆豆：%1 / %2").arg(score).arg(goalScore);

    painter.drawText(30, 40, info);
    painter.drawText(30, 90, stats);

    // 3. 畫迷宮
    int blockSize = 25;
    int offset_y = 140;
    int offset_x = 30;

    for (int r = 0; r < 20; r++) {
        for (int c = 0; c < 20; c++) {
            int x = c * blockSize + offset_x;
            int y = r * blockSize + offset_y;

            if (maze[r][c] == 1) { // 牆壁
                painter.setBrush(Qt::blue);
                painter.drawRoundedRect(x, y, blockSize-2, blockSize-2, 5, 5);
            } else if (maze[r][c] == 0) { // 豆豆
                painter.setBrush(Qt::yellow);
                painter.drawEllipse(x + 10, y + 10, 5, 5);
            }
        }
    }

    // 4. 畫 Pac-Man (修正載入問題)
    // 試試加上 .png 副檔名，如果失敗就畫黃色圓形
    if (pacmanPixmap.load(":/new/prefix1/pacman2"), !pacmanPixmap.isNull()) {
        painter.drawPixmap(pacmanX * blockSize + offset_x,
                           pacmanY * blockSize + offset_y,
                           blockSize, blockSize, pacmanPixmap);
    } else {
        painter.setBrush(Qt::yellow);
        painter.drawEllipse(pacmanX * blockSize + offset_x, pacmanY * blockSize + offset_y, blockSize-2, blockSize-2);
    }

    // 5. 畫鬼 (QList 循環)
    painter.setBrush(Qt::red);
    painter.setPen(Qt::NoPen);
    for(const Ghost &g : std::as_const(ghosts)){
        painter.drawEllipse(g.x * blockSize + offset_x, g.y * blockSize + offset_y, blockSize-2, blockSize-2);
    }

    // 6. 暫停畫面顯示
    if(isPaused){
        painter.setBrush(QColor(0, 0, 0, 180));
        painter.drawRect(this->rect());
        painter.setPen(Qt::yellow);
        QFont pFont = painter.font();
        pFont.setPointSize(30);
        painter.setFont(pFont);
        painter.drawText(this->rect(), Qt::AlignCenter, "PAUSED\n(P 鍵繼續)");
    }
}

// --- 按鈕 Slot ---
void MainWindow::on_btnStart_clicked() {
    ui->btnStart->hide();
    ui->btnDifficulty->hide();
    ui->btnCharacter->hide();
    ui->stackedWidget->setCurrentIndex(1);
    ui->page->show();
    resetGame();
    gameTimer->start(150);
    this->setFocus();
    ui->stackedWidget->setCurrentIndex(2); // 跳去說明頁
    ui->page_3->setStyleSheet("backgroud-color:red;color:white");
    ui->label->setStyleSheet("color:white;");
    ui->page_3->show();
    ui->page_3->raise();
    this->repaint();
    this->update();
    qDebug()<<"Moved to Index 2";
}

void MainWindow::on_btnGo_clicked() {
    // 1. 切換到遊戲頁面
    ui->stackedWidget->setCurrentIndex(1);

    // 2. 🚩 關鍵：確保遊戲頁面本身係顯示緊嘅
    ui->page->show();

    // 3. 隱藏說明頁嘅物件（避免重疊）
    ui->label->hide();
    ui->btnGo->hide();

    // 4. 初始化遊戲數據
    initMaze(currentLevel, currentDifficulty);
    isPaused = false;

    // 5. 強制重繪同攞焦點
    this->repaint();
    this->setFocus();

    gameTimer->start(150);
}



void MainWindow::on_btnDifficulty_clicked() {
    currentDifficulty = (currentDifficulty == 0) ? 1 : 0;
    ui->btnDifficulty->setText(currentDifficulty == 0 ? "難度:簡單" : "難度:困難");
    currentLevel = 1;
}

// --- 遊戲邏輯 ---
void MainWindow::updateGame()
{
    if (ui->stackedWidget->currentIndex() != 1 || isPaused) return;

    // --- Pac-Man 移動 ---
    int nextX = pacmanX, nextY = pacmanY;
    if (pendingDir != 0) {
        int tx = pacmanX, ty = pacmanY;
        if (pendingDir == 1) ty--; else if (pendingDir == 2) ty++;
        else if (pendingDir == 3) tx--; else if (pendingDir == 4) tx++;
        if (tx >= 0 && tx < 20 && ty >= 0 && ty < 20 && maze[ty][tx] != 1) {
            pacmanDir = pendingDir;
            pendingDir = 0;
        }
    }
    if (pacmanDir == 1) nextY--; else if (pacmanDir == 2) nextY++;
    else if (pacmanDir == 3) nextX--; else if (pacmanDir == 4) nextX++;

    if (nextX >= 0 && nextX < 20 && nextY >= 0 && nextY < 20 && maze[nextY][nextX] != 1) {
        pacmanX = nextX; pacmanY = nextY;
        if (maze[pacmanY][pacmanX] == 0) {
            maze[pacmanY][pacmanX] = 2; score++;
        }
    }

    // --- 鬼移動 ---
    ghostFrameCount++;
    // 根據難度調整速度 (困難模式鬼動得更快)
    int speedLimit = (currentDifficulty == 0) ? 4 : 2;
    if (ghostFrameCount % speedLimit == 0) {
        for(int i = 0; i < ghosts.size(); i++) {
            moveIndividualGhost(i);
        }
    }

    // --- 碰撞檢查 ---
    for(const Ghost &g : ghosts){
        if(g.x == pacmanX && g.y == pacmanY){
            gameTimer->stop();
            if(QMessageBox::critical(this, "Game Over", "你被抓住了！重新開始？", QMessageBox::Yes|QMessageBox::No) == QMessageBox::Yes) {
                resetGame();
            } else {
                ui->stackedWidget->setCurrentIndex(0);
            }
            return;
        }
    }

    // --- 通關檢查 ---
    if (score >= goalScore) {
        if (currentLevel < totalLevels) {
            currentLevel++;
            initMaze(currentLevel, currentDifficulty);
        } else {
            gameTimer->stop();
            QMessageBox::information(this, "Win", "全關卡挑戰成功！");
            ui->stackedWidget->setCurrentIndex(0);
        }
    }

    update(); // 觸發繪圖
}
void MainWindow::moveGhosts() {
    int dx[] = {0, 0, -1, 1}; // 0:上, 1:下, 2:左, 3:右
    int dy[] = {-1, 1, 0, 0};

    for (int i = 0; i < 4; i++) { // 假設你有 4 隻鬼
        int bestDir = -1;
        double minDistance = 1e9;

        for (int dir = 0; dir < 4; dir++) {
            int nextX = ghosts[i].x + dx[dir];
            int nextY = ghosts[i].y + dy[dir];

            // --- 🚩 呢度係重點：直接檢查地圖陣列 ---
            // 假設你的地圖陣列叫 maze，1 代表牆壁
            // 注意：要檢查座標有冇超出陣列範圍
            if (nextY < 0 || nextY >= 20 || nextX < 0 || nextX >= 20 || maze[nextY][nextX] == 1) {
                continue;
            }

            // 計算同 Pac-Man 嘅距離
            double dist = qSqrt(qPow(nextX - pacmanX, 2) + qPow(nextY - pacmanY, 2));

            if (dist < minDistance) {
                minDistance = dist;
                bestDir = dir;
            }
        }

        if (bestDir != -1) {
            ghosts[i].x += dx[bestDir];
            ghosts[i].y += dy[bestDir];
        }
    }
    this->update(); // 🚩 記得要 update 先見到佢哋行
}



void MainWindow::initMaze(int level, int difficulty) {
    score = 0;
    goalScore = 20 + (level * 5);
    ghosts.clear();
    pacmanX = 1; pacmanY = 1; pacmanDir = 0;

    // 生成邊框同空地
    for(int r = 0; r < 20; r++)
        for(int c = 0; c < 20; c++)
            maze[r][c] = (r == 0 || r == 19 || c == 0 || c == 19) ? 1 : 2;

    // 隨機牆壁
    for(int i = 0; i < 40 + level*5; i++) {
        int wr = rand() % 18 + 1, wc = rand() % 18 + 1;
        if (wr != 1 || wc != 1) maze[wr][wc] = 1;
    }

    // 生成豆豆
    for(int i = 0; i < goalScore + 10; i++) spawnSeed();

    // 生成鬼 (根據難度)
    int count = (difficulty == 1) ? 2 : 1;
    for (int i = 0; i < count; i++) {
        Ghost g;
        do { g.x = rand()%18+1; g.y = rand()%18+1; }
        while (maze[g.y][g.x] == 1 || (qAbs(g.x-pacmanX)<4));
        ghosts.append(g);
    }
    update();
}

void MainWindow::spawnSeed(){
    int r, c;
    do { r = rand()%18+1; c = rand()%18+1; } while (maze[r][c] != 2);
    maze[r][c] = 0;
}

void MainWindow::moveIndividualGhost(int i)
{
    // 定義四個方向：上、下、左、右
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    // 1. 檢查前方是否是牆
    int nextX = ghosts[i].x + ghosts[i].dirX;
    int nextY = ghosts[i].y + ghosts[i].dirY;
    bool hitWall = (nextX < 0 || nextX >= 20 || nextY < 0 || nextY >= 20 || maze[nextY][nextX] == 1);

    // 2. 獲取所有可行方向（且排除掉頭的方向，除非無路可走）
    QVector<int> validDirs;
    for (int d = 0; d < 4; ++d) {
        int tx = ghosts[i].x + dx[d];
        int ty = ghosts[i].y + dy[d];

        if (tx >= 0 && tx < 20 && ty >= 0 && ty < 20 && maze[ty][tx] != 1) {
            // 防回頭邏輯：除非撞牆，否則不走 180 度回頭路
            if (!hitWall && dx[d] == -ghosts[i].dirX && dy[d] == -ghosts[i].dirY) {
                continue;
            }
            validDirs.push_back(d);
        }
    }

    if (!validDirs.isEmpty()) {
        int chosenDir = -1;

        // 🚩 簡單 AI：如果是第一隻鬼（紅色），有 50% 機率嘗試向 Pac-Man 靠近
        if (i == 0 && (rand() % 100 < 50)) {
            int minDist = 9999;
            for (int dIndex : validDirs) {
                int tx = ghosts[i].x + dx[dIndex];
                int ty = ghosts[i].y + dy[dIndex];
                // 計算到 Pac-Man 的曼哈頓距離
                int dist = abs(tx - pacmanX) + abs(ty - pacmanY);
                if (dist < minDist) {
                    minDist = dist;
                    chosenDir = dIndex;
                }
            }
        }

        // 如果不是聰明模式，或者聰明模式沒選到方向，就隨機選
        if (chosenDir == -1) {
            chosenDir = validDirs[rand() % validDirs.size()];
        }

        ghosts[i].dirX = dx[chosenDir];
        ghosts[i].dirY = dy[chosenDir];
        ghosts[i].x += ghosts[i].dirX;
        ghosts[i].y += ghosts[i].dirY;
    }
}


void MainWindow::keyPressEvent(QKeyEvent *event) {
    // 如果撳咗 ESC 掣
    if (event->key() == Qt::Key_Escape) {
        this->close(); // 🚩 直接關閉整個遊戲視窗
        return;        // 結束 function，唔使再行下面嘅嘢
    }

    // 你原本控制 Pac-Man 行走嘅邏輯 (pendingDir = 1, 2, 3, 4 嗰啲)
    if (event->key() == Qt::Key_W || event->key() == Qt::Key_Up) pendingDir = 1;
    else if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down) pendingDir = 2;
    else if (event->key() == Qt::Key_A || event->key() == Qt::Key_Left) pendingDir = 3;
    else if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right) pendingDir = 4;

    this->update();
}


void MainWindow::resetGame() {
    currentLevel = 1; initMaze(1, currentDifficulty); gameTimer->start(150);
}

void MainWindow::on_btnCharacter_clicked() {}