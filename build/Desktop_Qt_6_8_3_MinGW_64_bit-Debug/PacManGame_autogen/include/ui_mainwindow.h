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
    QWidget *page_4;
    QWidget *page_3;
    QLabel *label;
    QPushButton *btnGo;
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
        label->setGeometry(QRect(140, 90, 481, 351));
        label->setStyleSheet(QString::fromUtf8(""));
        btnGo = new QPushButton(page_3);
        btnGo->setObjectName("btnGo");
        btnGo->setGeometry(QRect(90, 430, 591, 51));
        btnGo->setStyleSheet(QString::fromUtf8("color;white\n"
""));
        stackedWidget->addWidget(page_3);
        btnGo->raise();
        label->raise();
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

        stackedWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnStart->setText(QCoreApplication::translate("MainWindow", "\351\226\213\345\247\213\351\201\212\346\210\262", nullptr));
        btnDifficulty->setText(QCoreApplication::translate("MainWindow", "\351\233\243\345\272\246\351\201\270\346\223\207", nullptr));
        btnCharacter->setText(QCoreApplication::translate("MainWindow", "\350\247\222\350\211\262\351\201\270\346\223\207", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\"><span style=\" font-size:14pt;\">[\351\201\212\346\210\262\350\252\252\346\230\216]</span></p><p align=\"center\"><span style=\" font-size:14pt;\">\347\247\273\345\213\225\357\274\232\344\275\277\347\224\250</span><span style=\" font-size:14pt; font-weight:700;\">\351\215\265\347\233\244W A\357\274\263D</span><span style=\" font-size:14pt;\"> \346\210\226</span><span style=\" font-size:14pt; font-weight:700;\">\346\226\271\345\220\221\351\215\265</span><span style=\" font-size:14pt;\">\346\216\247\345\210\266</span></p><p align=\"center\"><span style=\" font-size:14pt;\">\347\233\256\346\250\231\357\274\232\345\220\203\350\261\206\350\261\206\345\220\203\345\210\260\347\233\256\346\250\231\346\225\270\351\207\217</span></p><p align=\"center\"><span style=\" font-size:14pt;\">\347\224\237\345\255\230\357\274\232\350\250\230\345\276\227\350\246\201</span><span style=\" font-size:14pt; font-weight:700; color:#aa0000;\">\351\201\277\351\226\213\347\264\205\350\211\262\345\260"
                        "\217\351\254\274</span><span style=\" font-size:14pt;\">!!!</span></p><p align=\"center\"><span style=\" font-size:14pt;\">[\345\277\253\346\215\267\351\215\265]</span></p><p align=\"center\"><span style=\" font-size:14pt;\">P\351\215\265\357\274\232\346\232\253\345\201\234/\347\271\274\347\272\214\351\201\212\346\210\262</span></p><p align=\"center\"><span style=\" font-size:14pt;\">Esc\351\215\265\357\274\232\347\265\220\346\235\237\351\201\212\346\210\262</span></p></body></html>", nullptr));
        btnGo->setText(QCoreApplication::translate("MainWindow", "\346\210\221\346\272\226\345\202\231\345\245\275\344\272\206\357\274\214\351\226\213\345\247\213\351\201\212\346\210\262", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
