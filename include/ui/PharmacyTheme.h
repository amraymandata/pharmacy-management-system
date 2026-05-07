#pragma once

#include <QString>

class QGraphicsDropShadowEffect;
class QPushButton;
class QTableWidget;
class QWidget;

namespace PharmacyTheme
{

/* ── colour tokens ────────────────────────────────────── */
inline constexpr const char *Primary      = "#3B82F6";
inline constexpr const char *Hover        = "#2563EB";
inline constexpr const char *Background   = "#F4F9FF";
inline constexpr const char *Card         = "#FFFFFF";
inline constexpr const char *Border       = "#BFDBFE";
inline constexpr const char *Text         = "#0F172A";
inline constexpr const char *SecondaryTxt = "#64748B";
inline constexpr const char *Success      = "#22C55E";
inline constexpr const char *Danger       = "#EF4444";

/* ── global stylesheet applied once in main.cpp ───────── */
QString globalStyleSheet();

/* ── shadow helpers ───────────────────────────────────── */
void applyHeaderShadow(QWidget *header);
void applyCardShadow(QWidget *card);

/* ── standard page header factory ─────────────────────── */
/*  Creates:  [Logo] Title / Subtitle  ............  [Back]
 *  If showBack == false the back button is hidden.
 *  Caller owns the returned widget; backButton ptr is set. */
QWidget *createPageHeader(const QString &title,
                          const QString &subtitle,
                          QPushButton *&backButton,
                          bool showBack = true);

/* ── table configuration ──────────────────────────────── */
void configureTable(QTableWidget *table,
                    const QStringList &headers);

/* ── logo path resolver ───────────────────────────────── */
QString resolveLogoPath();

} // namespace PharmacyTheme
