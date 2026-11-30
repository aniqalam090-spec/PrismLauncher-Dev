// SPDX-License-Identifier: GPL-3.0-only
/*
 *  PakClient - Minecraft Launcher
 *  Copyright (C) 2026 Aniq Alam
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "AIAssistantPage.h"
#include "ui_AIAssistantPage.h"

#include <QIcon>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QScrollBar>
#include <QUrl>

#include "Application.h"
#include "settings/SettingsObject.h"

// ---- Built-in model lists (auto-detect falls back to these if API is unreachable) ----
static const QStringList kGeminiDefaultModels = {
    "gemini-2.0-flash",
    "gemini-2.0-flash-lite",
    "gemini-1.5-flash",
    "gemini-1.5-pro",
};
static const QStringList kGroqDefaultModels = {
    "llama-3.3-70b-versatile",
    "llama-3.1-8b-instant",
    "mixtral-8x7b-32768",
    "gemma2-9b-it",
};

AIAssistantPage::AIAssistantPage(QWidget* parent) : QWidget(parent), ui(new Ui::AIAssistantPage)
{
    ui->setupUi(this);

    // Wire enter key on input
    connect(ui->inputLineEdit, &QLineEdit::returnPressed, this, &AIAssistantPage::on_sendButton_clicked);

    // Load persisted settings
    loadSettings();

    // Populate model list for current provider
    on_providerComboBox_currentIndexChanged(ui->providerComboBox->currentIndex());
}

AIAssistantPage::~AIAssistantPage()
{
    applySettings();
    delete ui;
}

QIcon AIAssistantPage::icon() const
{
    return QIcon::fromTheme("dialog-question");
}

bool AIAssistantPage::apply()
{
    applySettings();
    return true;
}

void AIAssistantPage::retranslate()
{
    ui->retranslateUi(this);
}

// ---- Settings persistence ----

void AIAssistantPage::loadSettings()
{
    auto* s = APPLICATION->settings();
    int providerIdx = s->get("AIProviderIndex").toInt();
    ui->providerComboBox->setCurrentIndex(providerIdx);

    // Keys stored per-provider
    if (providerIdx == 0) {
        ui->apiKeyLineEdit->setText(s->get("AIGeminiKey").toString());
    } else {
        ui->apiKeyLineEdit->setText(s->get("AIGroqKey").toString());
    }

    // Saved model (restored after combobox is populated)
    ui->modelComboBox->setCurrentText(s->get("AISelectedModel").toString());
}

void AIAssistantPage::applySettings()
{
    auto* s = APPLICATION->settings();
    int providerIdx = ui->providerComboBox->currentIndex();
    s->set("AIProviderIndex", providerIdx);
    s->set("AISelectedModel", ui->modelComboBox->currentText());
    if (providerIdx == 0) {
        s->set("AIGeminiKey", ui->apiKeyLineEdit->text().trimmed());
    } else {
        s->set("AIGroqKey", ui->apiKeyLineEdit->text().trimmed());
    }
}

// ---- UI helpers ----

void AIAssistantPage::appendMessage(const QString& role, const QString& content)
{
    const QString color = (role == "user") ? "#4fc3f7" : "#a5d6a7";
    const QString label = (role == "user") ? "You" : "AI";
    ui->chatDisplay->append(QString("<b style='color:%1'>%2:</b> %3").arg(color, label, content.toHtmlEscaped().replace("\n", "<br>")));
    ui->chatDisplay->verticalScrollBar()->setValue(ui->chatDisplay->verticalScrollBar()->maximum());
}

void AIAssistantPage::setUIBusy(bool busy)
{
    m_busy = busy;
    ui->sendButton->setEnabled(!busy);
    ui->detectModelsButton->setEnabled(!busy);
    ui->inputLineEdit->setEnabled(!busy);
    ui->progressBar->setVisible(busy);
    ui->statusLabel->setText(busy ? tr("Thinking...") : tr("Ready."));
}

// ---- Slot: provider changed ----

void AIAssistantPage::on_providerComboBox_currentIndexChanged(int index)
{
    ui->modelComboBox->clear();
    // Save key for old provider before we change it
    // (We only do this if we already have a valid UI — skip on first call during ctor)

    if (index == 0) {
        // Gemini
        ui->modelComboBox->addItems(kGeminiDefaultModels);
        ui->statusLabel->setText(tr("Using Google Gemini. Get a free key at aistudio.google.com"));
    } else {
        // Groq
        ui->modelComboBox->addItems(kGroqDefaultModels);
        ui->statusLabel->setText(tr("Using Groq (free tier). Get a key at console.groq.com"));
    }
}

// ---- Slot: auto-detect models ----

void AIAssistantPage::on_detectModelsButton_clicked()
{
    int idx = ui->providerComboBox->currentIndex();
    if (idx == 0) {
        detectGeminiModels();
    } else {
        detectGroqModels();
    }
}

void AIAssistantPage::detectGeminiModels()
{
    const QString key = ui->apiKeyLineEdit->text().trimmed();
    if (key.isEmpty()) {
        ui->statusLabel->setText(tr("Enter your Gemini API key first."));
        return;
    }
    setUIBusy(true);

    auto* nam = APPLICATION->network();
    QNetworkRequest req(QUrl(QString("https://generativelanguage.googleapis.com/v1beta/models?key=%1").arg(key)));
    req.setRawHeader("Accept", "application/json");
    auto* reply = nam->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        setUIBusy(false);
        if (reply->error() != QNetworkReply::NoError) {
            ui->statusLabel->setText(tr("Error fetching models: %1").arg(reply->errorString()));
            return;
        }
        const auto doc = QJsonDocument::fromJson(reply->readAll());
        const auto models = doc.object().value("models").toArray();
        QStringList names;
        for (const auto& m : models) {
            QString name = m.toObject().value("name").toString();
            // name is "models/gemini-..." — strip prefix
            if (name.startsWith("models/")) {
                name = name.mid(7);
            }
            if (name.startsWith("gemini")) {
                names << name;
            }
        }
        if (!names.isEmpty()) {
            ui->modelComboBox->clear();
            ui->modelComboBox->addItems(names);
            ui->statusLabel->setText(tr("Found %1 Gemini models.").arg(names.size()));
        } else {
            ui->statusLabel->setText(tr("No compatible models found — using defaults."));
        }
    });
}

void AIAssistantPage::detectGroqModels()
{
    const QString key = ui->apiKeyLineEdit->text().trimmed();
    if (key.isEmpty()) {
        ui->statusLabel->setText(tr("Enter your Groq API key first."));
        return;
    }
    setUIBusy(true);

    auto* nam = APPLICATION->network();
    QNetworkRequest req(QUrl("https://api.groq.com/openai/v1/models"));
    req.setRawHeader("Authorization", QString("Bearer %1").arg(key).toUtf8());
    req.setRawHeader("Accept", "application/json");
    auto* reply = nam->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        setUIBusy(false);
        if (reply->error() != QNetworkReply::NoError) {
            ui->statusLabel->setText(tr("Error fetching models: %1").arg(reply->errorString()));
            return;
        }
        const auto doc = QJsonDocument::fromJson(reply->readAll());
        const auto data = doc.object().value("data").toArray();
        QStringList names;
        for (const auto& m : data) {
            names << m.toObject().value("id").toString();
        }
        if (!names.isEmpty()) {
            names.sort();
            ui->modelComboBox->clear();
            ui->modelComboBox->addItems(names);
            ui->statusLabel->setText(tr("Found %1 Groq models.").arg(names.size()));
        } else {
            ui->statusLabel->setText(tr("No models found — using defaults."));
        }
    });
}

// ---- Slot: send message ----

void AIAssistantPage::on_sendButton_clicked()
{
    if (m_busy) return;
    const QString msg = ui->inputLineEdit->text().trimmed();
    if (msg.isEmpty()) return;
    ui->inputLineEdit->clear();
    appendMessage("user", msg);

    if (ui->providerComboBox->currentIndex() == 0) {
        callGeminiAPI(msg);
    } else {
        callGroqAPI(msg);
    }
}

// ---- Slot: clear chat ----

void AIAssistantPage::on_clearChatButton_clicked()
{
    ui->chatDisplay->clear();
}

// ---- API calls ----

void AIAssistantPage::callGeminiAPI(const QString& userMessage)
{
    const QString key = ui->apiKeyLineEdit->text().trimmed();
    if (key.isEmpty()) {
        appendMessage("ai", "⚠️ Please enter your Gemini API key first.");
        return;
    }
    const QString model = ui->modelComboBox->currentText();
    if (model.isEmpty()) {
        appendMessage("ai", "⚠️ Please select a model.");
        return;
    }

    setUIBusy(true);

    // System context
    const QString systemText =
        "You are PakClient AI, an in-launcher assistant for PakClient (a Minecraft launcher). "
        "You can help users create instances, install mods, manage profiles, and troubleshoot. "
        "Be concise and friendly. If asked to perform an action like create an instance or install a mod, "
        "explain step-by-step what to do inside the PakClient UI.";

    QJsonObject contents;
    contents["parts"] = QJsonArray{ QJsonObject{ { "text", userMessage } } };

    QJsonObject systemInstruction;
    systemInstruction["parts"] = QJsonArray{ QJsonObject{ { "text", systemText } } };

    QJsonObject body;
    body["contents"] = QJsonArray{ contents };
    body["systemInstruction"] = systemInstruction;

    const QUrl url(QString("https://generativelanguage.googleapis.com/v1beta/models/%1:generateContent?key=%2").arg(model, key));
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    auto* nam = APPLICATION->network();
    auto* reply = nam->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        setUIBusy(false);
        if (reply->error() != QNetworkReply::NoError) {
            appendMessage("ai", tr("❌ Network error: %1").arg(reply->errorString()));
            return;
        }
        const auto doc = QJsonDocument::fromJson(reply->readAll());
        const auto candidates = doc.object().value("candidates").toArray();
        if (candidates.isEmpty()) {
            const QString errMsg = doc.object().value("error").toObject().value("message").toString();
            appendMessage("ai", tr("❌ API error: %1").arg(errMsg.isEmpty() ? "Unknown error" : errMsg));
            return;
        }
        const auto text =
            candidates[0].toObject().value("content").toObject().value("parts").toArray()[0].toObject().value("text").toString();
        appendMessage("ai", text);
    });
}

void AIAssistantPage::callGroqAPI(const QString& userMessage)
{
    const QString key = ui->apiKeyLineEdit->text().trimmed();
    if (key.isEmpty()) {
        appendMessage("ai", "⚠️ Please enter your Groq API key first.");
        return;
    }
    const QString model = ui->modelComboBox->currentText();
    if (model.isEmpty()) {
        appendMessage("ai", "⚠️ Please select a model.");
        return;
    }

    setUIBusy(true);

    QJsonArray messages = {
        QJsonObject{ { "role", "system" },
                     { "content",
                       "You are PakClient AI, an in-launcher assistant for PakClient (a Minecraft launcher). "
                       "Help users create instances, install mods, manage profiles, and troubleshoot. "
                       "Be concise and friendly." } },
        QJsonObject{ { "role", "user" }, { "content", userMessage } }
    };

    QJsonObject body;
    body["model"] = model;
    body["messages"] = messages;
    body["max_tokens"] = 1024;

    QNetworkRequest req(QUrl("https://api.groq.com/openai/v1/chat/completions"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", QString("Bearer %1").arg(key).toUtf8());

    auto* nam = APPLICATION->network();
    auto* reply = nam->post(req, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        setUIBusy(false);
        if (reply->error() != QNetworkReply::NoError) {
            appendMessage("ai", tr("❌ Network error: %1").arg(reply->errorString()));
            return;
        }
        const auto doc = QJsonDocument::fromJson(reply->readAll());
        const auto choices = doc.object().value("choices").toArray();
        if (choices.isEmpty()) {
            const QString errMsg = doc.object().value("error").toObject().value("message").toString();
            appendMessage("ai", tr("❌ API error: %1").arg(errMsg.isEmpty() ? "Unknown error" : errMsg));
            return;
        }
        const QString text = choices[0].toObject().value("message").toObject().value("content").toString();
        appendMessage("ai", text);
    });
}
