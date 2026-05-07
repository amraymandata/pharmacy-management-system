#include "ui/PharmacyTheme.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QFont>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QTableWidget>
#include <QVBoxLayout>

namespace PharmacyTheme
{

/* ------------------------------------------------------------------ */
/*  Logo path                                                          */
/* ------------------------------------------------------------------ */
QString resolveLogoPath()
{
    const QDir appDir(QCoreApplication::applicationDirPath());
    const QString candidate = appDir.filePath("../carrot_syringe_logo.png");
    if (QFileInfo::exists(candidate))
    {
        return candidate;
    }
    return QStringLiteral("carrot_syringe_logo.png");
}

/* ------------------------------------------------------------------ */
/*  Global Stylesheet                                                  */
/* ------------------------------------------------------------------ */
QString globalStyleSheet()
{
    return QStringLiteral(
        /* ── window backgrounds ─────────────────────────────── */
        "QMainWindow, QDialog { background: #F4F9FF; }"

        /* ── header card ────────────────────────────────────── */
        "#headerCard {"
        "  background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "              stop:0 #DBEAFE, stop:1 #EFF6FF);"
        "  border: 1px solid #BFDBFE;"
        "  border-radius: 16px;"
        "}"

        /* ── logo badge ─────────────────────────────────────── */
        "#logoBadge {"
        "  background: #FFFFFF;"
        "  border-radius: 12px;"
        "  border: 1px solid #BFDBFE;"
        "}"

        /* ── titles ─────────────────────────────────────────── */
        "#titleLabel  { color: #0F172A; letter-spacing: 0.3px; }"
        "#subtitleLabel { color: #64748B; font-size: 10pt; }"

        /* ── content card ───────────────────────────────────── */
        "#contentCard {"
        "  background: #FFFFFF;"
        "  border: 1px solid #BFDBFE;"
        "  border-radius: 16px;"
        "}"

        /* ── section cards (used in cashier) ─────────────────── */
        "#sectionCard {"
        "  background: #FFFFFF;"
        "  border: 1px solid #E2E8F0;"
        "  border-radius: 14px;"
        "}"

        /* ── navigation cards (main window) ──────────────────── */
        "#navCard {"
        "  background: #FFFFFF;"
        "  border: 1px solid #BFDBFE;"
        "  border-radius: 16px;"
        "}"
        "#navCard:hover {"
        "  border: 1px solid #3B82F6;"
        "  background: #F0F7FF;"
        "}"

        /* ── tab widget ─────────────────────────────────────── */
        "QTabWidget::pane {"
        "  border: 1px solid #BFDBFE;"
        "  border-radius: 12px;"
        "  background: #FFFFFF;"
        "  margin-top: -1px;"
        "}"
        "QTabBar::tab {"
        "  background: #EFF6FF;"
        "  padding: 9px 20px;"
        "  border-top-left-radius: 10px;"
        "  border-top-right-radius: 10px;"
        "  margin-right: 4px;"
        "  color: #0F172A;"
        "  font-weight: 500;"
        "  font-size: 10pt;"
        "  min-width: 70px;"
        "}"
        "QTabBar::tab:selected {"
        "  background: #3B82F6;"
        "  color: #FFFFFF;"
        "  font-weight: 600;"
        "}"
        "QTabBar::tab:hover:!selected {"
        "  background: #DBEAFE;"
        "}"

        /* ── group box (cashier sections) ───────────────────── */
        "QGroupBox {"
        "  border: 1px solid #E2E8F0;"
        "  border-radius: 14px;"
        "  margin-top: 18px;"
        "  padding-top: 18px;"
        "  background: #FFFFFF;"
        "  font-size: 10pt;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  left: 16px;"
        "  padding: 2px 10px;"
        "  color: #1E3A8A;"
        "  font-weight: 600;"
        "  font-size: 10.5pt;"
        "}"

        /* ── labels ─────────────────────────────────────────── */
        "QLabel { color: #0F172A; }"
        "#sectionTitle {"
        "  color: #1E3A8A;"
        "  font-size: 11pt;"
        "  font-weight: 600;"
        "}"

        /* ── line edit ──────────────────────────────────────── */
        "QLineEdit {"
        "  background: #FFFFFF;"
        "  border: 1.5px solid #BFDBFE;"
        "  border-radius: 10px;"
        "  padding: 9px 12px;"
        "  color: #0F172A;"
        "  font-size: 10pt;"
        "  selection-background-color: #BFDBFE;"
        "}"
        "QLineEdit:focus {"
        "  border: 1.5px solid #3B82F6;"
        "  background: #FAFEFF;"
        "}"
        "QLineEdit:read-only {"
        "  background: #F1F5F9;"
        "  color: #64748B;"
        "}"

        /* ── spin box ───────────────────────────────────────── */
        "QSpinBox {"
        "  background: #FFFFFF;"
        "  border: 1.5px solid #BFDBFE;"
        "  border-radius: 10px;"
        "  padding: 8px 10px;"
        "  color: #0F172A;"
        "  font-size: 10pt;"
        "}"
        "QSpinBox:focus { border: 1.5px solid #3B82F6; }"

        /* ── tables ─────────────────────────────────────────── */
        "QTableWidget {"
        "  background: #FFFFFF;"
        "  alternate-background-color: #F8FBFF;"
        "  gridline-color: transparent;"
        "  border-radius: 12px;"
        "  border: 1px solid #E2E8F0;"
        "  color: #0F172A;"
        "  font-size: 9.5pt;"
        "  outline: none;"
        "}"
        "QTableWidget::item {"
        "  padding: 6px 10px;"
        "  border-bottom: 1px solid #F1F5F9;"
        "}"
        "QTableWidget::item:selected {"
        "  background: #DBEAFE;"
        "  color: #0F172A;"
        "}"
        "QTableWidget::item:hover {"
        "  background: #EFF6FF;"
        "}"
        "QHeaderView::section {"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "              stop:0 #EFF6FF, stop:1 #DBEAFE);"
        "  color: #1E3A8A;"
        "  padding: 10px 8px;"
        "  border: none;"
        "  border-bottom: 2px solid #BFDBFE;"
        "  font-weight: 600;"
        "  font-size: 9.5pt;"
        "}"

        /* ── scroll bars ────────────────────────────────────── */
        "QScrollBar:vertical {"
        "  background: #F4F9FF;"
        "  width: 10px;"
        "  border-radius: 5px;"
        "  margin: 2px;"
        "}"
        "QScrollBar::handle:vertical {"
        "  background: #BFDBFE;"
        "  border-radius: 4px;"
        "  min-height: 30px;"
        "}"
        "QScrollBar::handle:vertical:hover { background: #93C5FD; }"
        "QScrollBar::add-line:vertical,"
        "QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar:horizontal {"
        "  background: #F4F9FF;"
        "  height: 10px;"
        "  border-radius: 5px;"
        "  margin: 2px;"
        "}"
        "QScrollBar::handle:horizontal {"
        "  background: #BFDBFE;"
        "  border-radius: 4px;"
        "  min-width: 30px;"
        "}"
        "QScrollBar::handle:horizontal:hover { background: #93C5FD; }"
        "QScrollBar::add-line:horizontal,"
        "QScrollBar::sub-line:horizontal { width: 0; }"

        /* ── scroll area (cashier) ──────────────────────────── */
        "QScrollArea { background: transparent; border: none; }"
        "QScrollArea > QWidget > QWidget { background: transparent; }"

        /* ── text edit (invoice) ─────────────────────────────── */
        "QTextEdit {"
        "  background: #FFFFFF;"
        "  color: #0F172A;"
        "  border-radius: 12px;"
        "  padding: 14px;"
        "  border: 1px solid #E2E8F0;"
        "  font-size: 10pt;"
        "}"

        /* ── buttons ────────────────────────────────────────── */
        "QPushButton {"
        "  border-radius: 10px;"
        "  padding: 10px 18px;"
        "  font-size: 10pt;"
        "  font-weight: 600;"
        "  border: 1px solid transparent;"
        "}"

        "QPushButton#primaryButton {"
        "  background: #3B82F6;"
        "  color: #FFFFFF;"
        "  border: 1px solid #2563EB;"
        "}"
        "QPushButton#primaryButton:hover {"
        "  background: #2563EB;"
        "}"
        "QPushButton#primaryButton:pressed {"
        "  background: #1D4ED8;"
        "}"

        "QPushButton#accentButton {"
        "  background: #EFF6FF;"
        "  color: #1E3A8A;"
        "  border: 1px solid #BFDBFE;"
        "}"
        "QPushButton#accentButton:hover {"
        "  background: #DBEAFE;"
        "}"

        "QPushButton#dangerButton {"
        "  background: #FEF2F2;"
        "  color: #DC2626;"
        "  border: 1px solid #FECACA;"
        "}"
        "QPushButton#dangerButton:hover {"
        "  background: #FEE2E2;"
        "  color: #B91C1C;"
        "}"

        "QPushButton#successButton {"
        "  background: #22C55E;"
        "  color: #FFFFFF;"
        "  border: 1px solid #16A34A;"
        "}"
        "QPushButton#successButton:hover {"
        "  background: #16A34A;"
        "}"

        "QPushButton#ghostButton {"
        "  background: #FFFFFF;"
        "  color: #0F172A;"
        "  border: 1px solid #E2E8F0;"
        "}"
        "QPushButton#ghostButton:hover {"
        "  background: #F8FAFC;"
        "}"

        "QPushButton#backButton {"
        "  background: #FFFFFF;"
        "  color: #1E3A8A;"
        "  border: 1px solid #BFDBFE;"
        "  padding: 8px 16px;"
        "  font-size: 9.5pt;"
        "  border-radius: 10px;"
        "}"
        "QPushButton#backButton:hover {"
        "  background: #DBEAFE;"
        "}"

        "QPushButton#navOpenButton {"
        "  background: #3B82F6;"
        "  color: #FFFFFF;"
        "  border: 1px solid #2563EB;"
        "  padding: 10px 20px;"
        "  font-size: 10pt;"
        "}"
        "QPushButton#navOpenButton:hover {"
        "  background: #2563EB;"
        "}"

        /* ── message box ────────────────────────────────────── */
        "QMessageBox { background: #F4F9FF; }"
        "QMessageBox QLabel { color: #0F172A; font-size: 10pt; }"
        "QMessageBox QPushButton {"
        "  background: #3B82F6;"
        "  color: #FFFFFF;"
        "  border: 1px solid #2563EB;"
        "  border-radius: 8px;"
        "  padding: 6px 18px;"
        "  min-width: 70px;"
        "}"
        "QMessageBox QPushButton:hover { background: #2563EB; }"

        /* ── form labels ────────────────────────────────────── */
        "#formLabel {"
        "  color: #334155;"
        "  font-size: 9.5pt;"
        "  font-weight: 500;"
        "}"

        /* ── total label ────────────────────────────────────── */
        "#totalLabel {"
        "  color: #1E3A8A;"
        "  font-size: 13pt;"
        "  font-weight: 700;"
        "}"

        /* ── status labels ──────────────────────────────────── */
        "#statusLabelOk {"
        "  color: #16A34A;"
        "  font-weight: 600;"
        "}"
        "#statusLabelNew {"
        "  color: #D97706;"
        "  font-weight: 600;"
        "}"

        /* ── date/time label ────────────────────────────────── */
        "#dateTimeLabel {"
        "  color: #64748B;"
        "  font-size: 9.5pt;"
        "  font-weight: 500;"
        "}"

        /* ── card icon ──────────────────────────────────────── */
        "#cardIcon {"
        "  font-size: 28pt;"
        "  padding: 0px;"
        "}"
        "#cardTitle {"
        "  color: #0F172A;"
        "  font-size: 13pt;"
        "  font-weight: 700;"
        "}"
        "#cardDesc {"
        "  color: #64748B;"
        "  font-size: 9pt;"
        "}"
    );
}

/* ------------------------------------------------------------------ */
/*  Shadow helpers                                                     */
/* ------------------------------------------------------------------ */
void applyHeaderShadow(QWidget *header)
{
    auto *shadow = new QGraphicsDropShadowEffect(header);
    shadow->setBlurRadius(20.0);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(30, 58, 138, 30));
    header->setGraphicsEffect(shadow);
}

void applyCardShadow(QWidget *card)
{
    auto *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(24.0);
    shadow->setOffset(0, 6);
    shadow->setColor(QColor(59, 130, 246, 25));
    card->setGraphicsEffect(shadow);
}

/* ------------------------------------------------------------------ */
/*  Standard page header factory                                       */
/* ------------------------------------------------------------------ */
QWidget *createPageHeader(const QString &title,
                          const QString &subtitle,
                          QPushButton *&backButton,
                          bool showBack)
{
    auto *header = new QFrame();
    header->setObjectName("headerCard");
    header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(18, 12, 18, 12);
    headerLayout->setSpacing(14);

    /* logo badge (clickable button for About) */
    auto *logoBadge = new QPushButton(header);
    logoBadge->setObjectName("logoBadge");
    logoBadge->setFixedSize(44, 44);
    logoBadge->setFlat(true);
    logoBadge->setCursor(Qt::PointingHandCursor);
    logoBadge->setToolTip("Click to view About & Credits");
    
    QPixmap logo(resolveLogoPath());
    if (!logo.isNull())
    {
        logoBadge->setIcon(QIcon(logo.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
        logoBadge->setIconSize(QSize(32, 32));
    }
    else
    {
        logoBadge->setText("RX");
    }

    /* title stack */
    auto *titleStack = new QVBoxLayout();
    titleStack->setSpacing(2);

    auto *titleLabel = new QLabel(title, header);
    titleLabel->setObjectName("titleLabel");
    QFont titleFont("Segoe UI", 15, QFont::Bold);
    titleLabel->setFont(titleFont);

    auto *subtitleLabel = new QLabel(subtitle, header);
    subtitleLabel->setObjectName("subtitleLabel");

    titleStack->addWidget(titleLabel);
    titleStack->addWidget(subtitleLabel);

    /* home button (replacing back) */
    backButton = new QPushButton(QStringLiteral("\xE2\x8F\xA0  Home"), header);
    backButton->setObjectName("backButton");
    backButton->setCursor(Qt::PointingHandCursor);
    backButton->setVisible(showBack);

    headerLayout->addWidget(logoBadge);
    headerLayout->addLayout(titleStack);
    headerLayout->addStretch();
    headerLayout->addWidget(backButton);

    return header;
}

/* ------------------------------------------------------------------ */
/*  Table configuration                                                */
/* ------------------------------------------------------------------ */
void configureTable(QTableWidget *table,
                    const QStringList &headers)
{
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);

    /* stretch all columns to fill width */
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setMinimumSectionSize(60);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    /* row settings */
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(44);
    table->verticalHeader()->setMinimumSectionSize(44);

    /* selection & edit */
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    /* visual */
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->setWordWrap(false);
    table->setMouseTracking(true);
    table->viewport()->setMouseTracking(true);

    /* focus frame off */
    table->setFocusPolicy(Qt::StrongFocus);
    table->setFrameShape(QFrame::NoFrame);

    /* size policy — table should expand to fill available space */
    table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    table->setMinimumHeight(180);
}

} // namespace PharmacyTheme
