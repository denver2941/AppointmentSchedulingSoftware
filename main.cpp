#include <iostream>
#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include "MainAppWindow.h"
#include <QScreen>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QMenu>
#include <QAction>

MainAppWindow::MainAppWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Appointment Manager - Dashboard");
    setFixedSize(900, 600);

    setupUI();
}

    void MainAppWindow::setupUI() {
        // Apply dark mode stylesheet
        setStyleSheet(R"(
            QMainWindow {
                background-color: #1e1e1e;
            }
            QWidget {
                background-color: #1e1e1e;
                color: #ffffff;
            }
            QLineEdit {
                background-color: #2d2d2d;
                border: 1px solid #3d3d3d;
                border-radius: 5px;
                padding: 8px;
                color: #ffffff;
            }
            QPushButton {
                background-color: #0d7377;
                color: white;
                border: none;
                border-radius: 5px;
                padding: 8px 15px;
                font-size: 14px;
            }
            QLabel {
                color: #ffffff;
            }
        )");

        centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        // === SIDE DRAWER ===
        sideDrawer = new QWidget(centralWidget);
        sideDrawer->setGeometry(0, 0, 150, 600);
        sideDrawer->setStyleSheet("background-color: #252525; border-right: 1px solid #3d3d3d;");

        logoutBtn = new QPushButton("Logout", sideDrawer);
        logoutBtn->setGeometry(10, 540, 130, 40);
        logoutBtn->setStyleSheet("background-color: #c23b22; "
                                    "color: white; "
                                    "font-family: Roboto;");

        // === SEARCH BAR ===
        QLabel *searchLabel = new QLabel("Search:", centralWidget);
        searchLabel->setGeometry(170, 20, 60, 30);

        searchBar = new QLineEdit(centralWidget);
        searchBar->setGeometry(230, 20, 560, 35);
        searchBar->setPlaceholderText("Search appointments...");

        filterBtn = new QPushButton("", centralWidget);
        filterBtn->setGeometry(805, 20, 35, 35);
        filterBtn->setIcon(QIcon("/home/vversaw/CLionProjects/AppointmentSchedulingSoftware/filtericon.png"));
        filterBtn->setIconSize(QSize(21, 21));
        filterBtn->setStyleSheet("QPushButton {"
                                "background-color: #FFFFFF;"
                                "padding: 5px;"
                                "}"
                                "QPushButton:hover {"
                                "background-color: #D9D9D9;"
                                "}"
                                );

        // Create filter menu
        QMenu *filterMenu = new QMenu(this);

        // Add filter options
        QAction *allAppointments = filterMenu->addAction("All Appointments");
        QAction *todayOnly = filterMenu->addAction("Today");
        QAction *thisWeek = filterMenu->addAction("This Week");
        QAction *thisMonth = filterMenu->addAction("This Month");
        filterMenu->addSeparator();
        QAction *upcoming = filterMenu->addAction("Upcoming");
        QAction *past = filterMenu->addAction("Past");
        filterMenu->addSeparator();
        QAction *confirmed = filterMenu->addAction("Confirmed");
        QAction *pending = filterMenu->addAction("Pending");
        QAction *cancelled = filterMenu->addAction("Cancelled");


        // Connect filter button to show menu
        connect(filterBtn, &QPushButton::clicked, [this, filterMenu]() { // Learn how lambda functions work god damnit you!
            QPoint globalPos = filterBtn->mapToGlobal(QPoint(0, filterBtn->height()));
            filterMenu->exec(globalPos);
        });

        // Connect filter actions
        connect(allAppointments, &QAction::triggered, [this]() {
            contentLabel->setText("Showing all appointments");

        });

        connect(todayOnly, &QAction::triggered, [this]() {
            contentLabel->setText("Showing today's appointments");
            // Add your filtering logic here
        });

        connect(thisWeek, &QAction::triggered, [this]() {
            contentLabel->setText("Showing this week's appointments");
            // Add your filtering logic here
        });

        connect(thisMonth, &QAction::triggered, [this]() {
            contentLabel->setText("Showing this month's appointments");
            // Add your filtering logic here
        });

        connect(upcoming, &QAction::triggered, [this]() {
            contentLabel->setText("Showing upcoming appointments");
            // Add your filtering logic here
        });

        connect(past, &QAction::triggered, [this]() {
            contentLabel->setText("Showing past appointments");
            // Add your filtering logic here
        });

        connect(confirmed, &QAction::triggered, [this]() {
            contentLabel->setText("Showing confirmed appointments");
            // Add your filtering logic here
        });

        connect(pending, &QAction::triggered, [this]() {
            contentLabel->setText("Showing pending appointments");
            // Add your filtering logic here
        });

        connect(cancelled, &QAction::triggered, [this]() {
            contentLabel->setText("Showing cancelled appointments");
            // Add your filtering logic here
        });

        addBtn = new QPushButton("", this);
        addBtn->setGeometry(845, 20, 35, 35);
        addBtn->setIcon(QIcon("/home/vversaw/CLionProjects/AppointmentSchedulingSoftware/Plussymbolpng.png"));
        filterBtn->setIconSize(QSize(21, 21));
        addBtn->setStyleSheet("QPushButton {"
                              "background-color: #00B000; "
                              "padding: 5px;"
                              "}"
                              "QPushButton:hover {"
                              "background-color: #009C00; "
                              "}");

        // === INFORMATION AREA ===
        infoArea = new QWidget(centralWidget);
        infoArea->setGeometry(170, 80, 710, 500);
        infoArea->setStyleSheet(R"(
            background-color: #2d2d2d;
            border: 1px solid #3d3d3d;
            border-radius: 8px;
        )");

        infoLabel = new QLabel("Scheduled Appointments", infoArea);
        infoLabel->setGeometry(20, 20, 670, 40);
        infoLabel->setStyleSheet("font-size: 20px; font-weight: bold;");

        contentLabel = new QLabel("No appointments scheduled.", infoArea);
        contentLabel->setGeometry(20, 80, 670, 30);
        contentLabel->setStyleSheet("color: #aaaaaa;");

        // Connect signals
        connect(logoutBtn, &QPushButton::clicked, this, &MainAppWindow::close);
    }

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    const bool DEBUG_SKIP_LOGIN = true;

    if (DEBUG_SKIP_LOGIN) { // For main app window maintenance
        MainAppWindow *mainWindow = new MainAppWindow();
        mainWindow->show();
    }

    // Login Window declaration, I would make this into a different class, but I have no idea how to right now.
    QMainWindow *loginWindow = new QMainWindow();
    loginWindow->setWindowTitle("Appointment Manager");
    loginWindow->setFixedSize(420, 250);

    // Center window on screen
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int x = (screenGeometry.width() - loginWindow->width()) / 2;
    int y = (screenGeometry.height() - loginWindow->height()) / 2;
    loginWindow->move(x, y);

    QWidget *centralWidget = new QWidget(loginWindow);
    loginWindow->setCentralWidget(centralWidget);

    QLabel *label = new QLabel("Welcome to Appointment Manager", centralWidget);
    label->setGeometry(20, 0, 600, 50);
    label->setStyleSheet("font-size: 24px; color: white;");

    QLabel *emailLabel = new QLabel("Email:", centralWidget);
    emailLabel->setGeometry(50, 80, 100, 30);

    QLineEdit *emailInput = new QLineEdit(centralWidget);
    emailInput->setGeometry(150, 80, 200, 30);

    QLabel *passwordLabel = new QLabel("Password:", centralWidget);
    passwordLabel->setGeometry(50, 120, 100, 30);

    QLineEdit *passwordInput = new QLineEdit(centralWidget);
    passwordInput->setGeometry(150, 120, 200, 30);
    passwordInput->setEchoMode(QLineEdit::Password);

    QPushButton *loginButton = new QPushButton("Login", centralWidget);
    loginButton->setGeometry(150, 170, 200, 40);
    loginButton->setStyleSheet("background-color: green; color: white; font-size: 16px;");


    // Setup database connection (move this outside the lambda)
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("localhost");
    db.setDatabaseName("AppointmentDB");
    db.setUserName("root");
    db.setPassword("D0nsley!Secure");

    if (!db.open()) {
        QMessageBox::critical(loginWindow, "Database Error",
            "Failed to connect to database: " + db.lastError().text());
        return 1;
    }

    // Connect login button
    QObject::connect(loginButton, &QPushButton::clicked, [=]() {
        QString email = emailInput->text();
        QString password = passwordInput->text();

        QSqlQuery query;
        query.prepare("SELECT * FROM doctor WHERE email = :email AND password = :password");
        query.bindValue(":email", email);
        query.bindValue(":password", password);

        if (query.exec() && query.next()) {
            // Create and show the main application window
            MainAppWindow *mainWindow = new MainAppWindow();
            mainWindow->show();
            mainWindow->move(500, 300);
            loginWindow->close();
            QMessageBox::information(mainWindow, "Login Successful", "You are now signed in!");
            loginWindow->close();
        } else {
            QMessageBox::warning(loginWindow, "Login Failed",
                "Invalid email or password!");
        }
    });

    loginWindow->show();

    int result = app.exec();

    db.close();
    return result;
} // Required for Q_OBJECT macro}