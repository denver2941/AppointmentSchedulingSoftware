#ifndef MAINAPPWINDOW_H
#define MAINAPPWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>


class MainAppWindow : public QMainWindow {
    Q_OBJECT
    private:
        // UI elements as member variables
        QWidget *centralWidget;
        QWidget *sideDrawer;
        QWidget *infoArea;
        QLineEdit *searchBar;
        QPushButton *filterBtn;
        QPushButton *appointmentsBtn;
        QPushButton *logoutBtn;
        QLabel *drawerTitle;
        QLabel *infoLabel;
        QLabel *contentLabel;

public:
    MainAppWindow(QWidget *parent = nullptr);
    void setupUI();
};

#endif