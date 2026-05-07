#pragma once

#include <QDialog>

#include "ui/AdminService.h"

class QLineEdit;
class QPushButton;
class QTableWidget;
class QTabWidget;

class MedicineWindow : public QDialog
{
    Q_OBJECT

public:
    explicit MedicineWindow(QWidget *parent = nullptr);

private slots:
    void addMedicine();
    void searchMedicineById();
    void searchMedicineByName();
    void loadMedicineForUpdateById();
    void updateMedicineById();
    void updateMedicineByName();
    void deleteMedicineById();
    void deleteMedicineByName();
    void displayAll();
    void displayTop();

private:
    void setupUi();
    Medicine buildMedicineFromAddForm(bool &ok) const;
    Medicine buildMedicineFromUpdateForm(bool &ok) const;
    void populateSearchTable(const std::vector<Medicine> &medicines);
    void populateDisplayTable(const std::vector<Medicine> &medicines);
    void setFormStatus(QLineEdit *field, bool valid) const;

    AdminService service_;

    QLineEdit *addIdEdit_;
    QLineEdit *addNameEdit_;
    QLineEdit *addCategoryEdit_;
    QLineEdit *addPriceEdit_;
    QLineEdit *addQuantityEdit_;
    QLineEdit *addExpiryEdit_;
    QPushButton *addButton_;

    QLineEdit *searchIdEdit_;
    QLineEdit *searchNameEdit_;
    QPushButton *searchIdButton_;
    QPushButton *searchNameButton_;
    QTableWidget *searchTable_;

    QLineEdit *updateIdEdit_;
    QPushButton *loadUpdateButton_;
    QLineEdit *updateNameEdit_;
    QLineEdit *updateCategoryEdit_;
    QLineEdit *updatePriceEdit_;
    QLineEdit *updateQuantityEdit_;
    QLineEdit *updateExpiryEdit_;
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
