#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPaintEvent>
#include <QKeyEvent>
#include <QDebug> // 用於調試輸出

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    struct Ghost{
        int x;
        int y;
        int dirX,dirY;
    };

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void on_btnStart_clicked();
    void on_btnDifficulty_clicked();
    void on_btnCharacter_clicked();
    void updateGame();
    void on_btnGo_clicked();
    void on_btnEasy_clicked();
    void on_btnHard_clicked();

    void on_btnNextToHowToPlay_clicked();

private:
    Ui::MainWindow *ui;
    int pacmanX = 1;
    int pacmanY = 1;
    int maze[20][20] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,0,1,1,1,0,1,1,0,1,1,1,0,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,0,1,0,1,1,1,1,1,1,0,1,0,1,1,0,1},
        {1,0,0,0,0,1,0,0,0,1,1,0,0,0,1,0,0,0,0,1},
        {1,1,1,1,0,1,1,1,0,1,1,0,1,1,1,0,1,1,1,1},
        {1,1,1,1,0,1,0,0,0,0,0,0,0,0,1,0,1,1,1,1},
        {1,1,1,1,0,1,0,1,1,2,2,1,1,0,1,0,1,1,1,1},
        {0,0,0,0,0,0,0,1,2,2,2,2,1,0,0,0,0,0,0,0},
        {1,1,1,1,0,1,0,1,1,1,1,1,1,0,1,0,1,1,1,1},
        {1,1,1,1,0,1,0,0,0,0,0,0,0,0,1,0,1,1,1,1},
        {1,1,1,1,0,1,0,1,1,1,1,1,1,0,1,0,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,0,1,1,1,0,1,1,0,1,1,1,0,1,1,0,1},
        {1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
        {1,1,0,1,0,1,0,1,1,1,1,1,1,0,1,0,1,0,1,1},
        {1,0,0,0,0,1,0,0,0,1,1,0,0,0,1,0,0,0,0,1},
        {1,0,1,1,1,1,1,1,0,1,1,0,1,1,1,1,1,1,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    int currentDifficulty=0;//0代表簡單，1代表困難
    int currentLevel =1;//當前正在進行的关卡
    int totalLevels=10;//預設簡單有10关
    //主角移動方向:0:靜止,1:上,2:下,3:左,4:右
    int pacmanDir=0;//現時行進方向
    int pendingDir =0;//玩家撳左,等緊路口轉彎的方向
    QTimer *gameTimer;
    void initMaze(int level,int difficulty);
    int score=0;//目前食了多少豆
    int goalScore=20;
    void spawnSeed();//隨機生成一顆豆的數
    QPixmap pacmanPixmap;
    int ghostX,ghostY;
    int ghostFrameCount=0;
    void moveGhostRandomly();
    void moveGhostTowardsPlayer();
    QList<Ghost> ghosts;
    QPixmap ghostPixmap;
    void moveIndividualGhost(int index);
    void resetGame();
    int curDir;
    bool isPaused=false;
    void moveGhosts();
    int selectedDifficulty=1;
    bool isHardMode;
    int maxLevel;
    void initGame();
    int charIndex=0;
    QString selectedPacmanPath=":/new/prefix1/pacman2";
    bool isInvincible=false;
    int invincibleTimer=0;
    void checkAndSpawnProp();
    struct Prop{
        int x,y;
        int type;
        bool active=false;
    };
    Prop gameProp;
    bool isSpeedUp=false;
    QTimer *speedUpTimer;
    void movePacman();
    bool isGhostFrozen=false;
};
#endif



