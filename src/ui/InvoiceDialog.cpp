#include "ui/InvoiceDialog.h"

#include "ui/PharmacyTheme.h"

#include <QFontDatabase>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

InvoiceDialog::InvoiceDialog(const InvoiceData &data, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Sale Invoice");
    setMinimumSize(620, 520);
    resize(680, 560);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(14);

    /* ── header ──────────────────────────────────────────── */
    QPushButton *backBtn = nullptr;
    auto *header = PharmacyTheme::createPageHeader(
        "Sale Invoice",
        QString("Receipt #%1").arg(data.receiptId),
        backBtn,
        false /* no back button on invoice */);
    PharmacyTheme::applyHeaderShadow(header);

    /* ── invoice content ─────────────────────────────────── */
    invoiceView_ = new QTextEdit(this);
    invoiceView_->setReadOnly(true);
    invoiceView_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    invoiceView_->setText(formatInvoice(data));

    /* ── close button ────────────────────────────────────── */
    closeButton_ = new QPushButton("Close", this);
    closeButton_->setObjectName("primaryButton");
    closeButton_->setCursor(Qt::PointingHandCursor);
    connect(closeButton_, &QPushButton::clicked, this, &QDialog::accept);

    mainLayout->addWidget(header);
    mainLayout->addWidget(invoiceView_, 1);
    mainLayout->addWidget(closeButton_);

    /* ── fade in ─────────────────────────────────────────── */
    setWindowOpacity(0.0);
    auto *fadeIn = new QPropertyAnimation(this, "windowOpacity", this);
    fadeIn->setDuration(300);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
}

QString InvoiceDialog::formatInvoice(const InvoiceData &data) const
{
    QString output;
    output += "========================================\n";
    output += "            SALE INVOICE\n";
    output += "========================================\n";
    output += QString("Receipt ID    : %1\n").arg(data.receiptId);
    output += QString("Date          : %1\n\n").arg(QString::fromStdString(data.date));

    output += "Customer Info\n";
    output += "----------------------------------------\n";
    output += QString("Customer ID   : %1\n").arg(data.customerId);
    output += QString("Customer Name : %1\n\n").arg(QString::fromStdString(data.customerName));

    output += "Items\n";
    output += "----------------------------------------\n";
    output += "ID   Name           Category       Qty   Unit     Total\n";
    output += "----------------------------------------\n";

    for (const auto &item : data.items)
    {
        QString name = QString::fromStdString(item.medicineName);
        QString category = QString::fromStdString(item.category);
        if (name.size() > 14)
        {
            name = name.left(14);
        }
        if (category.size() > 13)
        {
            category = category.left(13);
        }
        output += QString("%1  %2  %3  %4  %5  %6\n")
                      .arg(item.medicineId, 4)
                      .arg(name.leftJustified(14, ' '))
                      .arg(category.leftJustified(13, ' '))
                      .arg(item.quantity, 3)
                      .arg(item.unitPrice, 7, 'f', 2)
                      .arg(item.totalPrice, 7, 'f', 2);
    }

    output += "----------------------------------------\n";
    output += QString("Grand Total   : %1\n").arg(data.grandTotal, 0, 'f', 2);
    output += "========================================\n";
    output += "Thank You\n";
    output += "========================================\n";

    return output;
}
