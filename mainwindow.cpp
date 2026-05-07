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
    this->currentDifficulty=0;
    ui->btnDifficulty->setText("模式：簡單");

    // 1. 初始化遊戲狀態
    currentDifficulty = 0;
    currentLevel = 1;
    totalLevels = 10;
    isPaused = false;
    ghostFrameCount = 0;

    // 2. 視窗設定
    this->setFocusPolicy(Qt::StrongFocus);

    // 3. 初始化 Timer
    gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::updateGame);

    // 4. 預設顯示主頁 (Index 0)
    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// --- 繪圖邏輯 (解決黑屏同重疊) ---
void MainWindow::paintEvent(QPaintEvent *event)
{
    // 只有喺 Index 1 (遊戲地圖頁) 先執行繪圖
    if(ui->stackedWidget->currentIndex() != 1) {
        QMainWindow::paintEvent(event);
        return;
    }
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 1. 背景
    painter.fillRect(this->rect(), Qt::black);

    // 2. 頂部資訊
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

            if (maze[r][c] == 1) { // 牆
                painter.setBrush(Qt::blue);
                painter.drawRoundedRect(x, y, blockSize-2, blockSize-2, 5, 5);
            } else if (maze[r][c] == 0) { // 豆豆
                painter.setBrush(Qt::yellow);
                painter.drawEllipse(x + 10, y + 10, 5, 5);
            }
        }
    }

    // 4. 畫 Pac-Man
    if (pacmanPixmap.load(selectedPacmanPath) && !pacmanPixmap.isNull()) {
        painter.drawPixmap(pacmanX * blockSize + offset_x,
                           pacmanY * blockSize + offset_y,
                           blockSize, blockSize, pacmanPixmap);
    } else {
        painter.setBrush(Qt::yellow);
        painter.drawEllipse(pacmanX * blockSize + offset_x, pacmanY * blockSize + offset_y, blockSize-2, blockSize-2);
    }

    // 5. 畫鬼
    painter.setBrush(Qt::red);
    painter.setPen(Qt::NoPen);
    for(const Ghost &g : std::as_const(ghosts)){
        painter.drawEllipse(g.x * blockSize + offset_x, g.y * blockSize + offset_y, blockSize-2, blockSize-2);
    }

    // 6. 暫停畫面
    // 6. 暫停畫面 (喺 paintEvent 最尾)
    // 6. 暫停畫面
    if(isPaused){
        painter.setBrush(QColor(0, 0, 0, 180)); // 半透明黑
        painter.setPen(Qt::NoPen);
        painter.drawRect(this->rect());

        painter.setPen(Qt::yellow); // 字體要鮮色，例如黃色
        QFont pauseFont = painter.font();
        pauseFont.setPointSize(40); // 字要夠大
        pauseFont.setBold(true);
        painter.setFont(pauseFont);

        // 用 AlignCenter 確保佢喺正中間彈出嚟
        painter.drawText(this->rect(), Qt::AlignCenter, "PAUSED\n(P 鍵繼續)");
    }


}

// --- 按鈕跳轉邏輯 (修正後) ---

// 1. 撳「難度選擇」-> 去 page_4 (Index 3)
void MainWindow::on_btnDifficulty_clicked() {
    if(this->currentDifficulty==0){
        this->currentDifficulty=1;
        ui->btnDifficulty->setText("模式：困難");
    }else{
        this->currentDifficulty=0;
        ui->btnDifficulty->setText("模式：簡單");
    }
    ui->stackedWidget->setCurrentIndex(0);
    this->update();
}

// 2. 撳「簡單/困難」-> 返主頁 (Index 0)
void MainWindow::on_btnEasy_clicked() {
    this->currentDifficulty = 0;
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_btnHard_clicked() {
    this->currentDifficulty = 1;
    ui->stackedWidget->setCurrentIndex(0);
}

// 3. 撳「開始遊戲」-> 去說明頁 (Index 2)
void MainWindow::on_btnStart_clicked() {
    ui->stackedWidget->setCurrentIndex(2);
    ui->label->setStyleSheet("color:white;");
    //ui->page_3->setStyleSheet("background-color:black;"); // 確保背景係黑色
}

// 4. 撳「我準備好了」-> 正式入遊戲頁 (Index 1)
void MainWindow::on_btnGo_clicked() {
    ui->stackedWidget->setCurrentIndex(1);

    // 隱藏主選單物件
    ui->btnStart->hide();
    ui->btnDifficulty->hide();
    ui->btnCharacter->hide();
    resetGame(); // 初始化地圖同 Timer
    this->setFocus();
}

// --- 遊戲邏輯 ---

void MainWindow::updateGame() {
    if (ui->stackedWidget->currentIndex() != 1 || isPaused) return;

    // Pac-Man 移動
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

    // 鬼移動
    ghostFrameCount++;
    int speedLimit = (currentDifficulty == 0) ? 4 : 2;
    if (ghostFrameCount % speedLimit == 0) {
        for(int i = 0; i < ghosts.size(); i++) {
            moveIndividualGhost(i);
        }
    }


    // 碰撞檢查
    for(const Ghost &g : ghosts){
        if(g.x == pacmanX && g.y == pacmanY){
            gameTimer->stop();
            if(QMessageBox::critical(this, "Game Over", "你被抓住了！重新開始？", QMessageBox::Yes|QMessageBox::No) == QMessageBox::Yes) {
                resetGame();
            } else {
                ui->btnStart->show(); // 顯示返啲掣
                ui->btnDifficulty->show();
                ui->stackedWidget->setCurrentIndex(0);
            }
            return;
        }
    }

    // 通關檢查
    if (score >= goalScore) {
        if (currentLevel < totalLevels) {
            currentLevel++;
            initMaze(currentLevel, currentDifficulty);
        } else {
            gameTimer->stop();
            QMessageBox::information(this, "Win", "全關卡挑戰成功！");
            ui->btnStart->show();
            ui->stackedWidget->setCurrentIndex(0);
        }
    }
    update();
}

void MainWindow::initMaze(int level, int difficulty) {
    score = 0;
    goalScore = 20 + (level * 5);
    ghosts.clear();
    pacmanX = 1; pacmanY = 1; pacmanDir = 0;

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
        do { g.x = rand()%18+1; g.y = rand()%18+1; }
        while (maze[g.y][g.x] == 1 || (abs(g.x-pacmanX)<4));
        ghosts.append(g);
    }
}

void MainWindow::spawnSeed(){
    int r, c;
    do { r = rand()%18+1; c = rand()%18+1; } while (maze[r][c] != 2);
    maze[r][c] = 0;
}

void MainWindow::moveIndividualGhost(int i) {
    int dx[] = {0, 0, -1, 1}; // 上, 下, 左, 右
    int dy[] = {-1, 1, 0, 0};

    // 1. 決定追蹤機率 (簡單模式: 40% 追蹤 / 困難模式: 85% 追蹤)
    int chaseThreshold = (currentDifficulty == 0) ? 40 : 85;
    bool shouldChase = (rand() % 100 < chaseThreshold);

    QVector<int> validDirs;
    int bestDir = -1;
    double minDistance = 999.0;

    for (int d = 0; d < 4; ++d) {
        int tx = ghosts[i].x + dx[d];
        int ty = ghosts[i].y + dy[d];

        // 檢查係咪牆
        if (tx >= 0 && tx < 20 && ty >= 0 && ty < 20 && maze[ty][tx] != 1) {
            validDirs.push_back(d);

            // 2. 計算呢個位同 Pac-Man 嘅距離 (勾股定理)
            double dist = qSqrt(qPow(tx - pacmanX, 2) + qPow(ty - pacmanY, 2));
            if (dist < minDistance) {
                minDistance = dist;
                bestDir = d;
            }
        }
    }

    if (!validDirs.isEmpty()) {
        int chosenDir;
        if (shouldChase && bestDir != -1) {
            // 追蹤：行去最短距離嗰個位
            chosenDir = bestDir;
        } else {
            // 隨機：喺可以行嘅方向入面亂揀
            chosenDir = validDirs[rand() % validDirs.size()];
        }

        ghosts[i].x += dx[chosenDir];
        ghosts[i].y += dy[chosenDir];
    }
}


void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        this->close();
        return;
    }
    if (event->key() == Qt::Key_P) {
        isPaused = !isPaused;
        this->update();
        return;
    }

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
    charIndex = (charIndex + 1) % 3; // 喺 0, 1, 2 之間循環

    if (charIndex == 0) {
        selectedPacmanPath = ":/new/prefix1/pacman2";
        ui->btnCharacter->setText("角色：德國牧羊犬");
    } else if (charIndex == 1) {
        selectedPacmanPath = ":/new/prefix1/pacman3.png";
        ui->btnCharacter->setText("角色：小黑狗");
    } else {
        selectedPacmanPath = ":/new/prefix1/pacman4.png";
        ui->btnCharacter->setText("角色：哈士奇");
    }

    this->update(); // 確保畫面更新
}

