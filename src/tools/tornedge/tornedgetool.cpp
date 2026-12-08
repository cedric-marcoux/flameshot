// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Cedric Marcoux

#include "tornedgetool.h"

TornEdgeTool::TornEdgeTool(QObject* parent)
  : AbstractActionTool(parent)
{}

bool TornEdgeTool::closeOnButtonPressed() const
{
    return false;
}

QIcon TornEdgeTool::icon(const QColor& background, bool inEditor) const
{
    Q_UNUSED(inEditor)
    return QIcon(iconPath(background) + "torn-edge.svg");
}
QString TornEdgeTool::name() const
{
    return tr("Torn edge");
}

CaptureTool::Type TornEdgeTool::type() const
{
    return CaptureTool::TYPE_TORN_EDGE;
}

QString TornEdgeTool::description() const
{
    return tr("Toggle a torn paper edge around the capture");
}

CaptureTool* TornEdgeTool::copy(QObject* parent)
{
    return new TornEdgeTool(parent);
}

void TornEdgeTool::pressed(CaptureContext& context)
{
    context.tornEdge = !context.tornEdge;
}
