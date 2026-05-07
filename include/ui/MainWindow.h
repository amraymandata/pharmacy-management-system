#pragma once

#include <QMainWindow>

class QLabel;
class QPushButton;
class QTimer;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void openCashier();
    void openMedicines();
    void openCustomers();
    void openAbout();
    void updateDateTime();

private:
    QPushButton *medicinesButton_;
    QPushButton *customersButton_;
    QPushButton *cashierButton_;
    QLabel *titleLabel_;
    QLabel *dateTimeLabel_;
    QTimer *clockTimer_;
};
