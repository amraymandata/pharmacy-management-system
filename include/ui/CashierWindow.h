#pragma once

#include <QDialog>

#include "ui/CashierService.h"

class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;

class CashierWindow : public QDialog
{
    Q_OBJECT

public:
    explicit CashierWindow(QWidget *parent = nullptr);

private slots:
    void searchMedicine();
    void addSelectedMedicine();
    void removeSelectedCartItem();
    void clearCart();
    void findCustomer();
    void checkout();

private:
    struct CartItem
    {
        Medicine medicine;
        int quantity;
        double unitPrice;
        double totalPrice;
    };

    void setupUi();
    void populateMedicineTable(const std::vector<Medicine> &medicines);
    void populateCartTable();
    void updateTotals();
    bool buildCustomerFromForm(Customer &customer) const;
    bool validateCustomerForm() const;
    int selectedMedicineId() const;

    CashierService service_;

    QLineEdit *medicineSearchEdit_;
    QPushButton *medicineSearchButton_;
    QTableWidget *medicineTable_;
    QSpinBox *quantitySpin_;
    QPushButton *addToCartButton_;

    QTableWidget *cartTable_;
    QLabel *totalLabel_;
    QPushButton *removeItemButton_;
    QPushButton *clearCartButton_;

    QLineEdit *customerIdEdit_;
    QPushButton *findCustomerButton_;
    QLabel *customerStatusLabel_;
    QLineEdit *customerNameEdit_;
    QLineEdit *customerPhoneEdit_;
    QLineEdit *customerAddressEdit_;
    QLineEdit *customerBalanceEdit_;

    QPushButton *checkoutButton_;

    std::vector<CartItem> cartItems_;
    bool customerExists_;
};
