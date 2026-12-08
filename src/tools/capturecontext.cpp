// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2017-2019 Alejandro Sirgo Rica & Contributors

#include "capturecontext.h"
#include "utils/tornedge.h"

// TODO rename
QPixmap CaptureContext::selectedScreenshotArea() const
{
    QPixmap area = selection.isNull() ? screenshot : screenshot.copy(selection);
    return tornEdge ? TornEdge::apply(area) : area;
}
