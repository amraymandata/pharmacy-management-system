#include "ui/CustomerWindow.h"

#include "ui/PharmacyTheme.h"

#include <QDoubleValidator>
#include <QFont>
#include <QFormLayout>
#include <QFrame>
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

CustomerWindow::CustomerWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Customer Management");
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

void CustomerWindow::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    /* ── header ──────────────────────────────────────────── */
    QPushButton *backButton = nullptr;
    auto *header = PharmacyTheme::createPageHeader(
        "Customer Hub",
        "Profiles, balances, and support details",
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
    addIdEdit_->setPlaceholderText("e.g. 2001");
    addNameEdit_ = new QLineEdit(addTab);
    addNameEdit_->setPlaceholderText("e.g. Ahmed Mohamed");
    addPhoneEdit_ = new QLineEdit(addTab);
    addPhoneEdit_->setPlaceholderText("e.g. 01012345678");
    addAddressEdit_ = new QLineEdit(addTab);
    addAddressEdit_->setPlaceholderText("e.g. 15 Nile St, Cairo");
    addBalanceEdit_ = new QLineEdit(addTab);
    addBalanceEdit_->setValidator(new QDoubleValidator(0, 1e9, 2, addBalanceEdit_));
    addBalanceEdit_->setPlaceholderText("e.g. 0.00");

    addForm->addRow("Customer ID:", addIdEdit_);
    addForm->addRow("Name:", addNameEdit_);
    addForm->addRow("Phone:", addPhoneEdit_);
    addForm->addRow("Address:", addAddressEdit_);
    addForm->addRow("Balance:", addBalanceEdit_);

    addButton_ = new QPushButton("  Add Customer", addTab);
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
    searchIdEdit_->setPlaceholderText("Customer ID");
    searchIdButton_ = new QPushButton("Search by ID", searchTab);
    searchIdButton_->setObjectName("primaryButton");
    searchIdButton_->setCursor(Qt::PointingHandCursor);

    searchNameEdit_ = new QLineEdit(searchTab);
    searchNameEdit_->setPlaceholderText("Customer Name");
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
        {"ID", "Name", "Phone", "Address", "Balance"});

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
    updateIdEdit_->setPlaceholderText("Customer ID to load");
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
    updateNameEdit_->setPlaceholderText("Customer name");
    updatePhoneEdit_ = new QLineEdit(updateTab);
    updatePhoneEdit_->setPlaceholderText("Phone number");
    updateAddressEdit_ = new QLineEdit(updateTab);
    updateAddressEdit_->setPlaceholderText("Address");
    updateBalanceEdit_ = new QLineEdit(updateTab);
    updateBalanceEdit_->setValidator(new QDoubleValidator(0, 1e9, 2, updateBalanceEdit_));
    updateBalanceEdit_->setPlaceholderText("Balance");

    updateForm->addRow("Name:", updateNameEdit_);
    updateForm->addRow("Phone:", updatePhoneEdit_);
    updateForm->addRow("Address:", updateAddressEdit_);
    updateForm->addRow("Balance:", updateBalanceEdit_);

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
    deleteIdEdit_->setPlaceholderText("Customer ID");
    deleteByIdButton_ = new QPushButton("Delete by ID", deleteTab);
    deleteByIdButton_->setObjectName("dangerButton");
    deleteByIdButton_->setCursor(Qt::PointingHandCursor);

    deleteNameEdit_ = new QLineEdit(deleteTab);
    deleteNameEdit_->setPlaceholderText("Customer Name");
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
        {"ID", "Name", "Phone", "Address", "Balance"});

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
    connect(addButton_, &QPushButton::clicked, this, &CustomerWindow::addCustomer);
    connect(searchIdButton_, &QPushButton::clicked, this, &CustomerWindow::searchCustomerById);
    connect(searchNameButton_, &QPushButton::clicked, this, &CustomerWindow::searchCustomerByName);
    connect(loadUpdateButton_, &QPushButton::clicked, this, &CustomerWindow::loadCustomerForUpdateById);
    connect(updateByIdButton_, &QPushButton::clicked, this, &CustomerWindow::updateCustomerById);
    connect(updateByNameButton_, &QPushButton::clicked, this, &CustomerWindow::updateCustomerByName);
    connect(deleteByIdButton_, &QPushButton::clicked, this, &CustomerWindow::deleteCustomerById);
    connect(deleteByNameButton_, &QPushButton::clicked, this, &CustomerWindow::deleteCustomerByName);
    connect(displayAllButton_, &QPushButton::clicked, this, &CustomerWindow::displayAll);
    connect(displayTopButton_, &QPushButton::clicked, this, &CustomerWindow::displayTop);
    connect(backButton, &QPushButton::clicked, this, &QDialog::close);
}

/* ================================================================== */
/*  Slot implementations — backend logic untouched                     */
/* ================================================================== */

void CustomerWindow::addCustomer()
{
    bool ok = false;
    Customer customer = buildCustomerFromAddForm(ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Add Customer", "Please fill all fields correctly.");
        return;
    }

    if (!service_.addCustomer(customer))
    {
        QMessageBox::warning(this, "Add Customer", "Customer ID already exists.");
        return;
    }

    QMessageBox::information(this, "Add Customer", "Customer added successfully.");
    addIdEdit_->clear();
    addNameEdit_->clear();
    addPhoneEdit_->clear();
    addAddressEdit_->clear();
    addBalanceEdit_->clear();
}

void CustomerWindow::searchCustomerById()
{
    bool ok = false;
    const int id = searchIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Search", "Enter a valid customer ID.");
        return;
    }

    Customer customer;
    if (!service_.getCustomerById(id, customer))
    {
        QMessageBox::information(this, "Search", "Customer not found.");
        populateSearchTable({});
        return;
    }

    populateSearchTable({customer});
}

void CustomerWindow::searchCustomerByName()
{
    const QString name = searchNameEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Search", "Enter a customer name.");
        return;
    }

    auto customers = service_.getCustomersByName(name.toStdString());
    if (customers.empty())
    {
        QMessageBox::information(this, "Search", "No customers found.");
    }

    populateSearchTable(customers);
}

void CustomerWindow::loadCustomerForUpdateById()
{
    bool ok = false;
    const int id = updateIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Enter a valid customer ID.");
        return;
    }

    Customer customer;
    if (!service_.getCustomerById(id, customer))
    {
        QMessageBox::warning(this, "Update", "Customer not found.");
        return;
    }

    updateNameEdit_->setText(QString::fromStdString(customer.getCustomerName()));
    updatePhoneEdit_->setText(QString::fromStdString(customer.getPhone()));
    updateAddressEdit_->setText(QString::fromStdString(customer.getAddress()));
    updateBalanceEdit_->setText(QString::number(customer.getBalance(), 'f', 2));
}

void CustomerWindow::updateCustomerById()
{
    bool ok = false;
    const int id = updateIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Enter a valid customer ID.");
        return;
    }

    Customer customer = buildCustomerFromUpdateForm(ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Fill all fields correctly.");
        return;
    }

    customer.setCustomerID(id);
    if (!service_.updateCustomerById(id, customer))
    {
        QMessageBox::warning(this, "Update", "Customer not found.");
        return;
    }

    QMessageBox::information(this, "Update", "Customer updated successfully.");
}

void CustomerWindow::updateCustomerByName()
{
    const QString name = updateNameEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Update", "Enter a customer name in the form.");
        return;
    }

    bool ok = false;
    Customer customer = buildCustomerFromUpdateForm(ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Update", "Fill all fields correctly.");
        return;
    }

    if (!service_.updateCustomerByName(name.toStdString(), customer))
    {
        QMessageBox::warning(this, "Update", "Customer not found.");
        return;
    }

    QMessageBox::information(this, "Update", "Customer updated successfully.");
}

void CustomerWindow::deleteCustomerById()
{
    bool ok = false;
    const int id = deleteIdEdit_->text().toInt(&ok);
    if (!ok)
    {
        QMessageBox::warning(this, "Delete", "Enter a valid customer ID.");
        return;
    }

    if (!service_.deleteCustomerById(id))
    {
        QMessageBox::warning(this, "Delete", "Customer not found.");
        return;
    }

    QMessageBox::information(this, "Delete", "Customer deleted successfully.");
}

void CustomerWindow::deleteCustomerByName()
{
    const QString name = deleteNameEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Delete", "Enter a customer name.");
        return;
    }

    if (!service_.deleteCustomerByName(name.toStdString()))
    {
        QMessageBox::warning(this, "Delete", "Customer not found.");
        return;
    }

    QMessageBox::information(this, "Delete", "Customer deleted successfully.");
}

void CustomerWindow::displayAll()
{
    populateDisplayTable(service_.getAllCustomers());
}

void CustomerWindow::displayTop()
{
    populateDisplayTable(service_.getTopCustomers(5));
}

/* ================================================================== */
/*  Builders — backend logic untouched                                 */
/* ================================================================== */

Customer CustomerWindow::buildCustomerFromAddForm(bool &ok) const
{
    ok = true;
    bool idOk = false;
    const int id = addIdEdit_->text().toInt(&idOk);
    const QString name = addNameEdit_->text().trimmed();
    const QString phone = addPhoneEdit_->text().trimmed();
    const QString address = addAddressEdit_->text().trimmed();
    const double balance = addBalanceEdit_->text().toDouble(&ok);

    if (!idOk || name.isEmpty() || phone.isEmpty() || address.isEmpty())
    {
        ok = false;
        return Customer();
    }

    Customer customer;
    customer.setCustomerID(id);
    customer.setCustomerName(name.toStdString());
    customer.setPhone(phone.toStdString());
    customer.setAddress(address.toStdString());
    customer.setBalance(balance);
    return customer;
}

Customer CustomerWindow::buildCustomerFromUpdateForm(bool &ok) const
{
    ok = true;
    const QString name = updateNameEdit_->text().trimmed();
    const QString phone = updatePhoneEdit_->text().trimmed();
    const QString address = updateAddressEdit_->text().trimmed();
    const double balance = updateBalanceEdit_->text().toDouble(&ok);

    if (name.isEmpty() || phone.isEmpty() || address.isEmpty())
    {
        ok = false;
        return Customer();
    }

    Customer customer;
    customer.setCustomerName(name.toStdString());
    customer.setPhone(phone.toStdString());
    customer.setAddress(address.toStdString());
    customer.setBalance(balance);
    return customer;
}

/* ================================================================== */
/*  Table population — FIXED: populate tables directly, no cloning     */
/* ================================================================== */

static void populateCustomerRows(QTableWidget *table,
                                 const std::vector<Customer> &customers)
{
    table->setRowCount(0);
    table->setRowCount(static_cast<int>(customers.size()));

    for (int row = 0; row < static_cast<int>(customers.size()); ++row)
    {
        const Customer &c = customers[row];

        auto setCell = [&](int col, const QString &text, Qt::Alignment align) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(align | Qt::AlignVCenter);
            table->setItem(row, col, item);
        };

        setCell(0, QString::number(c.getCustomerID()),            Qt::AlignHCenter);
        setCell(1, QString::fromStdString(c.getCustomerName()),   Qt::AlignLeft);
        setCell(2, QString::fromStdString(c.getPhone()),          Qt::AlignLeft);
        setCell(3, QString::fromStdString(c.getAddress()),        Qt::AlignLeft);
        setCell(4, QString::number(c.getBalance(), 'f', 2),       Qt::AlignHCenter);
    }
}

void CustomerWindow::populateSearchTable(const std::vector<Customer> &customers)
{
    populateCustomerRows(searchTable_, customers);
}

void CustomerWindow::populateDisplayTable(const std::vector<Customer> &customers)
{
    populateCustomerRows(displayTable_, customers);
}

void CustomerWindow::setFormStatus(QLineEdit *field, bool valid) const
{
    field->setStyleSheet(valid ? "" : "border: 1.5px solid #DC2626;");
}
