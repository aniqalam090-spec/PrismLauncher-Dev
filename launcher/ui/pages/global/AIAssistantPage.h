// SPDX-License-Identifier: GPL-3.0-only
/*
 *  PakClient - Minecraft Launcher
 *  Copyright (C) 2026 Aniq Alam
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QWidget>
#include "ui/pages/BasePage.h"

namespace Ui {
class AIAssistantPage;
}

class AIAssistantPage : public QWidget, public BasePage {
    Q_OBJECT
   public:
    explicit AIAssistantPage(QWidget* parent = nullptr);
    ~AIAssistantPage() override;

    QString displayName() const override { return tr("AI Assistant"); }
    QIcon icon() const override;
    QString id() const override { return "ai-assistant"; }
    QString helpPage() const override { return "AI-Assistant"; }

    bool apply() override;
    void retranslate() override;

   private slots:
    void on_detectModelsButton_clicked();
    void on_sendButton_clicked();
    void on_clearChatButton_clicked();
    void on_providerComboBox_currentIndexChanged(int index);

   private:
    void loadSettings();
    void applySettings();
    void appendMessage(const QString& role, const QString& content);
    void callGeminiAPI(const QString& userMessage);
    void callGroqAPI(const QString& userMessage);
    void detectGeminiModels();
    void detectGroqModels();
    void setUIBusy(bool busy);

    Ui::AIAssistantPage* ui;
    bool m_busy = false;
};
