#include "ui/AboutWindow.h"
#include "ui/PharmacyTheme.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QFont>
#include <QFrame>
#include <QScrollArea>
#include <QPropertyAnimation>
#include <QPushButton>

AboutWindow::AboutWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("About Pharmacy Management System");
    setMinimumSize(700, 600);
    resize(800, 700);
    setModal(true);

    setupUI();

    /* fade-in animation */
    setWindowOpacity(0.0);
    auto *fadeIn = new QPropertyAnimation(this, "windowOpacity", this);
    fadeIn->setDuration(300);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
}

void AboutWindow::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(28, 28, 28, 28);
    mainLayout->setSpacing(20);

    /* ── header with logo ────────────────────────────────── */
    auto *headerFrame = new QFrame(this);
    headerFrame->setObjectName("contentCard");
    auto *headerLayout = new QHBoxLayout(headerFrame);
    headerLayout->setContentsMargins(20, 20, 20, 20);
    headerLayout->setSpacing(16);

    /* logo */
    auto *logoBadge = new QLabel(headerFrame);
    logoBadge->setObjectName("logoBadge");
    logoBadge->setFixedSize(80, 80);
    logoBadge->setAlignment(Qt::AlignCenter);
    QPixmap logo(PharmacyTheme::resolveLogoPath());
    if (!logo.isNull())
    {
        logoBadge->setPixmap(
            logo.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    else
    {
        logoBadge->setText("RX");
        logoBadge->setStyleSheet(
            "background: #3B82F6; color: #FFFFFF; border-radius: 40px;"
            " font-size: 28pt; font-weight: 700;");
    }

    auto *titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(4);

    auto *titleLabel = new QLabel("Pharmacy Management System", headerFrame);
    titleLabel->setObjectName("titleLabel");
    QFont titleFont("Segoe UI", 16, QFont::Bold);
    titleLabel->setFont(titleFont);

    auto *subtitleLabel = new QLabel("Version 1.0.0", headerFrame);
    subtitleLabel->setObjectName("subtitleLabel");

    titleLayout->addWidget(titleLabel);
    titleLayout->addWidget(subtitleLabel);

    headerLayout->addWidget(logoBadge);
    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();

    PharmacyTheme::applyCardShadow(headerFrame);

    /* ── description ─────────────────────────────────────── */
    auto *descLabel = new QLabel(
        "A modern pharmacy management system for inventory, sales, and customer management.",
        this);
    descLabel->setObjectName("subtitleLabel");
    descLabel->setWordWrap(true);
    descLabel->setAlignment(Qt::AlignCenter);

    /* ── team section ────────────────────────────────────── */
    auto *teamFrame = new QFrame(this);
    teamFrame->setObjectName("contentCard");
    auto *teamLayout = new QVBoxLayout(teamFrame);
    teamLayout->setContentsMargins(20, 20, 20, 20);
    teamLayout->setSpacing(12);

    auto *teamTitleLabel = new QLabel("Development Team", teamFrame);
    teamTitleLabel->setObjectName("cardTitle");
    QFont teamTitleFont("Segoe UI", 13, QFont::Bold);
    teamTitleLabel->setFont(teamTitleFont);

    const QStringList teamMembers = {
        "Amr Ayman",
        "Amr Khaled",
        "Faris Ragai",
        "Ziad Gomaa",
        "Ahmed Khaled"
    };

    teamLayout->addWidget(teamTitleLabel);

    for (const QString &member : teamMembers)
    {
        auto *memberLabel = new QLabel(member, teamFrame);
        memberLabel->setObjectName("subtitleLabel");
        QFont memberFont("Segoe UI", 11);
        memberLabel->setFont(memberFont);
        memberLabel->setStyleSheet(
            "color: #3B82F6; font-weight: 600; padding: 4px 0px;");
        teamLayout->addWidget(memberLabel);
    }

    teamLayout->addStretch();

    PharmacyTheme::applyCardShadow(teamFrame);

    /* ── assemble ────────────────────────────────────────── */
    mainLayout->addWidget(headerFrame);
    mainLayout->addWidget(descLabel);
    mainLayout->addWidget(teamFrame, 1);

    /* close button */
    auto *closeButton = new QPushButton("Close", this);
    closeButton->setObjectName("primaryButton");
    closeButton->setMaximumWidth(150);
    closeButton->setCursor(Qt::PointingHandCursor);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    auto *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);

    mainLayout->addLayout(buttonLayout);
}
