// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Cedric Marcoux

#pragma once

#include "tools/abstractactiontool.h"

// Toggles the torn edge effect on the selection: drawn live by CaptureWidget
// and included in every export (CaptureContext::tornEdge).
class TornEdgeTool : public AbstractActionTool
{
    Q_OBJECT
public:
    explicit TornEdgeTool(QObject* parent = nullptr);

    bool closeOnButtonPressed() const override;

    QIcon icon(const QColor& background, bool inEditor) const override;
    QString name() const override;
    QString description() const override;

    CaptureTool* copy(QObject* parent = nullptr) override;

protected:
    CaptureTool::Type type() const override;

public slots:
    void pressed(CaptureContext& context) override;
};
