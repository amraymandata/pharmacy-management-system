#include "ui/CashierWindow.h"

#include "ui/InvoiceDialog.h"
#include "ui/PharmacyTheme.h"

#include <QDoubleValidator>
#include <QFont>
#include <QFormLayout>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QScrollArea>
#include <QSizePolicy>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

CashierWindow::CashierWindow(QWidget *parent)
    : QDialog(parent), customerExists_(false)
{
    setWindowTitle("Cashier");
    setMinimumSize(900, 640);
    resize(1020, 780);
    setupUi();

    setWindowOpacity(0.0);
    auto *fadeIn = new QPropertyAnimation(this, "windowOpacity", this);
    fadeIn->setDuration(350);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
}

void CashierWindow::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    /* ── header ──────────────────────────────────────────── */
    QPushButton *backButton = nullptr;
    auto *header = PharmacyTheme::createPageHeader(
        "Cashier Desk",
        "Fast billing and safe inventory control",
        backButton);
    PharmacyTheme::applyHeaderShadow(header);

    /* ── scroll area for content ─────────────────────────── */
    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    auto *scrollContent = new QWidget();
    auto *contentLayout = new QVBoxLayout(scrollContent);
    contentLayout->setContentsMargins(4, 4, 4, 4);
    contentLayout->setSpacing(16);

    /* ═══════════════════════════════════════════════════════
     *  SECTION 1: Medicine Search
     * ═══════════════════════════════════════════════════════ */
    auto *searchSection = new QFrame(scrollContent);
    searchSection->setObjectName("sectionCard");
    auto *searchSectionLayout = new QVBoxLayout(searchSection);
    searchSectionLayout->setContentsMargins(18, 16, 18, 16);
    searchSectionLayout->setSpacing(12);

    auto *searchTitle = new QLabel("Medicine Search", searchSection);
    searchTitle->setObjectName("sectionTitle");

    auto *searchRow = new QHBoxLayout();
    searchRow->setSpacing(8);
    medicineSearchEdit_ = new QLineEdit(searchSection);
    medicineSearchEdit_->setPlaceholderText("Search medicine by name...");
    medicineSearchButton_ = new QPushButton("Search", searchSection);
    medicineSearchButton_->setObjectName("primaryButton");
    medicineSearchButton_->setCursor(Qt::PointingHandCursor);
    searchRow->addWidget(medicineSearchEdit_, 1);
    searchRow->addWidget(medicineSearchButton_);

    medicineTable_ = new QTableWidget(searchSection);
    PharmacyTheme::configureTable(medicineTable_,
        {"ID", "Name", "Price", "Qty", "Category", "Expiry", "Status"});
    medicineTable_->setMinimumHeight(200);

    auto *addRow = new QHBoxLayout();
    addRow->setSpacing(10);
    auto *qtyLabel = new QLabel("Quantity:", searchSection);
    quantitySpin_ = new QSpinBox(searchSection);
    quantitySpin_->setMinimum(1);
    quantitySpin_->setMaximum(100000);
    quantitySpin_->setMinimumWidth(80);
    addToCartButton_ = new QPushButton("Add to Cart", searchSection);
    addToCartButton_->setObjectName("accentButton");
    addToCartButton_->setCursor(Qt::PointingHandCursor);
    addRow->addWidget(qtyLabel);
    addRow->addWidget(quantitySpin_);
    addRow->addStretch();
    addRow->addWidget(addToCartButton_);

    searchSectionLayout->addWidget(searchTitle);
    searchSectionLayout->addLayout(searchRow);
    searchSectionLayout->addWidget(medicineTable_, 1);
    searchSectionLayout->addLayout(addRow);

    /* ═══════════════════════════════════════════════════════
     *  SECTION 2: Shopping Cart
     * ═══════════════════════════════════════════════════════ */
    auto *cartSection = new QFrame(scrollContent);
    cartSection->setObjectName("sectionCard");
    auto *cartSectionLayout = new QVBoxLayout(cartSection);
    cartSectionLayout->setContentsMargins(18, 16, 18, 16);
    cartSectionLayout->setSpacing(12);

    auto *cartTitle = new QLabel("Shopping Cart", cartSection);
    cartTitle->setObjectName("sectionTitle");

    cartTable_ = new QTableWidget(cartSection);
    PharmacyTheme::configureTable(cartTable_,
        {"ID", "Name", "Qty", "Unit Price", "Total"});
    cartTable_->setMinimumHeight(160);

    auto *cartButtons = new QHBoxLayout();
    cartButtons->setSpacing(10);
    totalLabel_ = new QLabel("Grand Total: 0.00", cartSection);
    totalLabel_->setObjectName("totalLabel");
    removeItemButton_ = new QPushButton("Remove Selected", cartSection);
    clearCartButton_ = new QPushButton("Clear Cart", cartSection);
    removeItemButton_->setObjectName("dangerButton");
    removeItemButton_->setCursor(Qt::PointingHandCursor);
    clearCartButton_->setObjectName("ghostButton");
    clearCartButton_->setCursor(Qt::PointingHandCursor);
    cartButtons->addWidget(totalLabel_);
    cartButtons->addStretch();
    cartButtons->addWidget(removeItemButton_);
    cartButtons->addWidget(clearCartButton_);

    cartSectionLayout->addWidget(cartTitle);
    cartSectionLayout->addWidget(cartTable_, 1);
    cartSectionLayout->addLayout(cartButtons);

    /* ═══════════════════════════════════════════════════════
     *  SECTION 3: Customer & Checkout
     * ═══════════════════════════════════════════════════════ */
    auto *customerSection = new QFrame(scrollContent);
    customerSection->setObjectName("sectionCard");
    auto *customerSectionLayout = new QVBoxLayout(customerSection);
    customerSectionLayout->setContentsMargins(18, 16, 18, 16);
    customerSectionLayout->setSpacing(12);

    auto *custTitle = new QLabel("Customer & Checkout", customerSection);
    custTitle->setObjectName("sectionTitle");

    auto *customerHeader = new QHBoxLayout();
    customerHeader->setSpacing(8);
    customerIdEdit_ = new QLineEdit(customerSection);
    customerIdEdit_->setPlaceholderText("Customer ID");
    customerIdEdit_->setValidator(new QIntValidator(1, 1000000000, customerIdEdit_));
    findCustomerButton_ = new QPushButton("Find", customerSection);
    findCustomerButton_->setObjectName("primaryButton");
    findCustomerButton_->setCursor(Qt::PointingHandCursor);
    customerStatusLabel_ = new QLabel("", customerSection);
    customerHeader->addWidget(customerIdEdit_, 1);
    customerHeader->addWidget(findCustomerButton_);
    customerHeader->addWidget(customerStatusLabel_);
    customerHeader->addStretch();

    auto *formLayout = new QFormLayout();
    formLayout->setSpacing(10);
    formLayout->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    customerNameEdit_ = new QLineEdit(customerSection);
    customerNameEdit_->setPlaceholderText("Customer name");
    customerPhoneEdit_ = new QLineEdit(customerSection);
    customerPhoneEdit_->setPlaceholderText("Phone number");
    customerAddressEdit_ = new QLineEdit(customerSection);
    customerAddressEdit_->setPlaceholderText("Address");
    customerBalanceEdit_ = new QLineEdit(customerSection);
    customerBalanceEdit_->setPlaceholderText("Balance");
    customerBalanceEdit_->setValidator(new QDoubleValidator(0, 1e9, 2, customerBalanceEdit_));

    formLayout->addRow("Name:", customerNameEdit_);
    formLayout->addRow("Phone:", customerPhoneEdit_);
    formLayout->addRow("Address:", customerAddressEdit_);
    formLayout->addRow("Balance:", customerBalanceEdit_);

    checkoutButton_ = new QPushButton("  Checkout", customerSection);
    checkoutButton_->setObjectName("successButton");
    checkoutButton_->setCursor(Qt::PointingHandCursor);
    QFont checkoutFont("Segoe UI", 11, QFont::Bold);
    checkoutButton_->setFont(checkoutFont);

    customerSectionLayout->addWidget(custTitle);
    customerSectionLayout->addLayout(customerHeader);
    customerSectionLayout->addLayout(formLayout);
    customerSectionLayout->addSpacing(6);
    customerSectionLayout->addWidget(checkoutButton_);

    /* ── assemble scroll content ─────────────────────────── */
    contentLayout->addWidget(searchSection);
    contentLayout->addWidget(cartSection);
    contentLayout->addWidget(customerSection);

    scrollArea->setWidget(scrollContent);

    /* ── assemble main layout ────────────────────────────── */
    mainLayout->addWidget(header);
    mainLayout->addWidget(scrollArea, 1);

    /* ── connections ─────────────────────────────────────── */
    connect(medicineSearchButton_, &QPushButton::clicked, this, &CashierWindow::searchMedicine);
    connect(addToCartButton_, &QPushButton::clicked, this, &CashierWindow::addSelectedMedicine);
    connect(removeItemButton_, &QPushButton::clicked, this, &CashierWindow::removeSelectedCartItem);
    connect(clearCartButton_, &QPushButton::clicked, this, &CashierWindow::clearCart);
    connect(findCustomerButton_, &QPushButton::clicked, this, &CashierWindow::findCustomer);
    connect(checkoutButton_, &QPushButton::clicked, this, &CashierWindow::checkout);
    connect(backButton, &QPushButton::clicked, this, &QDialog::close);
}

/* ================================================================== */
/*  Slot implementations — backend logic completely untouched          */
/* ================================================================== */

void CashierWindow::searchMedicine()
{
    const QString name = medicineSearchEdit_->text().trimmed();
    if (name.isEmpty())
    {
        QMessageBox::warning(this, "Search", "Enter a medicine name.");
        return;
    }

    const auto medicines = service_.searchMedicinesByName(name.toStdString());
    populateMedicineTable(medicines);

    if (medicines.empty())
    {
        QMessageBox::information(this, "Search", "No medicines found.");
    }
}

void CashierWindow::populateMedicineTable(const std::vector<Medicine> &medicines)
{
    medicineTable_->setRowCount(0);
    medicineTable_->setRowCount(static_cast<int>(medicines.size()));

    for (int row = 0; row < static_cast<int>(medicines.size()); ++row)
    {
        const Medicine &medicine = medicines[row];
        const bool lowStock = service_.isLowStock(medicine);
        const bool expired = service_.isMedicineExpired(medicine);

        auto setCell = [&](int col, const QString &text, Qt::Alignment align) {
            auto *item = new QTableWidgetItem(text);
            item->setTextAlignment(align | Qt::AlignVCenter);
            medicineTable_->setItem(row, col, item);
        };

        setCell(0, QString::number(medicine.getMedicineID()),       Qt::AlignHCenter);
        setCell(1, QString::fromStdString(medicine.getMedicineName()), Qt::AlignLeft);
        setCell(2, QString::number(medicine.getPrice(), 'f', 2),    Qt::AlignHCenter);
        setCell(3, QString::number(medicine.getQuantity()),         Qt::AlignHCenter);
        setCell(4, QString::fromStdString(medicine.getCategory()),  Qt::AlignLeft);
        setCell(5, QString::fromStdString(medicine.getExpiryDate()), Qt::AlignHCenter);

        QString status;
        if (expired)      status = "EXPIRED";
        else if (lowStock) status = "Low Stock";

        setCell(6, status, Qt::AlignLeft);

        /* style status cell */
        if (expired || lowStock)
        {
            auto *statusItem = medicineTable_->item(row, 6);
            statusItem->setForeground(expired ? QColor("#DC2626") : QColor("#D97706"));
            QFont f = statusItem->font();
            f.setBold(true);
            statusItem->setFont(f);
        }

        if (expired)
        {
            for (int col = 0; col < medicineTable_->columnCount(); ++col)
            {
                auto *item = medicineTable_->item(row, col);
                item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
            }
        }
    }
}

int CashierWindow::selectedMedicineId() const
{
    const int row = medicineTable_->currentRow();
    if (row < 0)
    {
        return -1;
    }

    bool ok = false;
    const int id = medicineTable_->item(row, 0)->text().toInt(&ok);
    return ok ? id : -1;
}

void CashierWindow::addSelectedMedicine()
{
    const int medicineId = selectedMedicineId();
    if (medicineId <= 0)
    {
        QMessageBox::warning(this, "Cart", "Select a medicine from the table.");
        return;
    }

    Medicine medicine;
    if (!service_.getMedicineById(medicineId, medicine))
    {
        QMessageBox::warning(this, "Cart", "Selected medicine could not be loaded.");
        return;
    }

    if (service_.isMedicineExpired(medicine))
    {
        QMessageBox::warning(this, "Cart", "This medicine is expired and cannot be sold.");
        return;
    }

    const int requestedQuantity = quantitySpin_->value();
    if (requestedQuantity <= 0)
    {
        QMessageBox::warning(this, "Cart", "Quantity must be greater than zero.");
        return;
    }

    int alreadyInCart = 0;
    for (const auto &item : cartItems_)
    {
        if (item.medicine.getMedicineID() == medicineId)
        {
            alreadyInCart = item.quantity;
            break;
        }
    }

    if (requestedQuantity + alreadyInCart > medicine.getQuantity())
    {
        QMessageBox::warning(this, "Cart", "Insufficient stock.");
        return;
    }

    bool merged = false;
    for (auto &item : cartItems_)
    {
        if (item.medicine.getMedicineID() == medicineId)
        {
            item.quantity += requestedQuantity;
            item.unitPrice = medicine.getPrice();
            item.totalPrice = item.quantity * item.unitPrice;
            merged = true;
            break;
        }
    }

    if (!merged)
    {
        CartItem newItem;
        newItem.medicine = medicine;
        newItem.quantity = requestedQuantity;
        newItem.unitPrice = medicine.getPrice();
        newItem.totalPrice = newItem.quantity * newItem.unitPrice;
        cartItems_.push_back(newItem);
    }

    if (service_.isLowStock(medicine))
    {
        QMessageBox::warning(this, "Stock", "Warning: Low Stock");
    }

    populateCartTable();
    updateTotals();
}

void CashierWindow::populateCartTable()
{
    cartTable_->setRowCount(0);
    cartTable_->setRowCount(static_cast<int>(cartItems_.size()));

    for (int row = 0; row < static_cast<int>(cartItems_.size()); ++row)
    {
        const auto &item = cartItems_[row];

        auto setCell = [&](int col, const QString &text, Qt::Alignment align) {
            auto *cellItem = new QTableWidgetItem(text);
            cellItem->setTextAlignment(align | Qt::AlignVCenter);
            cartTable_->setItem(row, col, cellItem);
        };

        setCell(0, QString::number(item.medicine.getMedicineID()), Qt::AlignHCenter);
        setCell(1, QString::fromStdString(item.medicine.getMedicineName()), Qt::AlignLeft);
        setCell(2, QString::number(item.quantity),                  Qt::AlignHCenter);
        setCell(3, QString::number(item.unitPrice, 'f', 2),        Qt::AlignHCenter);
        setCell(4, QString::number(item.totalPrice, 'f', 2),       Qt::AlignHCenter);
    }
}

void CashierWindow::updateTotals()
{
    double grandTotal = 0.0;
    for (const auto &item : cartItems_)
    {
        grandTotal += item.totalPrice;
    }

    totalLabel_->setText(QString("Grand Total: %1").arg(grandTotal, 0, 'f', 2));
}

void CashierWindow::removeSelectedCartItem()
{
    const int row = cartTable_->currentRow();
    if (row < 0 || row >= static_cast<int>(cartItems_.size()))
    {
        QMessageBox::information(this, "Cart", "Select an item to remove.");
        return;
    }

    cartItems_.erase(cartItems_.begin() + row);
    populateCartTable();
    updateTotals();
}

void CashierWindow::clearCart()
{
    cartItems_.clear();
    populateCartTable();
    updateTotals();
}

void CashierWindow::findCustomer()
{
    bool ok = false;
    const int customerId = customerIdEdit_->text().toInt(&ok);
    if (!ok || customerId <= 0)
    {
        QMessageBox::warning(this, "Customer", "Enter a valid customer ID.");
        return;
    }

    Customer customer;
    if (service_.getCustomerById(customerId, customer))
    {
        customerExists_ = true;
        customerStatusLabel_->setObjectName("statusLabelOk");
        customerStatusLabel_->style()->unpolish(customerStatusLabel_);
        customerStatusLabel_->style()->polish(customerStatusLabel_);
        customerStatusLabel_->setText("Existing customer");
        customerNameEdit_->setText(QString::fromStdString(customer.getCustomerName()));
        customerPhoneEdit_->setText(QString::fromStdString(customer.getPhone()));
        customerAddressEdit_->setText(QString::fromStdString(customer.getAddress()));
        customerBalanceEdit_->setText(QString::number(customer.getBalance(), 'f', 2));

        customerNameEdit_->setReadOnly(true);
        customerPhoneEdit_->setReadOnly(true);
        customerAddressEdit_->setReadOnly(true);
        customerBalanceEdit_->setReadOnly(true);
    }
    else
    {
        customerExists_ = false;
        customerStatusLabel_->setObjectName("statusLabelNew");
        customerStatusLabel_->style()->unpolish(customerStatusLabel_);
        customerStatusLabel_->style()->polish(customerStatusLabel_);
        customerStatusLabel_->setText("New customer");
        customerNameEdit_->clear();
        customerPhoneEdit_->clear();
        customerAddressEdit_->clear();
        customerBalanceEdit_->clear();

        customerNameEdit_->setReadOnly(false);
        customerPhoneEdit_->setReadOnly(false);
        customerAddressEdit_->setReadOnly(false);
        customerBalanceEdit_->setReadOnly(false);
    }
}

bool CashierWindow::validateCustomerForm() const
{
    return !customerNameEdit_->text().trimmed().isEmpty() &&
           !customerPhoneEdit_->text().trimmed().isEmpty() &&
           !customerAddressEdit_->text().trimmed().isEmpty() &&
           !customerBalanceEdit_->text().trimmed().isEmpty();
}

bool CashierWindow::buildCustomerFromForm(Customer &customer) const
{
    bool ok = false;
    const int customerId = customerIdEdit_->text().toInt(&ok);
    if (!ok || customerId <= 0)
    {
        return false;
    }

    const QString name = customerNameEdit_->text().trimmed();
    const QString phone = customerPhoneEdit_->text().trimmed();
    const QString address = customerAddressEdit_->text().trimmed();
    const double balance = customerBalanceEdit_->text().toDouble(&ok);

    if (name.isEmpty() || phone.isEmpty() || address.isEmpty() || !ok)
    {
        return false;
    }

    customer.setCustomerID(customerId);
    customer.setCustomerName(name.toStdString());
    customer.setPhone(phone.toStdString());
    customer.setAddress(address.toStdString());
    customer.setBalance(balance);
    return true;
}

void CashierWindow::checkout()
{
    if (cartItems_.empty())
    {
        QMessageBox::warning(this, "Checkout", "Cart is empty.");
        return;
    }

    bool ok = false;
    const int customerId = customerIdEdit_->text().toInt(&ok);
    if (!ok || customerId <= 0)
    {
        QMessageBox::warning(this, "Checkout", "Enter a valid customer ID.");
        return;
    }

    Customer customer;
    if (customerExists_)
    {
        if (!service_.getCustomerById(customerId, customer))
        {
            QMessageBox::warning(this, "Checkout", "Customer not found.");
            return;
        }
    }
    else
    {
        if (!validateCustomerForm())
        {
            QMessageBox::warning(this, "Checkout", "Fill all customer fields.");
            return;
        }

        if (!buildCustomerFromForm(customer))
        {
            QMessageBox::warning(this, "Checkout", "Invalid customer data.");
            return;
        }
    }

    double grandTotal = 0.0;
    for (const auto &item : cartItems_)
    {
        grandTotal += item.totalPrice;
    }

    std::vector<Medicine> latestMedicines;
    latestMedicines.reserve(cartItems_.size());

    for (const auto &item : cartItems_)
    {
        Medicine medicine;
        if (!service_.getMedicineById(item.medicine.getMedicineID(), medicine))
        {
            QMessageBox::warning(this, "Checkout", "Failed to load medicine data.");
            return;
        }

        if (service_.isMedicineExpired(medicine))
        {
            QMessageBox::warning(this, "Checkout", "Expired medicine detected in cart.");
            return;
        }

        if (item.quantity > medicine.getQuantity())
        {
            QMessageBox::warning(this, "Checkout", "Insufficient stock for a medicine in cart.");
            return;
        }

        latestMedicines.push_back(medicine);
    }

    const std::string saleDate = service_.getCurrentDate();
    int nextSaleId = service_.getNextSaleId();
    const int receiptId = nextSaleId;

    InvoiceData invoice;
    invoice.receiptId = receiptId;
    invoice.date = saleDate;
    invoice.customerId = customerId;
    invoice.customerName = customer.getCustomerName();
    invoice.grandTotal = 0.0;

    for (size_t i = 0; i < cartItems_.size(); ++i)
    {
        const auto &item = cartItems_[i];
        const auto &medicine = latestMedicines[i];

        Sales sale;
        sale.setSaleID(nextSaleId++);
        sale.setMedicineID(medicine.getMedicineID());
        sale.setMedicineName(medicine.getMedicineName());
        sale.setCustomerName(customer.getCustomerName());
        sale.setQuantity(item.quantity);
        sale.setUnitPrice(item.unitPrice);
        sale.setTotalPrice(item.totalPrice);
        sale.setSaleDate(saleDate);

        if (!service_.insertSale(sale))
        {
            QMessageBox::warning(this, "Checkout", "Failed to save sale record.");
            return;
        }

        const int remaining = medicine.getQuantity() - item.quantity;
        if (!service_.updateMedicineQuantity(medicine.getMedicineID(), remaining))
        {
            QMessageBox::warning(this, "Checkout", "Failed to update medicine stock.");
            return;
        }

        InvoiceLineItem line;
        line.medicineId = medicine.getMedicineID();
        line.medicineName = medicine.getMedicineName();
        line.category = medicine.getCategory();
        line.quantity = item.quantity;
        line.unitPrice = item.unitPrice;
        line.totalPrice = item.totalPrice;
        invoice.items.push_back(line);
        invoice.grandTotal += item.totalPrice;
    }

    if (customerExists_)
    {
        const double newBalance = customer.getBalance() + grandTotal;
        if (!service_.updateCustomerBalance(customerId, newBalance))
        {
            QMessageBox::warning(this, "Checkout", "Failed to update customer balance.");
            return;
        }
    }
    else
    {
        const double newBalance = customer.getBalance() + grandTotal;
        customer.setBalance(newBalance);
        if (!service_.insertCustomer(customer))
        {
            QMessageBox::warning(this, "Checkout", "Failed to create customer.");
            return;
        }
        customerExists_ = true;
    }

    InvoiceDialog dialog(invoice, this);
    dialog.exec();

    clearCart();
    updateTotals();

    Customer updatedCustomer;
    if (service_.getCustomerById(customerId, updatedCustomer))
    {
        customerNameEdit_->setText(QString::fromStdString(updatedCustomer.getCustomerName()));
        customerPhoneEdit_->setText(QString::fromStdString(updatedCustomer.getPhone()));
        customerAddressEdit_->setText(QString::fromStdString(updatedCustomer.getAddress()));
        customerBalanceEdit_->setText(QString::number(updatedCustomer.getBalance(), 'f', 2));
    }

    if (!medicineSearchEdit_->text().trimmed().isEmpty())
    {
        const auto medicines = service_.searchMedicinesByName(medicineSearchEdit_->text().trimmed().toStdString());
        populateMedicineTable(medicines);
    }

    QMessageBox::information(this, "Checkout", "Checkout completed successfully.");
}
