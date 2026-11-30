// SPDX-License-Identifier: GPL-3.0-only
/*
 *  PakClient - Minecraft Launcher
 *  Copyright (C) 2026 Aniq Alam
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "DiscordRPC.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocalSocket>
#include <QProcessEnvironment>
#include <QUuid>
#include <QtEndian>

DiscordRPC::DiscordRPC(QObject* parent) : QObject(parent)
{
    m_launcherStartTimestamp = QDateTime::currentSecsSinceEpoch();
    m_startTimestamp = m_launcherStartTimestamp;

    m_socket = new QLocalSocket(this);
    connect(m_socket, &QLocalSocket::connected, this, &DiscordRPC::onConnected);
    connect(m_socket, &QLocalSocket::disconnected, this, &DiscordRPC::onDisconnected);
    connect(m_socket, &QLocalSocket::readyRead, this, &DiscordRPC::onReadyRead);
    connect(m_socket, &QLocalSocket::errorOccurred, this, [this](QLocalSocket::LocalSocketError) {
        if (!m_handshakeDone && m_enabled) {
            tryNextEndpoint();
        }
    });

    m_reconnectTimer.setInterval(15000);
    connect(&m_reconnectTimer, &QTimer::timeout, this, &DiscordRPC::onReconnectTimer);

    m_details = tr("In Launcher Menu");
    m_state = QStringLiteral("PakClient");
    m_hasActivity = true;
    m_statusText = tr("Disconnected");
}

DiscordRPC::~DiscordRPC()
{
    m_reconnectTimer.stop();
    if (isConnected()) {
        clearPresence();
        m_socket->flush();
    }
    resetSocket();
}

void DiscordRPC::setEnabled(bool enabled)
{
    if (m_enabled == enabled) {
        return;
    }
    m_enabled = enabled;
    if (!m_enabled) {
        m_reconnectTimer.stop();
        if (isConnected()) {
            clearPresence();
            m_socket->flush();
        }
        resetSocket();
        updateStatus(false, tr("Disabled in Settings"));
    } else {
        reconnectNow();
    }
}

void DiscordRPC::setClientId(const QString& clientId)
{
    const QString trimmed = clientId.trimmed();
    if (m_clientId == trimmed) {
        return;
    }
    m_clientId = trimmed;
    if (m_enabled) {
        reconnectNow();
    }
}

void DiscordRPC::setMenuPresence()
{
    m_details = tr("Browsing Instances");
    m_state = QStringLiteral("PakClient");
    m_startTimestamp = m_launcherStartTimestamp;
    m_hasActivity = true;

    if (isConnected()) {
        sendActivity();
    }
}

void DiscordRPC::setPlayingPresence(const QString& instanceName, const QString& mcVersion, const QString& loaderName)
{
    const QString cleanName = instanceName.trimmed();
    m_details = cleanName.isEmpty() ? tr("Playing Minecraft") : tr("Playing %1").arg(cleanName);

    if (!mcVersion.isEmpty() && !loaderName.isEmpty()) {
        m_state = QStringLiteral("Minecraft %1 (%2)").arg(mcVersion, loaderName);
    } else if (!mcVersion.isEmpty()) {
        m_state = QStringLiteral("Minecraft %1").arg(mcVersion);
    } else {
        m_state = QStringLiteral("PakClient");
    }

    m_startTimestamp = QDateTime::currentSecsSinceEpoch();
    m_hasActivity = true;

    if (isConnected()) {
        sendActivity();
    }
}

void DiscordRPC::clearPresence()
{
    if (!isConnected()) {
        return;
    }
    QJsonObject args;
    args["pid"] = static_cast<qint64>(QCoreApplication::applicationPid());

    QJsonObject root;
    root["cmd"] = QStringLiteral("SET_ACTIVITY");
    root["args"] = args;
    root["nonce"] = QUuid::createUuid().toString(QUuid::WithoutBraces);
    sendPacket(Opcode::Frame, root);
}

void DiscordRPC::reconnectNow()
{
    resetSocket();

    if (!m_enabled) {
        updateStatus(false, tr("Disabled in Settings"));
        return;
    }

    if (m_clientId.isEmpty()) {
        m_reconnectTimer.stop();
        updateStatus(false, tr("No Discord Application ID configured (set in Settings -> API)"));
        return;
    }

    m_candidates = candidatePipePaths();
    m_candidateIndex = 0;
    if (!m_reconnectTimer.isActive()) {
        m_reconnectTimer.start();
    }
    tryNextEndpoint();
}

void DiscordRPC::onReconnectTimer()
{
    if (!m_enabled || m_clientId.isEmpty() || isConnected()) {
        return;
    }
    if (m_socket->state() == QLocalSocket::UnconnectedState) {
        m_candidates = candidatePipePaths();
        m_candidateIndex = 0;
        tryNextEndpoint();
    }
}

void DiscordRPC::tryNextEndpoint()
{
    if (!m_enabled || m_clientId.isEmpty()) {
        return;
    }
    if (m_candidateIndex >= m_candidates.size()) {
        updateStatus(false, tr("Waiting for Discord desktop client..."));
        return;
    }

    const QString endpoint = m_candidates.at(m_candidateIndex++);
    m_socket->abort();
    m_socket->connectToServer(endpoint);
}

void DiscordRPC::onConnected()
{
    m_connected = true;
    m_handshakeDone = false;
    m_readBuffer.clear();
    sendHandshake();
}

void DiscordRPC::onDisconnected()
{
    const bool wasConnected = isConnected();
    m_connected = false;
    m_handshakeDone = false;
    m_readBuffer.clear();
    if (wasConnected) {
        updateStatus(false, tr("Discord disconnected — will retry"));
    }
}

void DiscordRPC::onReadyRead()
{
    m_readBuffer.append(m_socket->readAll());

    while (m_readBuffer.size() >= 8) {
        const auto* raw = reinterpret_cast<const uchar*>(m_readBuffer.constData());
        const quint32 opcode = qFromLittleEndian<quint32>(raw);
        const quint32 length = qFromLittleEndian<quint32>(raw + 4);

        // Sanity guard against corrupt length headers
        if (length > 1024 * 1024) {
            qWarning() << "DiscordRPC: oversized frame received, closing socket";
            resetSocket();
            return;
        }

        if (m_readBuffer.size() < static_cast<qsizetype>(8 + length)) {
            return;
        }

        const QByteArray payloadBytes = m_readBuffer.mid(8, static_cast<int>(length));
        m_readBuffer.remove(0, static_cast<int>(8 + length));

        const auto op = static_cast<Opcode>(opcode);
        const QJsonDocument doc = QJsonDocument::fromJson(payloadBytes);
        const QJsonObject obj = doc.object();

        if (op == Opcode::Ping) {
            sendPacket(Opcode::Pong, obj);
            continue;
        }
        if (op == Opcode::Close) {
            const QString message = obj["message"].toString();
            qWarning() << "DiscordRPC closed by Discord:" << obj["code"].toInt() << message;
            resetSocket();
            updateStatus(false, message.isEmpty() ? tr("Closed by Discord") : tr("Discord RPC rejected: %1").arg(message));
            return;
        }
        if (op == Opcode::Frame) {
            const QString cmd = obj["cmd"].toString();
            const QString evt = obj["evt"].toString();
            if (cmd == QStringLiteral("DISPATCH") && evt == QStringLiteral("READY")) {
                m_handshakeDone = true;
                updateStatus(true, tr("Connected to Discord Rich Presence"));
                if (m_hasActivity) {
                    sendActivity();
                }
            } else if (evt == QStringLiteral("ERROR")) {
                const QString msg = obj["data"].toObject()["message"].toString();
                qWarning() << "DiscordRPC error event:" << msg;
            }
        }
    }
}

void DiscordRPC::sendHandshake()
{
    QJsonObject payload;
    payload["v"] = 1;
    payload["client_id"] = m_clientId;
    sendPacket(Opcode::Handshake, payload);
}

void DiscordRPC::sendActivity()
{
    if (!isConnected()) {
        return;
    }

    QJsonObject timestamps;
    if (m_startTimestamp > 0) {
        timestamps["start"] = m_startTimestamp;
    }

    QJsonObject assets;
    assets["large_image"] = QStringLiteral("pakclient");
    assets["large_text"] = QStringLiteral("PakClient by Aniq Alam");

    QJsonObject activity;
    activity["details"] = m_details;
    if (!m_state.isEmpty()) {
        activity["state"] = m_state;
    }
    activity["timestamps"] = timestamps;
    activity["assets"] = assets;

    QJsonObject args;
    args["pid"] = static_cast<qint64>(QCoreApplication::applicationPid());
    args["activity"] = activity;

    QJsonObject root;
    root["cmd"] = QStringLiteral("SET_ACTIVITY");
    root["args"] = args;
    root["nonce"] = QUuid::createUuid().toString(QUuid::WithoutBraces);

    sendPacket(Opcode::Frame, root);
}

void DiscordRPC::sendPacket(Opcode op, const QJsonObject& payload)
{
    if (!m_socket || m_socket->state() != QLocalSocket::ConnectedState) {
        return;
    }

    const QByteArray json = QJsonDocument(payload).toJson(QJsonDocument::Compact);
    QByteArray frame(8 + json.size(), '\0');
    auto* header = reinterpret_cast<uchar*>(frame.data());
    qToLittleEndian<quint32>(static_cast<quint32>(op), header);
    qToLittleEndian<quint32>(static_cast<quint32>(json.size()), header + 4);
    if (!json.isEmpty()) {
        memcpy(frame.data() + 8, json.constData(), static_cast<size_t>(json.size()));
    }

    m_socket->write(frame);
}

void DiscordRPC::resetSocket()
{
    m_connected = false;
    m_handshakeDone = false;
    m_readBuffer.clear();
    if (m_socket) {
        m_socket->abort();
    }
}

QStringList DiscordRPC::candidatePipePaths() const
{
    QStringList paths;
#ifdef Q_OS_WIN
    for (int i = 0; i < 10; ++i) {
        paths.append(QStringLiteral("discord-ipc-%1").arg(i));
    }
#else
    const QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    QStringList dirs;
    for (const char* var : { "XDG_RUNTIME_DIR", "TMPDIR", "TMP", "TEMP" }) {
        const QString val = env.value(QLatin1String(var));
        if (!val.isEmpty()) {
            dirs.append(val);
            if (QLatin1String(var) == QLatin1String("XDG_RUNTIME_DIR")) {
                dirs.append(val + QStringLiteral("/app/com.discordapp.Discord"));
                dirs.append(val + QStringLiteral("/snap.discord"));
            }
        }
    }
    dirs.append(QStringLiteral("/tmp"));
    dirs.removeDuplicates();

    for (const QString& dir : dirs) {
        for (int i = 0; i < 10; ++i) {
            const QString candidate = QDir(dir).filePath(QStringLiteral("discord-ipc-%1").arg(i));
            if (QFileInfo::exists(candidate)) {
                paths.append(candidate);
            }
        }
    }
#endif
    return paths;
}

void DiscordRPC::updateStatus(bool connected, const QString& text)
{
    if (m_statusText == text && isConnected() == connected) {
        return;
    }
    m_statusText = text;
    emit statusChanged(connected, text);
}
