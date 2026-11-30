// SPDX-License-Identifier: GPL-3.0-only
/*
 *  PakClient - Pakistan Emerald & Neon Glassmorphic Theme
 *  Copyright (C) 2026 Aniq Alam
 */
#include "PakClientGlassTheme.h"

#include <QObject>

QString PakClientGlassTheme::id()
{
    return "pakclient_glass";
}

QString PakClientGlassTheme::name()
{
    return QObject::tr("Pakistan Neon Glass");
}

QString PakClientGlassTheme::tooltip()
{
    return QObject::tr("Deep emerald glassmorphic theme — Pakistan green & neon accent by Aniq Alam");
}

bool PakClientGlassTheme::hasStyleSheet()
{
    return true;
}

double PakClientGlassTheme::fadeAmount()
{
    return 0.45;
}

QColor PakClientGlassTheme::fadeColor()
{
    return QColor(1, 10, 4);
}

QPalette PakClientGlassTheme::colorScheme()
{
    QPalette palette;
    palette.setColor(QPalette::Window,          QColor(4, 16, 8));
    palette.setColor(QPalette::WindowText,      QColor(230, 255, 235));
    palette.setColor(QPalette::Base,            QColor(3, 20, 9));
    palette.setColor(QPalette::AlternateBase,   QColor(6, 32, 14));
    palette.setColor(QPalette::ToolTipBase,     QColor(3, 22, 10));
    palette.setColor(QPalette::ToolTipText,     QColor(230, 255, 235));
    palette.setColor(QPalette::Text,            QColor(220, 255, 230));
    palette.setColor(QPalette::Button,          QColor(8, 44, 20));
    palette.setColor(QPalette::ButtonText,      QColor(220, 255, 230));
    palette.setColor(QPalette::BrightText,      QColor(57, 255, 20));
    palette.setColor(QPalette::Link,            QColor(0, 220, 150));
    palette.setColor(QPalette::LinkVisited,     QColor(0, 180, 120));
    palette.setColor(QPalette::Highlight,       QColor(0, 210, 100));
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    palette.setColor(QPalette::PlaceholderText, QColor(90, 140, 105));
    palette.setColor(QPalette::Mid,             QColor(30, 80, 45));
    palette.setColor(QPalette::Midlight,        QColor(50, 110, 65));
    palette.setColor(QPalette::Dark,            QColor(2, 12, 6));
    palette.setColor(QPalette::Shadow,          QColor(0, 0, 0));
    return fadeInactive(palette, fadeAmount(), fadeColor());
}

QString PakClientGlassTheme::appStyleSheet()
{
    return QStringLiteral(
        /* =================== GLOBAL =================== */
        "* { font-family: 'Segoe UI', 'Inter', sans-serif; }\n"
        "QMainWindow, QDialog, QWizard, QDockWidget {\n"
        "    background-color: #040f07;\n"
        "    color: #dcffe2;\n"
        "}\n"
        "QWidget { color: #dcffe2; }\n"
        "QWidget#centralWidget, QStackedWidget { background: transparent; }\n"

        /* =================== LEFT NAV RAIL =================== */
        "QToolBar#mainToolBar {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 #020e06, stop:0.6 #031509, stop:1 #020d06);\n"
        "    border: none;\n"
        "    border-right: 1px solid rgba(0,210,90,0.25);\n"
        "    spacing: 4px;\n"
        "    padding: 10px 5px;\n"
        "    min-width: 190px;\n"
        "    max-width: 210px;\n"
        "}\n"
        "QToolBar#mainToolBar QToolButton {\n"
        "    min-height: 40px;\n"
        "    padding: 8px 14px 8px 10px;\n"
        "    border-radius: 10px;\n"
        "    text-align: left;\n"
        "    font-size: 13px;\n"
        "    font-weight: 500;\n"
        "    margin: 1px 5px;\n"
        "    background: transparent;\n"
        "    border: 1px solid transparent;\n"
        "    color: #a8d4b2;\n"
        "}\n"
        "QToolBar#mainToolBar QToolButton:hover {\n"
        "    background: rgba(0,200,90,0.12);\n"
        "    border: 1px solid rgba(0,220,100,0.30);\n"
        "    color: #e8ffe8;\n"
        "}\n"
        "QToolBar#mainToolBar QToolButton:checked,\n"
        "QToolBar#mainToolBar QToolButton:pressed {\n"
        "    background: rgba(0,200,90,0.20);\n"
        "    border: 1px solid rgba(0,220,100,0.50);\n"
        "    color: #00ff6a;\n"
        "    font-weight: 700;\n"
        "}\n"

        /* =================== BOTTOM DOCK =================== */
        "QToolBar#instanceToolBar {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "        stop:0 rgba(3,20,10,0.98), stop:1 rgba(1,10,5,0.99));\n"
        "    border: none;\n"
        "    border-top: 1px solid rgba(0,200,90,0.28);\n"
        "    spacing: 10px;\n"
        "    padding: 8px 20px;\n"
        "    min-height: 58px;\n"
        "}\n"
        "QToolBar#instanceToolBar QToolButton {\n"
        "    min-height: 36px;\n"
        "    padding: 6px 16px;\n"
        "    border-radius: 9px;\n"
        "    font-size: 13px;\n"
        "    font-weight: 600;\n"
        "    color: #c0e8c8;\n"
        "    background: rgba(0,200,90,0.07);\n"
        "    border: 1px solid rgba(0,200,90,0.18);\n"
        "}\n"
        "QToolBar#instanceToolBar QToolButton:hover {\n"
        "    background: rgba(0,200,90,0.18);\n"
        "    border: 1px solid rgba(0,220,100,0.50);\n"
        "    color: #ffffff;\n"
        "}\n"

        /* =================== GENERIC TOOLBAR =================== */
        "QToolBar {\n"
        "    background: rgba(3,18,8,0.92);\n"
        "    border: none;\n"
        "    spacing: 6px;\n"
        "    padding: 4px 8px;\n"
        "}\n"
        "QToolBar::separator {\n"
        "    background: rgba(0,200,90,0.20);\n"
        "    width: 1px;\n"
        "    margin: 5px 4px;\n"
        "}\n"

        /* =================== TOOL BUTTONS =================== */
        "QToolButton {\n"
        "    background: rgba(0,200,90,0.06);\n"
        "    border: 1px solid rgba(0,200,90,0.18);\n"
        "    border-radius: 8px;\n"
        "    padding: 6px 12px;\n"
        "    color: #d0f0d8;\n"
        "    font-weight: 500;\n"
        "}\n"
        "QToolButton:hover {\n"
        "    background: rgba(0,200,90,0.18);\n"
        "    border: 1px solid rgba(0,220,100,0.55);\n"
        "    color: #ffffff;\n"
        "}\n"
        "QToolButton:pressed, QToolButton:checked {\n"
        "    background: rgba(0,200,90,0.28);\n"
        "    border: 1px solid #00e06a;\n"
        "    color: #ffffff;\n"
        "}\n"
        "QToolButton:disabled {\n"
        "    color: #3a5e42;\n"
        "    border: 1px solid rgba(255,255,255,0.03);\n"
        "    background: transparent;\n"
        "}\n"

        /* =================== LAUNCH / PRIMARY BUTTON =================== */
        "QToolButton[defaultAction=\"actionLaunchInstance\"],\n"
        "QToolButton#actionLaunchInstance {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 #00cc55, stop:1 #008a38);\n"
        "    color: #001c09;\n"
        "    font-weight: 800;\n"
        "    font-size: 14px;\n"
        "    border: none;\n"
        "    border-radius: 10px;\n"
        "    padding: 8px 22px;\n"
        "}\n"
        "QToolButton[defaultAction=\"actionLaunchInstance\"]:hover,\n"
        "QToolButton#actionLaunchInstance:hover {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 #33ff88, stop:1 #00c050);\n"
        "    color: #001005;\n"
        "}\n"
        "QToolButton[defaultAction=\"actionLaunchInstance\"]:pressed,\n"
        "QToolButton#actionLaunchInstance:pressed {\n"
        "    background: #007030;\n"
        "    color: #80ffb0;\n"
        "}\n"

        /* =================== PUSH BUTTONS =================== */
        "QPushButton {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "        stop:0 rgba(6,42,18,0.90), stop:1 rgba(3,24,10,0.95));\n"
        "    border: 1px solid rgba(0,200,90,0.25);\n"
        "    border-radius: 8px;\n"
        "    padding: 7px 18px;\n"
        "    color: #d8ffe0;\n"
        "    font-weight: 500;\n"
        "    font-size: 13px;\n"
        "}\n"
        "QPushButton:hover {\n"
        "    background: rgba(0,200,90,0.16);\n"
        "    border: 1px solid rgba(0,220,100,0.60);\n"
        "    color: #ffffff;\n"
        "}\n"
        "QPushButton:pressed {\n"
        "    background: rgba(0,200,90,0.28);\n"
        "    border: 1px solid #00cc55;\n"
        "    color: #ffffff;\n"
        "}\n"
        "QPushButton:default {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 rgba(0,180,80,0.30), stop:1 rgba(0,130,55,0.30));\n"
        "    border: 1px solid rgba(0,210,100,0.60);\n"
        "    color: #80ffb0;\n"
        "    font-weight: 700;\n"
        "}\n"
        "QPushButton:default:hover {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 rgba(0,200,90,0.42), stop:1 rgba(0,160,65,0.42));\n"
        "    border: 1px solid #00e070;\n"
        "    color: #ffffff;\n"
        "}\n"
        "QPushButton:disabled {\n"
        "    background: rgba(255,255,255,0.02);\n"
        "    border: 1px solid rgba(255,255,255,0.05);\n"
        "    color: #3a5542;\n"
        "}\n"

        /* =================== INPUTS =================== */
        "QLineEdit, QSpinBox, QDoubleSpinBox {\n"
        "    background: rgba(3,18,8,0.95);\n"
        "    border: 1px solid rgba(0,200,90,0.22);\n"
        "    border-radius: 7px;\n"
        "    padding: 6px 10px;\n"
        "    color: #e0ffe6;\n"
        "    selection-background-color: #008845;\n"
        "    selection-color: #dcffe2;\n"
        "    font-size: 13px;\n"
        "}\n"
        "QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus {\n"
        "    border: 1px solid rgba(0,220,100,0.70);\n"
        "    background: rgba(4,25,12,0.98);\n"
        "}\n"
        "QLineEdit:disabled {\n"
        "    background: rgba(2,12,6,0.70);\n"
        "    color: #3a5542;\n"
        "    border: 1px solid rgba(255,255,255,0.04);\n"
        "}\n"
        "QTextEdit, QPlainTextEdit {\n"
        "    background: rgba(3,18,8,0.95);\n"
        "    border: 1px solid rgba(0,200,90,0.20);\n"
        "    border-radius: 8px;\n"
        "    padding: 8px;\n"
        "    color: #e0ffe6;\n"
        "    selection-background-color: #008845;\n"
        "    selection-color: #dcffe2;\n"
        "}\n"

        /* =================== COMBO BOX =================== */
        "QComboBox {\n"
        "    background: rgba(3,18,8,0.95);\n"
        "    border: 1px solid rgba(0,200,90,0.22);\n"
        "    border-radius: 7px;\n"
        "    padding: 6px 10px;\n"
        "    color: #e0ffe6;\n"
        "    min-height: 28px;\n"
        "}\n"
        "QComboBox:hover { border: 1px solid rgba(0,220,100,0.50); }\n"
        "QComboBox:focus { border: 1px solid rgba(0,220,100,0.70); }\n"
        "QComboBox::drop-down {\n"
        "    subcontrol-origin: padding;\n"
        "    subcontrol-position: top right;\n"
        "    width: 24px;\n"
        "    border-left: 1px solid rgba(0,200,90,0.18);\n"
        "    border-radius: 0 7px 7px 0;\n"
        "}\n"
        "QComboBox QAbstractItemView {\n"
        "    background: rgba(3,18,8,0.98);\n"
        "    border: 1px solid rgba(0,200,90,0.35);\n"
        "    border-radius: 8px;\n"
        "    selection-background-color: rgba(0,200,90,0.25);\n"
        "    selection-color: #ffffff;\n"
        "    color: #dcffe2;\n"
        "    padding: 4px;\n"
        "    outline: none;\n"
        "}\n"

        /* =================== CHECKBOXES / RADIOS =================== */
        "QCheckBox, QRadioButton {\n"
        "    color: #c0e0c8;\n"
        "    spacing: 8px;\n"
        "    font-size: 13px;\n"
        "}\n"
        "QCheckBox:hover, QRadioButton:hover { color: #e8ffe8; }\n"
        "QCheckBox::indicator {\n"
        "    width: 16px; height: 16px;\n"
        "    border: 1px solid rgba(0,200,90,0.40);\n"
        "    border-radius: 4px;\n"
        "    background: rgba(3,18,8,0.90);\n"
        "}\n"
        "QCheckBox::indicator:checked {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "        stop:0 #00cc55, stop:1 #007a30);\n"
        "    border: 1px solid #00cc55;\n"
        "}\n"
        "QCheckBox::indicator:hover { border: 1px solid #00cc55; }\n"
        "QRadioButton::indicator {\n"
        "    width: 16px; height: 16px;\n"
        "    border: 1px solid rgba(0,200,90,0.40);\n"
        "    border-radius: 8px;\n"
        "    background: rgba(3,18,8,0.90);\n"
        "}\n"
        "QRadioButton::indicator:checked {\n"
        "    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5,\n"
        "        stop:0 #00cc55, stop:1 #007a30);\n"
        "    border: 1px solid #00cc55;\n"
        "}\n"

        /* =================== LISTS / TABLES / TREES =================== */
        "QListView, QTreeView, QTableView {\n"
        "    background: rgba(2,14,6,0.88);\n"
        "    border: 1px solid rgba(0,200,90,0.14);\n"
        "    border-radius: 10px;\n"
        "    alternate-background-color: rgba(4,24,10,0.60);\n"
        "    color: #d0eed8;\n"
        "    selection-background-color: rgba(0,200,90,0.20);\n"
        "    selection-color: #ffffff;\n"
        "    outline: none;\n"
        "    padding: 4px;\n"
        "}\n"
        "QListView::item, QTreeView::item, QTableView::item {\n"
        "    border-radius: 6px;\n"
        "    padding: 4px 8px;\n"
        "    margin: 2px 1px;\n"
        "}\n"
        "QListView::item:hover, QTreeView::item:hover, QTableView::item:hover {\n"
        "    background: rgba(0,200,90,0.10);\n"
        "    border: 1px solid rgba(0,200,90,0.28);\n"
        "}\n"
        "QListView::item:selected, QTreeView::item:selected, QTableView::item:selected {\n"
        "    background: rgba(0,200,90,0.20);\n"
        "    border: 1px solid rgba(0,220,100,0.50);\n"
        "    color: #ffffff;\n"
        "}\n"
        "QHeaderView::section {\n"
        "    background: rgba(3,22,10,0.96);\n"
        "    border: none;\n"
        "    border-bottom: 1px solid rgba(0,200,90,0.28);\n"
        "    border-right: 1px solid rgba(0,200,90,0.08);\n"
        "    padding: 7px 10px;\n"
        "    color: #80c090;\n"
        "    font-weight: 700;\n"
        "    font-size: 12px;\n"
        "}\n"
        "QHeaderView::section:hover {\n"
        "    background: rgba(0,200,90,0.10);\n"
        "    color: #d0eed8;\n"
        "}\n"

        /* =================== TABS =================== */
        "QTabWidget::pane {\n"
        "    border: 1px solid rgba(0,200,90,0.16);\n"
        "    background: rgba(3,18,9,0.90);\n"
        "    border-radius: 10px;\n"
        "    top: -1px;\n"
        "}\n"
        "QTabBar::tab {\n"
        "    background: rgba(0,200,90,0.03);\n"
        "    border: 1px solid rgba(0,200,90,0.12);\n"
        "    border-bottom: none;\n"
        "    border-top-left-radius: 8px;\n"
        "    border-top-right-radius: 8px;\n"
        "    padding: 7px 18px;\n"
        "    margin-right: 3px;\n"
        "    color: #80a888;\n"
        "    font-size: 13px;\n"
        "}\n"
        "QTabBar::tab:hover {\n"
        "    background: rgba(0,200,90,0.10);\n"
        "    color: #d8f8e0;\n"
        "}\n"
        "QTabBar::tab:selected {\n"
        "    background: rgba(3,20,10,0.96);\n"
        "    border-color: rgba(0,200,90,0.28);\n"
        "    border-top: 2px solid #00c855;\n"
        "    color: #00e070;\n"
        "    font-weight: 700;\n"
        "}\n"
        "QTabBar::tab:disabled { color: #2e4e38; }\n"

        /* =================== GROUP BOXES =================== */
        "QGroupBox {\n"
        "    border: 1px solid rgba(0,200,90,0.18);\n"
        "    border-radius: 10px;\n"
        "    margin-top: 20px;\n"
        "    padding-top: 16px;\n"
        "    background: rgba(3,18,9,0.45);\n"
        "}\n"
        "QGroupBox::title {\n"
        "    subcontrol-origin: margin;\n"
        "    subcontrol-position: top left;\n"
        "    left: 14px;\n"
        "    padding: 1px 8px;\n"
        "    color: #00cc55;\n"
        "    font-weight: 700;\n"
        "    font-size: 13px;\n"
        "}\n"

        /* =================== SCROLLBARS =================== */
        "QScrollBar:vertical {\n"
        "    background: rgba(1,8,3,0.60);\n"
        "    width: 8px; margin: 0;\n"
        "    border-radius: 4px;\n"
        "}\n"
        "QScrollBar::handle:vertical {\n"
        "    background: rgba(0,180,80,0.50);\n"
        "    min-height: 28px;\n"
        "    border-radius: 4px;\n"
        "}\n"
        "QScrollBar::handle:vertical:hover { background: rgba(0,210,90,0.80); }\n"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }\n"
        "QScrollBar:horizontal {\n"
        "    background: rgba(1,8,3,0.60);\n"
        "    height: 8px; margin: 0;\n"
        "    border-radius: 4px;\n"
        "}\n"
        "QScrollBar::handle:horizontal {\n"
        "    background: rgba(0,180,80,0.50);\n"
        "    min-width: 28px;\n"
        "    border-radius: 4px;\n"
        "}\n"
        "QScrollBar::handle:horizontal:hover { background: rgba(0,210,90,0.80); }\n"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }\n"

        /* =================== MENU BAR =================== */
        "QMenuBar {\n"
        "    background: #030f06;\n"
        "    color: #c8e8d0;\n"
        "    border-bottom: 1px solid rgba(0,200,90,0.14);\n"
        "    padding: 2px 4px;\n"
        "    font-size: 13px;\n"
        "}\n"
        "QMenuBar::item {\n"
        "    padding: 5px 10px;\n"
        "    border-radius: 5px;\n"
        "}\n"
        "QMenuBar::item:selected {\n"
        "    background: rgba(0,200,90,0.14);\n"
        "    color: #e8ffe8;\n"
        "}\n"
        "QMenuBar::item:pressed {\n"
        "    background: rgba(0,200,90,0.22);\n"
        "    color: #ffffff;\n"
        "}\n"

        /* =================== MENUS =================== */
        "QMenu {\n"
        "    background: rgba(3,18,9,0.97);\n"
        "    border: 1px solid rgba(0,200,90,0.28);\n"
        "    border-radius: 10px;\n"
        "    padding: 6px;\n"
        "    color: #d8f8e0;\n"
        "}\n"
        "QMenu::item {\n"
        "    padding: 7px 26px 7px 12px;\n"
        "    border-radius: 6px;\n"
        "    font-size: 13px;\n"
        "}\n"
        "QMenu::item:selected {\n"
        "    background: rgba(0,200,90,0.20);\n"
        "    color: #ffffff;\n"
        "}\n"
        "QMenu::item:disabled { color: #2e4e38; }\n"
        "QMenu::separator {\n"
        "    height: 1px;\n"
        "    background: rgba(0,200,90,0.14);\n"
        "    margin: 4px 8px;\n"
        "}\n"
        "QMenu::icon { margin-left: 6px; }\n"

        /* =================== STATUS BAR =================== */
        "QStatusBar {\n"
        "    background: #020c05;\n"
        "    border-top: 1px solid rgba(0,200,90,0.16);\n"
        "    color: #70a878;\n"
        "    font-size: 12px;\n"
        "}\n"
        "QStatusBar::item { border: none; }\n"
        "QStatusBar QLabel { color: #70a878; }\n"

        /* =================== DIALOGS =================== */
        "QDialog {\n"
        "    background: rgba(4,16,8,0.98);\n"
        "}\n"
        "QDialogButtonBox QPushButton { min-width: 80px; }\n"

        /* =================== PROGRESS BARS =================== */
        "QProgressBar {\n"
        "    background: rgba(3,18,8,0.80);\n"
        "    border: 1px solid rgba(0,200,90,0.20);\n"
        "    border-radius: 6px;\n"
        "    text-align: center;\n"
        "    color: #80c090;\n"
        "    font-size: 11px;\n"
        "    min-height: 14px;\n"
        "}\n"
        "QProgressBar::chunk {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 #00aa44, stop:1 #00e070);\n"
        "    border-radius: 5px;\n"
        "}\n"

        /* =================== SLIDERS =================== */
        "QSlider::groove:horizontal {\n"
        "    background: rgba(0,200,90,0.12);\n"
        "    height: 5px;\n"
        "    border-radius: 3px;\n"
        "    border: 1px solid rgba(0,200,90,0.20);\n"
        "}\n"
        "QSlider::handle:horizontal {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "        stop:0 #00dd66, stop:1 #008844);\n"
        "    width: 16px; height: 16px;\n"
        "    margin: -6px 0;\n"
        "    border-radius: 8px;\n"
        "    border: 1px solid rgba(0,200,90,0.60);\n"
        "}\n"
        "QSlider::sub-page:horizontal {\n"
        "    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "        stop:0 #006633, stop:1 #00cc55);\n"
        "    height: 5px;\n"
        "    border-radius: 3px;\n"
        "}\n"

        /* =================== SPLITTERS =================== */
        "QSplitter::handle {\n"
        "    background: rgba(0,200,90,0.12);\n"
        "    width: 2px; height: 2px;\n"
        "}\n"
        "QSplitter::handle:hover { background: rgba(0,220,100,0.35); }\n"

        /* =================== LABELS =================== */
        "QLabel { color: #c8e8d0; }\n"
        "QLabel:disabled { color: #2e4e38; }\n"

        /* =================== TOOL TIPS =================== */
        "QToolTip {\n"
        "    background: rgba(3,18,9,0.97);\n"
        "    border: 1px solid rgba(0,200,90,0.45);\n"
        "    border-radius: 7px;\n"
        "    color: #d8f8e0;\n"
        "    padding: 6px 10px;\n"
        "    font-size: 12px;\n"
        "}\n"

        /* =================== SCROLL AREAS =================== */
        "QScrollArea { border: none; background: transparent; }\n"
        "QScrollArea > QWidget > QWidget { background: transparent; }\n"

        /* =================== FRAME / PANEL =================== */
        "QFrame[frameShape=\"4\"], QFrame[frameShape=\"5\"] {\n"
        "    color: rgba(0,200,90,0.14);\n"
        "}\n"

        /* =================== BRAND WIDGET =================== */
        "QWidget#pakclientBrandWidget {\n"
        "    background: transparent;\n"
        "    border: none;\n"
        "    padding: 8px 6px 12px 6px;\n"
        "    margin-bottom: 6px;\n"
        "}\n"

        /* =================== INSTANCE CARDS (right panel) =================== */
        "QWidget#pakclientInstanceInfoDock {\n"
        "    background: rgba(3,18,9,0.88);\n"
        "    border-left: 1px solid rgba(0,200,90,0.18);\n"
        "}\n"

        /* =================== SPIN BOXES =================== */
        "QSpinBox::up-button, QDoubleSpinBox::up-button {\n"
        "    background: rgba(0,200,90,0.08);\n"
        "    border: none;\n"
        "    border-left: 1px solid rgba(0,200,90,0.14);\n"
        "    border-bottom: 1px solid rgba(0,200,90,0.14);\n"
        "    border-top-right-radius: 7px;\n"
        "    width: 18px;\n"
        "}\n"
        "QSpinBox::down-button, QDoubleSpinBox::down-button {\n"
        "    background: rgba(0,200,90,0.08);\n"
        "    border: none;\n"
        "    border-left: 1px solid rgba(0,200,90,0.14);\n"
        "    border-bottom-right-radius: 7px;\n"
        "    width: 18px;\n"
        "}\n"
    );
}
