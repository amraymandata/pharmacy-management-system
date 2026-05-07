#include "ui/MainWindow.h"

#include "ui/AboutWindow.h"
#include "ui/CashierWindow.h"
#include "ui/CustomerWindow.h"
#include "ui/MedicineWindow.h"
#include "ui/PharmacyTheme.h"

#include <QDateTime>
#include <QFont>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QSizePolicy>
#include <QTimer>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Pharmacy Management System");
    setMinimumSize(820, 560);
    resize(960, 640);

    /* ── central widget ──────────────────────────────────── */
    auto *central = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(28, 24, 28, 24);
    mainLayout->setSpacing(20);

    /* ── header ──────────────────────────────────────────── */
    QPushButton *backButton = nullptr;
    auto *header = PharmacyTheme::createPageHeader(
        "Pharmacy Management System",
        "Inventory, sales & customer dashboard",
        backButton,
        false /* no back button on main window */);

    /* make logo clickable for About window */
    auto *headerLayout = qobject_cast<QHBoxLayout *>(header->layout());
    if (headerLayout && headerLayout->count() > 0)
    {
        auto *logoBadge = qobject_cast<QPushButton *>(headerLayout->itemAt(0)->widget());
        if (logoBadge)
        {
            connect(logoBadge, &QPushButton::clicked, this, &MainWindow::openAbout);
        }
    }

    /* date/time label placed in header right side */
    dateTimeLabel_ = new QLabel(header);
    dateTimeLabel_->setObjectName("dateTimeLabel");
    if (headerLayout)
    {
        headerLayout->addWidget(dateTimeLabel_);
    }

    PharmacyTheme::applyHeaderShadow(header);

    /* live clock */
    clockTimer_ = new QTimer(this);
    connect(clockTimer_, &QTimer::timeout, this, &MainWindow::updateDateTime);
    clockTimer_->start(1000);
    updateDateTime();

    /* ── content card ────────────────────────────────────── */
    auto *contentCard = new QFrame(central);
    contentCard->setObjectName("contentCard");
    auto *contentLayout = new QVBoxLayout(contentCard);
    contentLayout->setContentsMargins(28, 28, 28, 28);
    contentLayout->setSpacing(20);

    /* welcome text */
    auto *welcomeLabel = new QLabel("Welcome! Choose a module to get started.", contentCard);
    welcomeLabel->setObjectName("subtitleLabel");
    welcomeLabel->setAlignment(Qt::AlignCenter);
    QFont welcomeFont("Segoe UI", 11);
    welcomeLabel->setFont(welcomeFont);

    /* ── 3-card grid ─────────────────────────────────────── */
    auto *cardGrid = new QHBoxLayout();
    cardGrid->setSpacing(18);

    /* helper: colored circular icon badge */
    auto createIconBadge = [](const QString &letter, const QString &bgColor) -> QLabel * {
        auto *badge = new QLabel(letter);
        badge->setFixedSize(48, 48);
        badge->setAlignment(Qt::AlignCenter);
        QFont badgeFont("Segoe UI", 14, QFont::Bold);
        badge->setFont(badgeFont);
        badge->setStyleSheet(
            QString("background: %1; color: #FFFFFF; border-radius: 24px;"
                    " font-size: 14pt; font-weight: 700;").arg(bgColor));
        return badge;
    };

    /* helper lambda to create a nav card */
    auto createNavCard = [&](const QString &iconLetter, const QString &iconColor,
                             const QString &title, const QString &desc,
                             QPushButton *&btn) -> QFrame * {
        auto *card = new QFrame();
        card->setObjectName("navCard");
        card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        card->setMinimumSize(200, 200);
        card->setCursor(Qt::PointingHandCursor);

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(22, 24, 22, 20);
        layout->setSpacing(10);

        auto *iconBadge = createIconBadge(iconLetter, iconColor);

        auto *titleLabel = new QLabel(title, card);
        titleLabel->setObjectName("cardTitle");

        auto *descLabel = new QLabel(desc, card);
        descLabel->setObjectName("cardDesc");
        descLabel->setWordWrap(true);

        btn = new QPushButton("Open  \xe2\x86\x92", card);
        btn->setObjectName("navOpenButton");
        btn->setCursor(Qt::PointingHandCursor);

        layout->addWidget(iconBadge);
        layout->addWidget(titleLabel);
        layout->addWidget(descLabel);
        layout->addStretch();
        layout->addWidget(btn);

        return card;
    };

    auto *medCard = createNavCard(
        "Rx", "#3B82F6", "Medicines",
        "Manage your medicine catalog, pricing, stock levels and expiry tracking.",
        medicinesButton_);

    auto *custCard = createNavCard(
        "Cx", "#8B5CF6", "Customers",
        "Customer profiles, balances, contact information and purchase history.",
        customersButton_);

    auto *cashCard = createNavCard(
        "$", "#059669", "Cashier",
        "Point-of-sale terminal for quick billing, cart management and invoicing.",
        cashierButton_);

    cardGrid->addWidget(medCard);
    cardGrid->addWidget(custCard);
    cardGrid->addWidget(cashCard);

    contentLayout->addWidget(welcomeLabel);
    contentLayout->addLayout(cardGrid, 1);

    PharmacyTheme::applyCardShadow(contentCard);

    /* ── assemble ────────────────────────────────────────── */
    mainLayout->addWidget(header);
    mainLayout->addWidget(contentCard, 1);
    setCentralWidget(central);

    /* ── fade-in animation ───────────────────────────────── */
    setWindowOpacity(0.0);
    auto *fadeIn = new QPropertyAnimation(this, "windowOpacity", this);
    fadeIn->setDuration(400);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);

    /* ── connections ─────────────────────────────────────── */
    connect(medicinesButton_, &QPushButton::clicked, this, &MainWindow::openMedicines);
    connect(customersButton_, &QPushButton::clicked, this, &MainWindow::openCustomers);
    connect(cashierButton_, &QPushButton::clicked, this, &MainWindow::openCashier);

    /* connect logo click to about */
    if (headerLayout && headerLayout->count() > 0)
    {
        auto *logoBadge = qobject_cast<QLabel *>(headerLayout->itemAt(0)->widget());
        if (logoBadge)
        {
            connect(logoBadge, &QLabel::linkActivated, this, &MainWindow::openAbout);
            /* use mouse press event instead */
            connect(logoBadge, &QLabel::customContextMenuRequested, this, [this]() {
                this->openAbout();
            });
        }
    }
}

void MainWindow::openMedicines()
{
    MedicineWindow window(this);
    window.exec();
}

void MainWindow::openCustomers()
{
    CustomerWindow window(this);
    window.exec();
}

void MainWindow::openCashier()
{
    CashierWindow cashierWindow(this);
    cashierWindow.exec();
}

void MainWindow::openAbout()
{
    AboutWindow aboutWindow(this);
    aboutWindow.exec();
}

void MainWindow::updateDateTime()
{
    dateTimeLabel_->setText(
        QDateTime::currentDateTime().toString("ddd, MMM d yyyy  •  hh:mm AP"));
}
