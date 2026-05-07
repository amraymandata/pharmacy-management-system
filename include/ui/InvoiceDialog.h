#pragma once

#include <QDialog>

#include "ui/CashierService.h"

class QTextEdit;
class QPushButton;

class InvoiceDialog : public QDialog
{
    Q_OBJECT

public:
    explicit InvoiceDialog(const InvoiceData &data, QWidget *parent = nullptr);

private:
    QString formatInvoice(const InvoiceData &data) const;

    QTextEdit *invoiceView_;
    QPushButton *closeButton_;
};
