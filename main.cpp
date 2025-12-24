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

int main(int argc, char *argv[]) {
    // Window Setup
    QApplication app(argc, argv);

    // Window declaration
    QMainWindow window;
    window.setWindowTitle("Appointment Manager");
    window.setFixedSize(420, 250);

    // Central Widget
    QWidget *centralWidget = new QWidget(&window);
    window.setCentralWidget(centralWidget);

    // Create a label (text display)
    QLabel *label = new QLabel("Welcome to Appointment Manager", centralWidget);
    label->setGeometry(20, 00, 600, 50);
    label->setStyleSheet("font-size: 24px; color: white;");

    // Username label
    QLabel *emailLabel = new QLabel("Email:", centralWidget);
    emailLabel->setGeometry(50, 80, 100, 30);

    // Username input field
    QLineEdit *emailInput = new QLineEdit(centralWidget);
    emailInput->setGeometry(150, 80, 200, 30);

    // Password label
    QLabel *passwordLabel = new QLabel("Password:", centralWidget);
    passwordLabel->setGeometry(50, 120, 100, 30);

    // Password input field
    QLineEdit *passwordInput = new QLineEdit(centralWidget);
    passwordInput->setGeometry(150, 120, 200, 30);
    passwordInput->setEchoMode(QLineEdit::Password);  // Hides password with dots

    // Login button
    QPushButton *loginButton = new QPushButton("Login", centralWidget);
    loginButton->setGeometry(150, 170, 200, 40);
    loginButton->setStyleSheet("background-color: green; color: white; font-size: 16px;");

    // SQL stuffies

    // Connect login to database check
    QObject::connect(loginButton, &QPushButton::clicked, [&]() {
        QString email = emailInput->text();
        QString password = passwordInput->text();

    // Setup database connection
    QSqlDatabase db = QSqlDatabase::addDatabase("insert_driver_here");
    db.setHostName("insert_hostname_here");
    db.setDatabaseName("insert_databasename_here");
    db.setUserName("insert_username_here");
    db.setPassword("insert_password_here");

    if (!db.open()) {
        QMessageBox::critical(&window, "Database Error",
            "Failed to connect to database: " + db.lastError().text());
        return 1;
    }

    QSqlQuery query;
    query.prepare("SELECT * FROM doctor WHERE email = :email AND password = :password");
    query.bindValue(":email", email);
    query.bindValue(":password", password);

    if (query.exec() && query.next()) {
        QMessageBox::information(&window, "Success",
            "Email and password are correct!");
    } else {
        QMessageBox::warning(&window, "Login Failed",
            "Invalid email or password!");
    }

    db.close();
});

    window.show();

    return app.exec();
}