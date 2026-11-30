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

#include <QByteArray>
#include <QObject>
#include <QString>
#include <QTimer>
#include <cstdint>

class QLocalSocket;

/**
 * Lightweight, zero-dependency Discord Rich Presence IPC client (discord-ipc-0..9).
 * Updates the user's Discord status to show "Playing PakClient" both in the launcher menu
 * and while playing any Minecraft instance.
 */
class DiscordRPC : public QObject {
    Q_OBJECT

   public:
    explicit DiscordRPC(QObject* parent = nullptr);
    ~DiscordRPC() override;

    void setEnabled(bool enabled);
    bool isEnabled() const { return m_enabled; }

    void setClientId(const QString& clientId);
    QString clientId() const { return m_clientId; }

    bool isConnected() const { return m_connected && m_handshakeDone; }
    QString statusText() const { return m_statusText; }

    void setMenuPresence();
    void setPlayingPresence(const QString& instanceName, const QString& mcVersion, const QString& loaderName = {});
    void clearPresence();
    void reconnectNow();

   signals:
    void statusChanged(bool connected, const QString& statusText);

   private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void tryNextEndpoint();
    void onReconnectTimer();

   private:
    enum class Opcode : std::uint32_t {
        Handshake = 0,
        Frame = 1,
        Close = 2,
        Ping = 3,
        Pong = 4,
    };

    void sendPacket(Opcode op, const QJsonObject& payload);
    void sendHandshake();
    void sendActivity();
    void resetSocket();
    QStringList candidatePipePaths() const;
    void updateStatus(bool connected, const QString& text);

   private:
    QLocalSocket* m_socket = nullptr;
    QTimer m_reconnectTimer;

    bool m_enabled = true;
    QString m_clientId;

    bool m_connected = false;
    bool m_handshakeDone = false;
    QStringList m_candidates;
    int m_candidateIndex = 0;
    QByteArray m_readBuffer;

    QString m_details;
    QString m_state;
    qint64 m_startTimestamp = 0;
    qint64 m_launcherStartTimestamp = 0;
    bool m_hasActivity = false;

    QString m_statusText;
};
