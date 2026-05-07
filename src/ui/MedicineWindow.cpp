#include "ui/MedicineWindow.h"

#include "ui/PharmacyTheme.h"

#include <QDoubleValidator>
#include <QFont>
#include <QFrame>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QSizePolicy>
#include <QTableWidget>
#include <QTabWidget>
#include <QVBoxLayout>

MedicineWindow::MedicineWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Medicine Management");
    setMinimumSize(900, 640);
    resize(1020, 720);
    setupUi();

    setWindowOpacity(0.0);
    auto *fadeIn = new QPropertyAnimation(this, "windowOpacity", this);
    fadeIn->setDuration(350);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
}

void MedicineWindow::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    /* ── header ──────────────────────────────────────────── */
    QPushButton *backButton = nullptr;
    auto *header = PharmacyTheme::createPageHeader(
        "Medicine Control",
        "Catalog, pricing, and stock accuracy",
        backButton);
    PharmacyTheme::applyHeaderShadow(header);

    /* ── content card ────────────────────────────────────── */
    auto *contentCard = new QFrame(this);
    contentCard->setObjectName("contentCard");
    auto *contentLayout = new QVBoxLayout(contentCard);
    contentLayout->setContentsMargins(16, 16, 16, 16);
    contentLayout->setSpacing(10);

    auto *tabs = new QTabWidget(contentCard);

    /* ═══════════════════════════════════════════════════════
     *  ADD TAB
     * ═══════════════════════════════════════════════════════ */
    auto *addTab = new QWidget();
    auto *addLayout = new QVBoxLayout(addTab);
    addLayout->setContentsMargins(16, 16, 16, 16);
    addLayout->setSpacing(12);

    auto *addForm = new QFormLayout();
    addForm->setSpacing(10);
    addForm->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    addIdEdit_ = new QLineEdit(addTab);
    addIdEdit_->setValidator(new QIntValidator(1, 1000000000, addIdEdit_));
    addIdEdit_->setPlaceholderText("e.g. 1001");
    addNameEdit_ = new QLineEdit(addTab);
    addNameEdit_->setPlaceholderText("e.g. Paracetamol");
    addCategoryEdit_ = new QLineEdit(addTab);
    addCategoryEdit_->setPlaceholderText("e.g. Analgesic");
    addPriceEdit_ = new QLineEdit(addTab);
    addPriceEdit_->setValidator(new QDoubleValidator(0, 1e9, 2, addPriceEdit_));
    addPriceEdit_->setPlaceholderText("e.g. 12.50");
    addQuantityEdit_ = new QLineEdit(addTab);
    addQuantityEdit_->setValidator(new QIntValidator(0, 1000000000, addQuantityEdit_));
    addQuantityEdit_->setPlaceholderText("e.g. 200");
    addExpiryEdit_ = new QLineEdit(addTab);
    addExpiryEdit_->setPlaceholderText("DD/MM/YYYY");

    addForm->addRow("Medicine ID:", addIdEdit_);
    addForm->addRow("Name:", addNameEdit_);
    addForm->addRow("Category:", addCategoryEdit_);
    addForm->addRow("Price:", addPriceEdit_);
    addForm->addRow("Quantity:", addQuantityEdit_);
    addForm->addRow("Expiry Date:", addExpiryEdit_);

    addButton_ = new QPushButton("  Add Medicine", addTab);
    addButton_->setObjectName("primaryButton");
    addButton_->setCursor(Qt::PointingHandCursor);

    addLayout->addLayout(addForm);
    addLayout->addSpacing(6);
    addLayout->addWidget(addButton_);
    addLayout->addStretch();

    /* ═══════════════════════════════════════════════════════
     *  SEARCH TAB
     * ═══════════════════════════════════════════════════════ */
    auto *searchTab = new QWidget();
    auto *searchLayout = new QVBoxLayout(searchTab);
    searchLayout->setContentsMargins(16, 16, 16, 16);
    searchLayout->setSpacing(12);

    auto *searchRow = new QHBoxLayout();
    searchRow->setSpacing(8);

    searchIdEdit_ = new QLineEdit(searchTab);
    searchIdEdit_->setValidator(new QIntValidator(1, 1000000000, searchIdEdit_));
    searchIdEdit_->setPlaceholderText("Medicine ID");
    searchIdButton_ = new QPushButton("Search by ID", searchTab);
    searchIdButton_->setObjectName("primaryButton");
    searchIdButton_->setCursor(Qt::PointingHandCursor);

    searchNameEdit_ = new QLineEdit(searchTab);
    searchNameEdit_->setPlaceholderText("Medicine Name");
    searchNameButton_ = new QPushButton("Search by Name", searchTab);
    searchNameButton_->setObjectName("accentButton");
    searchNameButton_->setCursor(Qt::PointingHandCursor);

    searchRow->addWidget(searchIdEdit_, 1);
    searchRow->addWidget(searchIdButton_);
    searchRow->addSpacing(12);
    searchRow->addWidget(searchNameEdit_, 1);
    searchRow->addWidget(searchNameButton_);

    searchTable_ = new QTableWidget(searchTab);
    PharmacyTheme::configureTable(searchTable_,
        {"ID", "Name", "Category", "Price", "Qty", "Expiry", "Status"});

    searchLayout->addLayout(searchRow);
    searchLayout->addWidget(searchTable_, 1);

    /* ═══════════════════════════════════════════════════════
     *  UPDATE TAB
     * ═══════════════════════════════════════════════════════ */
    auto *updateTab = new QWidget();
    auto *updateLayout = new QVBoxLayout(updateTab);
    updateLayout->setContentsMargins(16, 16, 16, 16);
    updateLayout->setSpacing(12);

    auto *updateHeader = new QHBoxLayout();
    updateHeader->setSpacing(8);
    updateIdEdit_ = new QLineEdit(updateTab);
    updateIdEdit_->setValidator(new QIntValidator(1, 1000000000, updateIdEdit_));
    updateIdEdit_->setPlaceholderText("Medicine ID to load");
    loadUpdateButton_ = new QPushButton("Load Record", updateTab);
    loadUpdateButton_->setObjectName("accentButton");
    loadUpdateButton_->setCursor(Qt::PointingHandCursor);
    updateHeader->addWidget(updateIdEdit_, 1);
    updateHeader->addWidget(loadUpdateButton_);
    updateHeader->addStretch(2);

    auto *updateForm = new QFormLayout();
    updateForm->setSpacing(10);
    updateForm->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    updateNameEdit_ = new QLineEdit(updateTab);
    updateNameEdit_->setPlaceholderText("Medicine name");
    updateCategoryEdit_ = new QLineEdit(updateTab);
    updateCategoryEdit_->setPlaceholderText("Category");
    updatePriceEdit_ = new QLineEdit(updateTab);
    updatePriceEdit_->setValidator(new QDoubleValidator(0, 1e9, 2, updatePriceEdit_));
    updatePriceEdit_->setPlaceholderText("Price");
    updateQuantityEdit_ = new QLineEdit(updateTab);
    updateQuantityEdit_->setValidator(new QIntValidator(0, 1000000000, updateQuantityEdit_));
    updateQuantityEdit_->setPlaceholderText("Quantity");
    updateExpiryEdit_ = new QLineEdit(updateTab);
    updateExpiryEdit_->setPlaceholderText("DD/MM/YYYY");

    updateForm->addRow("Name:", updateNameEdit_);
    updateForm->addRow("Category:", updateCategoryEdit_);
    updateForm->addRow("Price:", updatePriceEdit_);
    updateForm->addRow("Quantity:", updateQuantityEdit_);
    updateForm->addRow("Expiry Date:", updateExpiryEdit_);

    auto *updateButtons = new QHBoxLayout();
    updateButtons->setSpacing(10);
    updateByIdButton_ = new QPushButton("Update by ID", updateTab);
    updateByIdButton_->setObjectName("primaryButton");
    updateByIdButton_->setCursor(Qt::PointingHandCursor);
    updateByNameButton_ = new QPushButton("Update by Name", updateTab);
    updateByNameButton_->setObjectName("accentButton");
    updateByNameButton_->setCursor(Qt::PointingHandCursor);
    updateButtons->addWidget(updateByIdButton_);
    updateButtons->addWidget(updateByNameButton_);
    updateButtons->addStretch();

    updateLayout->addLayout(updateHeader);
    updateLayout->addLayout(updateForm);
    updateLayout->addSpacing(6);
    updateLayout->addLayout(updateButtons);
    updateLayout->addStretch();

    /* ═══════════════════════════════════════════════════════
     *  DELETE TAB
     * ═══════════════════════════════════════════════════════ */
    auto *deleteTab = new QWidget();
    auto *deleteLayout = new QVBoxLayout(deleteTab);
    deleteLayout->setContentsMargins(16, 16, 16, 16);
    deleteLayout->setSpacing(12);

    auto *deleteRow = new QHBoxLayout();
    deleteRow->setSpacing(8);

    deleteIdEdit_ = new QLineEdit(deleteTab);
    deleteIdEdit_->setValidator(new QIntValidator(1, 1000000000, deleteIdEdit_));
    deleteIdEdit_->setPlaceholderText("Medicine ID");
    deleteByIdButton_ = new QPushButton("Delete by ID", deleteTab);
    deleteByIdButton_->setObjectName("dangerButton");
    deleteByIdButton_->setCursor(Qt::PointingHandCursor);

    deleteNameEdit_ = new QLineEdit(deleteTab);
    deleteNameEdit_->setPlaceholderText("Medicine Name");
    deleteByNameButton_ = new QPushButton("Delete by Name", deleteTab);
    deleteByNameButton_->setObjectName("dangerButton");
    deleteByNameButton_->setCursor(Qt::PointingHandCursor);

    deleteRow->addWidget(deleteIdEdit_, 1);
    deleteRow->addWidget(deleteByIdButton_);
    deleteRow->addSpacing(12);
    deleteRow->addWidget(deleteNameEdit_, 1);
    deleteRow->addWidget(deleteByNameButton_);

    deleteLayout->addLayout(deleteRow);
    deleteLayout->addStretch();

    /* ═══════════════════════════════════════════════════════
     *  DISPLAY TAB
     * ═══════════════════════════════════════════════════════ */
    auto *displayTab = new QWidget();
    auto *displayLayout = new QVBoxLayout(displayTab);
    displayLayout->setContentsMargins(16, 16, 16, 16);
    displayLayout->setSpacing(12);

    auto *displayButtons = new QHBoxLayout();
    displayButtons->setSpacing(10);
    displayAllButton_ = new QPushButton("Display All", displayTab);
    displayAllButton_->setObjectName("primaryButton");
    displayAllButton_->setCursor(Qt::PointingHandCursor);
    displayTopButton_ = new QPushButton("Display Top 5", displayTab);
    displayTopButton_->setObjectName("accentButton");
    displayTopButton_->setCursor(Qt::PointingHandCursor);
    displayButtons->addWidget(displayAllButton_);
    displayButtons->addWidget(displayTopButton_);
    displayButtons->addStretch();

    displayTable_ = new QTableWidget(displayTab);
    PharmacyTheme::configureTable(displayTable_,
        {"ID", "Name", "Category", "Price", "Qty", "Expiry", "Status"});

    displayLayout->addLayout(displayButtons);
    displayLayout->addWidget(displayTable_, 1);

    /* ── tabs assembly ───────────────────────────────────── */
    tabs->addTab(addTab, "  Add  ");
    tabs->addTab(searchTab, "  Search  ");
    tabs->addTab(updateTab, "  Update  ");
    tabs->addTab(deleteTab, "  Delete  ");
    tabs->addTab(displayTab, "  Display  ");

    contentLayout->addWidget(tabs, 1);

    PharmacyTheme::applyCardShadow(contentCard);

    /* ── assemble main layout ────────────────────────────── */
    mainLayout->addWidget(header);
    mainLayout->addWidget(contentCard, 1);

    /* ── connections ─────────────────────────────────────── */
    connect(addButton_, &QPushButton::clicked, this, &MedicineWindow::addMedicine);
    connect(searchIdButton_, &QPushButton::clicked, this, &MedicineWindow::searchMedicineById);
    connect(searchNameButton_, &QPushButton::clicked, this, &MedicineWindow::searchMedicineByName);
    connect(loadUpdateButton_, &QPushButton::clicked, this, &MedicineWindow::loadMedicineForUpdateById);
    connect(updateByIdButton_, &QPushButton::clicked, this, &MedicineWindow::updateMedicineById);
    connect(updateByNameButton_, &QPushButton::clicked, this, &MedicineWindow::updateMedicineByName);
    connect(deleteByIdButton_, &QPushButton::clicked, this, &MedicineWindow::deleteMedicineById);
    connect(deleteByNameButton_, &QPushButton::clicked, this, &MedicineWindow::deleteMedicineByName);
    connect(displayAllButton_, &QPushButton::clicked, this, &MedicineWindow::displayAll);
    connect(displayTopButton_, &QPushButton::clicked, this, &MedicineWindow::displayTop);
    connect(backButton, &QPushButton::clicked, this, &QDialog::close);
}

/* ================================================================== */
/*  Slot implementations — backend logic untouched                     */
/* ================================================================== */

void MedicineWindow::addMedicine()
{
    bool ok = false;
    Medicine medicine = buildMedicineFromAddForm(ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Add Medicine", "Please fill all fields correctly.");
        return;
    }

    if (!service_.addMedicine(medicine))
    {
        QMessageBox::warning(this, "Add Medicine", "Medicine ID already exists.");
        return;
    }

    QMessageBox::information(this, "Add Medicine", "Medicine added successfully.");
    addIdEdit_->clear();
    addNameEdit_->clear();
    addCategoryEdit_->clear();
    addPriceEdit_->clear();
    addQuantityEdit_->clear();
    addExpiryEdit_->clear();
}

void MedicineWindow::searchMedicineById()
{
    bool ok = false;
    const int id = searchIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Search", "Enter a valid medicine ID.");
        return;
    }

    Medicine medicine;
    if (!service_.getMedicineById(id, medicine))
    {
        QMessageBox::information(this, "Search", "Medicine not found.");
        populateSearchTable({});
        return;
    }

    populateSearchTable({medicine});
}

void MedicineWindow::searchMedicineByName()
{
    const QString name = searchNameEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Search", "Enter a medicine name.");
        return;
    }

    auto medicines = service_.getMedicinesByName(name.toStdString());
    if (medicines.empty())
    {
        QMessageBox::information(this, "Search", "No medicines found.");
    }

    populateSearchTable(medicines);
}

void MedicineWindow::loadMedicineForUpdateById()
{
    bool ok = false;
    const int id = updateIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Enter a valid medicine ID.");
        return;
    }

    Medicine medicine;
    if (!service_.getMedicineById(id, medicine))
    {
        QMessageBox::warning(this, "Update", "Medicine not found.");
        return;
    }

    updateNameEdit_->setText(QString::fromStdString(medicine.getMedicineName()));
    updateCategoryEdit_->setText(QString::fromStdString(medicine.getCategory()));
    updatePriceEdit_->setText(QString::number(medicine.getPrice(), 'f', 2));
    updateQuantityEdit_->setText(QString::number(medicine.getQuantity()));
    updateExpiryEdit_->setText(QString::fromStdString(medicine.getExpiryDate()));
}

void MedicineWindow::updateMedicineById()
{
    bool ok = false;
    const int id = updateIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Enter a valid medicine ID.");
        return;
    }

    Medicine medicine = buildMedicineFromUpdateForm(ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Fill all fields correctly.");
        return;
    }

    medicine.setMedicineID(id);
    if (!service_.updateMedicineById(id, medicine))
    {
        QMessageBox::warning(this, "Update", "Medicine not found.");
        return;
    }

    QMessageBox::information(this, "Update", "Medicine updated successfully.");
}

void MedicineWindow::updateMedicineByName()
{
    const QString name = updateNameEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Update", "Enter a medicine name in the form.");
        return;
    }

    bool ok = false;
    Medicine medicine = buildMedicineFromUpdateForm(ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Fill all fields correctly.");
        return;
    }

    if (!service_.updateMedicineByName(name.toStdString(), medicine))
    {
        QMessageBox::warning(this, "Update", "Medicine not found.");
        return;
    }

    QMessageBox::information(this, "Update", "Medicine updated successfully.");
}

void MedicineWindow::deleteMedicineById()
{
    bool ok = false;
    const int id = deleteIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Delete", "Enter a valid medicine ID.");
        return;
    }

    if (!service_.deleteMedicineById(id))
    {
        QMessageBox::warning(this, "Delete", "Medicine not found.");
        return;
    }

    QMessageBox::information(this, "Delete", "Medicine deleted successfully.");
}

void MedicineWindow::deleteMedicineByName()
{
    const QString name = deleteNameEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Delete", "Enter a medicine name.");
        return;
    }

    if (!service_.deleteMedicineByName(name.toStdString()))
    {
        QMessageBox::warning(this, "Delete", "Medicine not found.");
        return;
    }

    QMessageBox::information(this, "Delete", "Medicine deleted successfully.");
}

void MedicineWindow::displayAll()
{
    populateDisplayTable(service_.getAllMedicines());
}

void MedicineWindow::displayTop()
{
    populateDisplayTable(service_.getTopMedicines(5));
}

/* ================================================================== */
/*  Builders — backend logic untouched                                 */
/* ================================================================== */

Medicine MedicineWindow::buildMedicineFromAddForm(bool &ok) const
{
    ok = true;
    bool idOk = false;
    const int id = addIdEdit_->text().toInt(&idOk);
    const QString name = addNameEdit_->text().trimmed();
    const QString category = addCategoryEdit_->text().trimmed();
    const double price = addPriceEdit_->text().toDouble(&ok);
    const int quantity = addQuantityEdit_->text().toInt(&ok);
    const QString expiry = addExpiryEdit_->text().trimmed();

    if (!idOk || name.isEmpty() || category.isEmpty() || expiry.isEmpty())
    {
        ok = false;
        return Medicine();
    }

    Medicine medicine;
    medicine.setMedicineID(id);
    medicine.setMedicineName(name.toStdString());
    medicine.setCategory(category.toStdString());
    medicine.setPrice(price);
    medicine.setQuantity(quantity);
    medicine.setExpiryDate(expiry.toStdString());
    return medicine;
}

Medicine MedicineWindow::buildMedicineFromUpdateForm(bool &ok) const
{
    ok = true;
    const QString name = updateNameEdit_->text().trimmed();
    const QString category = updateCategoryEdit_->text().trimmed();
    const double price = updatePriceEdit_->text().toDouble(&ok);
    const int quantity = updateQuantityEdit_->text().toInt(&ok);
    const QString expiry = updateExpiryEdit_->text().trimmed();

    if (name.isEmpty() || category.isEmpty() || expiry.isEmpty())
    {
        ok = false;
        return Medicine();
    }

    Medicine medicine;
    medicine.setMedicineName(name.toStdString());
    medicine.setCategory(category.toStdString());
    medicine.setPrice(price);
    medicine.setQuantity(quantity);
    medicine.setExpiryDate(expiry.toStdString());
    return medicine;
}

/* ================================================================== */
/*  Table population — FIXED: populate tables directly, no cloning     */
/* ================================================================== */

static void populateMedicineRows(QTableWidget *table,
                                 const std::vector<Medicine> &medicines)
{
    table->setRowCount(0);
    table->setRowCount(static_cast<int>(medicines.size()));

    for (int row = 0; row < static_cast<int>(medicines.size()); ++row)
    {
        const Medicine &m = medicines[row];
        const bool lowStock = m.getQuantity() <= 5;

        auto setCell = [&](int col, const QString &text, Qt::Alignment align) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(align | Qt::AlignVCenter);
            table->setItem(row, col, item);
        };

        setCell(0, QString::number(m.getMedicineID()),                    Qt::AlignHCenter);
        setCell(1, QString::fromStdString(m.getMedicineName()),           Qt::AlignLeft);
        setCell(2, QString::fromStdString(m.getCategory()),               Qt::AlignLeft);
        setCell(3, QString::number(m.getPrice(), 'f', 2),                 Qt::AlignHCenter);
        setCell(4, QString::number(m.getQuantity()),                      Qt::AlignHCenter);
        setCell(5, QString::fromStdString(m.getExpiryDate()),             Qt::AlignHCenter);
        setCell(6, lowStock ? "Low Stock" : "",                           Qt::AlignLeft);

        /* colour the status cell */
        if (lowStock)
        {
            auto *statusItem = table->item(row, 6);
            statusItem->setForeground(QColor("#DC2626"));
            statusItem->setFont([&]{
                QFont f = statusItem->font();
                f.setBold(true);
                return f;
            }());
        }
    }
}

void MedicineWindow::populateSearchTable(const std::vector<Medicine> &medicines)
{
    populateMedicineRows(searchTable_, medicines);
}

void MedicineWindow::populateDisplayTable(const std::vector<Medicine> &medicines)
{
    populateMedicineRows(displayTable_, medicines);
}

void MedicineWindow::setFormStatus(QLineEdit *field, bool valid) const
{
    field->setStyleSheet(valid ? "" : "border: 1.5px solid #DC2626;");
}
