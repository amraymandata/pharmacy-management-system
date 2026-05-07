#pragma once

#include <QDialog>

#include "ui/AdminService.h"

class QLineEdit;
class QPushButton;
class QTableWidget;

class CustomerWindow : public QDialog
{
    Q_OBJECT

public:
    explicit CustomerWindow(QWidget *parent = nullptr);

private slots:
    void addCustomer();
    void searchCustomerById();
    void searchCustomerByName();
    void loadCustomerForUpdateById();
    void updateCustomerById();
    void updateCustomerByName();
    void deleteCustomerById();
    void deleteCustomerByName();
    void displayAll();
    void displayTop();

private:
    void setupUi();
    Customer buildCustomerFromAddForm(bool &ok) const;
    Customer buildCustomerFromUpdateForm(bool &ok) const;
    void populateSearchTable(const std::vector<Customer> &customers);
    void populateDisplayTable(const std::vector<Customer> &customers);
    void setFormStatus(QLineEdit *field, bool valid) const;

    AdminService service_;

    QLineEdit *addIdEdit_;
    QLineEdit *addNameEdit_;
    QLineEdit *addPhoneEdit_;
    QLineEdit *addAddressEdit_;
    QLineEdit *addBalanceEdit_;
    QPushButton *addButton_;

    QLineEdit *searchIdEdit_;
    QLineEdit *searchNameEdit_;
    QPushButton *searchIdButton_;
    QPushButton *searchNameButton_;
    QTableWidget *searchTable_;

    QLineEdit *updateIdEdit_;
    QPushButton *loadUpdateButton_;
    QLineEdit *updateNameEdit_;
    QLineEdit *updatePhoneEdit_;
    QLineEdit *updateAddressEdit_;
    QLineEdit *updateBalanceEdit_;
    QPushButton *updateByIdButton_;
    QPushButton *updateByNameButton_;

    QLineEdit *deleteIdEdit_;
    QLineEdit *deleteNameEdit_;
    QPushButton *deleteByIdButton_;
    QPushButton *deleteByNameButton_;

    QPushButton *displayAllButton_;
    QPushButton *displayTopButton_;
    QTableWidget *displayTable_;
};
