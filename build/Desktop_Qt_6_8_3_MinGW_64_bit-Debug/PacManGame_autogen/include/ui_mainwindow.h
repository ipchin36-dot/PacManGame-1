/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QPushButton *btnStart;
    QPushButton *btnDifficulty;
    QPushButton *btnCharacter;
    QLabel *label_9;
    QLabel *label_10;
    QLabel *label_11;
    QLabel *label_12;
    QLabel *label_13;
    QLabel *label_14;
    QWidget *page_4;
    QWidget *page_3;
    QLabel *label;
    QPushButton *btnGo;
    QWidget *page_5;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_7;
    QLabel *label_8;
    QPushButton *btnNextToHowToPlay;
    QWidget *page_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        page = new QWidget();
        page->setObjectName("page");
        btnStart = new QPushButton(page);
        btnStart->setObjectName("btnStart");
        btnStart->setGeometry(QRect(230, 320, 321, 51));
        QFont font;
        font.setPointSize(12);
        btnStart->setFont(font);
        btnDifficulty = new QPushButton(page);
        btnDifficulty->setObjectName("btnDifficulty");
        btnDifficulty->setGeometry(QRect(230, 380, 321, 51));
        btnDifficulty->setFont(font);
        btnCharacter = new QPushButton(page);
        btnCharacter->setObjectName("btnCharacter");
        btnCharacter->setGeometry(QRect(230, 440, 321, 51));
        btnCharacter->setFont(font);
        label_9 = new QLabel(page);
        label_9->setObjectName("label_9");
        label_9->setGeometry(QRect(180, 190, 441, 111));
        label_10 = new QLabel(page);
        label_10->setObjectName("label_10");
        label_10->setGeometry(QRect(580, 250, 181, 201));
        label_10->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/pacman2")));
        label_10->setScaledContents(true);
        label_11 = new QLabel(page);
        label_11->setObjectName("label_11");
        label_11->setGeometry(QRect(20, 260, 181, 201));
        label_11->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/pacman3.png")));
        label_11->setScaledContents(true);
        label_12 = new QLabel(page);
        label_12->setObjectName("label_12");
        label_12->setGeometry(QRect(230, 20, 341, 171));
        label_12->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/pacman4.png")));
        label_12->setScaledContents(true);
        label_13 = new QLabel(page);
        label_13->setObjectName("label_13");
        label_13->setGeometry(QRect(30, 60, 161, 151));
        label_13->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/food3.png")));
        label_13->setScaledContents(true);
        label_14 = new QLabel(page);
        label_14->setObjectName("label_14");
        label_14->setGeometry(QRect(620, 60, 141, 151));
        label_14->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/food1.png")));
        label_14->setScaledContents(true);
        stackedWidget->addWidget(page);
        page_4 = new QWidget();
        page_4->setObjectName("page_4");
        QPalette palette;
        QBrush brush(QColor(255, 255, 255, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush1(QColor(240, 240, 240, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush1);
        QBrush brush2(QColor(0, 0, 0, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Window, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush2);
        page_4->setPalette(palette);
        page_4->setStyleSheet(QString::fromUtf8(""));
        stackedWidget->addWidget(page_4);
        page_3 = new QWidget();
        page_3->setObjectName("page_3");
        QPalette palette1;
        palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Active, QPalette::Button, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Light, brush);
        palette1.setBrush(QPalette::Active, QPalette::Midlight, brush);
        QBrush brush3(QColor(127, 127, 127, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Dark, brush3);
        QBrush brush4(QColor(170, 170, 170, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Mid, brush4);
        palette1.setBrush(QPalette::Active, QPalette::Text, brush2);
        palette1.setBrush(QPalette::Active, QPalette::BrightText, brush);
        palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Window, brush2);
        palette1.setBrush(QPalette::Active, QPalette::Shadow, brush2);
        palette1.setBrush(QPalette::Active, QPalette::AlternateBase, brush);
        QBrush brush5(QColor(255, 255, 220, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::ToolTipBase, brush5);
        palette1.setBrush(QPalette::Active, QPalette::ToolTipText, brush2);
        QBrush brush6(QColor(0, 0, 0, 127));
        brush6.setStyle(Qt::SolidPattern);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette1.setBrush(QPalette::Active, QPalette::PlaceholderText, brush6);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette1.setBrush(QPalette::Active, QPalette::Accent, brush);
#endif
        palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Button, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Light, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Midlight, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Dark, brush3);
        palette1.setBrush(QPalette::Inactive, QPalette::Mid, brush4);
        palette1.setBrush(QPalette::Inactive, QPalette::Text, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::BrightText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Window, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::Shadow, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::AlternateBase, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::ToolTipBase, brush5);
        palette1.setBrush(QPalette::Inactive, QPalette::ToolTipText, brush2);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette1.setBrush(QPalette::Inactive, QPalette::PlaceholderText, brush6);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette1.setBrush(QPalette::Inactive, QPalette::Accent, brush);
#endif
        palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush3);
        palette1.setBrush(QPalette::Disabled, QPalette::Button, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Light, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::Midlight, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::Dark, brush3);
        palette1.setBrush(QPalette::Disabled, QPalette::Mid, brush4);
        palette1.setBrush(QPalette::Disabled, QPalette::Text, brush3);
        palette1.setBrush(QPalette::Disabled, QPalette::BrightText, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush3);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Window, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::Shadow, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::AlternateBase, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::ToolTipBase, brush5);
        palette1.setBrush(QPalette::Disabled, QPalette::ToolTipText, brush2);
        QBrush brush7(QColor(127, 127, 127, 127));
        brush7.setStyle(Qt::SolidPattern);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette1.setBrush(QPalette::Disabled, QPalette::PlaceholderText, brush7);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette1.setBrush(QPalette::Disabled, QPalette::Accent, brush);
#endif
        page_3->setPalette(palette1);
        page_3->setAutoFillBackground(false);
        page_3->setStyleSheet(QString::fromUtf8(""));
        label = new QLabel(page_3);
        label->setObjectName("label");
        label->setGeometry(QRect(140, 50, 491, 351));
        label->setStyleSheet(QString::fromUtf8(""));
        btnGo = new QPushButton(page_3);
        btnGo->setObjectName("btnGo");
        btnGo->setGeometry(QRect(90, 430, 591, 51));
        btnGo->setFont(font);
        btnGo->setStyleSheet(QString::fromUtf8("color;white\n"
""));
        stackedWidget->addWidget(page_3);
        btnGo->raise();
        label->raise();
        page_5 = new QWidget();
        page_5->setObjectName("page_5");
        QPalette palette2;
        palette2.setBrush(QPalette::Active, QPalette::WindowText, brush);
        palette2.setBrush(QPalette::Active, QPalette::Button, brush2);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush2);
        palette2.setBrush(QPalette::Active, QPalette::Window, brush2);
        palette2.setBrush(QPalette::Active, QPalette::Shadow, brush2);
        palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Button, brush2);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush2);
        palette2.setBrush(QPalette::Inactive, QPalette::Window, brush2);
        palette2.setBrush(QPalette::Inactive, QPalette::Shadow, brush2);
        palette2.setBrush(QPalette::Disabled, QPalette::Button, brush2);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        palette2.setBrush(QPalette::Disabled, QPalette::Window, brush2);
        palette2.setBrush(QPalette::Disabled, QPalette::Shadow, brush2);
        page_5->setPalette(palette2);
        label_2 = new QLabel(page_5);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(310, 30, 161, 41));
        label_3 = new QLabel(page_5);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(120, 60, 91, 101));
        label_3->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/food1.png")));
        label_3->setScaledContents(true);
        label_4 = new QLabel(page_5);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(100, 60, 611, 151));
        label_5 = new QLabel(page_5);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(110, 190, 111, 111));
        label_5->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/food2.png")));
        label_5->setScaledContents(true);
        label_6 = new QLabel(page_5);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(40, 170, 711, 171));
        label_7 = new QLabel(page_5);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(110, 350, 101, 91));
        label_7->setContextMenuPolicy(Qt::ContextMenuPolicy::CustomContextMenu);
        label_7->setPixmap(QPixmap(QString::fromUtf8(":/new/prefix1/food3.png")));
        label_7->setScaledContents(true);
        label_8 = new QLabel(page_5);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(120, 350, 561, 131));
        btnNextToHowToPlay = new QPushButton(page_5);
        btnNextToHowToPlay->setObjectName("btnNextToHowToPlay");
        btnNextToHowToPlay->setGeometry(QRect(600, 460, 171, 51));
        btnNextToHowToPlay->setFont(font);
        btnNextToHowToPlay->setStyleSheet(QString::fromUtf8("color;white\n"
""));
        stackedWidget->addWidget(page_5);
        label_2->raise();
        label_4->raise();
        label_6->raise();
        label_5->raise();
        label_8->raise();
        label_7->raise();
        btnNextToHowToPlay->raise();
        label_3->raise();
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        page_2->setAutoFillBackground(false);
        page_2->setStyleSheet(QString::fromUtf8("background-color:black"));
        stackedWidget->addWidget(page_2);

        verticalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 24));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnStart->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\346\270\270\346\210\217", nullptr));
        btnDifficulty->setText(QCoreApplication::translate("MainWindow", "\351\232\276\345\272\246\351\200\211\346\213\251", nullptr));
        btnCharacter->setText(QCoreApplication::translate("MainWindow", "\350\247\222\350\211\262\351\200\211\346\213\251", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:20pt; font-weight:700;\">\344\270\215\350\246\201\346\215\211\346\210\221\357\274\201\350\264\252\351\243\237\347\213\227\347\213\227\345\206\262\345\206\262\345\206\262</span></p></body></html>", nullptr));
        label_10->setText(QString());
        label_11->setText(QString());
        label_12->setText(QString());
        label_13->setText(QString());
        label_14->setText(QString());
        label->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:14pt;\">[\346\270\270\346\210\217\350\257\264\346\230\216]</span></p><p align=\"center\"><span style=\" font-size:14pt;\">\347\247\273\345\212\250\357\274\232\344\275\277\347\224\250</span><span style=\" font-size:14pt; font-weight:700;\">\351\224\256\347\233\230W A S D</span><span style=\" font-size:14pt;\">\346\210\226</span><span style=\" font-size:14pt; font-weight:700;\">\346\226\271\345\220\221\351\224\256</span><span style=\" font-size:14pt;\">\346\216\247\345\210\266</span></p><p align=\"center\"><span style=\" font-size:14pt;\">\347\233\256\346\240\207\357\274\232\345\220\203\350\261\206\350\261\206\345\220\203\345\210\260</span><span style=\" font-size:14pt; font-weight:700;\">\347\233\256\346\240\207\346\225\260\351\207\217</span></p><p align=\"center\"><span style=\" font-size:14pt;\">\347\224\237\345\255\230\357\274\232\350\256\260\345\276\227\350\246\201\351\201\277\345\274\200</span><span style=\" font-size:14pt; font-weight:700; co"
                        "lor:#ff0000;\">\347\272\242\350\211\262\345\260\217\351\254\274</span><span style=\" font-size:14pt;\">!!!</span></p><p align=\"center\"><span style=\" font-size:14pt;\">[\345\277\253\346\215\267\351\224\256]</span></p><p align=\"center\"><span style=\" font-size:14pt;\">P\351\224\256\357\274\232\346\232\202\345\201\234/\347\273\247\347\273\255\346\270\270\346\210\217</span></p><p align=\"center\"><span style=\" font-size:14pt;\">Esc\351\224\256\357\274\232\347\273\223\346\235\237\346\270\270\346\210\217</span></p></body></html>", nullptr));
        btnGo->setText(QCoreApplication::translate("MainWindow", "\346\210\221\345\207\206\345\244\207\345\245\275\344\272\206\357\274\214\345\274\200\345\247\213\346\270\270\346\210\217", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:16pt;\">[\351\201\223\345\205\267\350\257\264\346\230\216]<br/></span></p></body></html>", nullptr));
        label_3->setText(QString());
        label_4->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:11pt;\">\343\200\220\346\236\201\351\200\237\345\206\262\345\210\272\343\200\221</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\342\200\242\346\214\201\347\273\255\346\227\266\351\227\264\357\274\232</span><span style=\" font-size:11pt; font-weight:700;\">5\347\247\222</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\342\200\242\346\225\210\346\236\234\357\274\232\347\213\227\347\213\227\347\232\204\347\247\273\345\212\250\351\200\237\345\272\246\347\236\254\351\227\264\346\217\220\345\215\207</span><span style=\" font-size:11pt; font-weight:700;\">\344\270\200\345\200\215</span><span style=\" font-size:11pt;\">\357\274\214\345\217\257\347\224\250\344\272\216\345\277\253\351\200\237\346\224\266\351\233\206\345\276\227\345\210\206\347\202\271\346\210\226\346\221\206\350\204\261\351\254\274\351\255\202\343\200\202</span></p></body></html>", nullptr));
        label_5->setText(QString());
        label_6->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:11pt;\">\343\200\220\346\227\240\346\225\214\346\250\241\345\274\217\343\200\221</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\342\200\242 \346\214\201\347\273\255\346\227\266\351\227\264\357\274\232</span><span style=\" font-size:11pt; font-weight:700;\">7\347\247\222</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\342\200\242 \346\225\210\346\236\234\357\274\232\347\213\227\347\213\227\350\277\233\345\205\245</span><span style=\" font-size:11pt; font-weight:700;\">\346\227\240\346\225\214\347\212\266\346\200\201</span><span style=\" font-size:11pt;\">\343\200\202</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\346\255\244\346\227\266\345\217\257\344\273\245\343\200\214\345\217\215\350\277\207\346\235\245\343\200\215\345\220\203\346\216\211\351\254\274\351\255\202\343\200\202\346\257\217\345\220\203\346\216\211\344\270\200\345\217\252\351\254\274\351\255\202\345\217\257\350\216\267\345\276\227</sp"
                        "an><span style=\" font-size:11pt; font-weight:700;\">8\345\210\206</span><span style=\" font-size:11pt;\">\345\245\226\345\212\261\343\200\202</span></p></body></html>", nullptr));
        label_7->setText(QString());
        label_8->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:11pt;\">\343\200\220\351\254\274\351\255\202\345\206\273\347\273\223\343\200\221</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\342\200\242 \346\214\201\347\273\255\346\227\266\351\227\264\357\274\232</span><span style=\" font-size:11pt; font-weight:700;\">5\347\247\222</span></p><p align=\"center\"><span style=\" font-size:11pt;\">\342\200\242 \346\225\210\346\236\234\357\274\232\345\205\250\345\234\272\346\211\200\346\234\211\347\232\204\351\254\274\351\255\202\345\260\206\345\201\234\346\273\236\345\234\250\345\216\237\344\275\215\357\274\214\345\275\273\345\272\225</span><span style=\" font-size:11pt; font-weight:700;\">\345\244\261\345\216\273\347\247\273\345\212\250\350\203\275\345\212\233</span><span style=\" font-size:11pt;\">\343\200\202</span></p></body></html>", nullptr));
        btnNextToHowToPlay->setText(QCoreApplication::translate("MainWindow", "\347\273\247\347\273\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
