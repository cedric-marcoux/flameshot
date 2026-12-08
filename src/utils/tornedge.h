// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Cedric Marcoux

#pragma once

#include <QImage>
#include <QPainterPath>
#include <QPixmap>
#include <QSize>

// Torn edge like Greenshot's "Torn edge" effect: the four sides cut into
// irregular teeth, the paper casting a soft shadow. Around the paper the
// image is transparent, so it can be pasted on any background.
// For a given size the teeth are always the same, so the live preview and
// the exported image match.
namespace TornEdge {

// Margin around the capture, top-left, in device pixels. The bottom-right
// margin is larger by the shadow offset.
int margin(qreal dpr);

// Outline of the torn paper for a capture of `size` device pixels, with
// (0, 0) at the capture's top-left corner.
QPainterPath outline(const QSize& size, qreal dpr);

// The shadow of the paper for a capture of `size` device pixels placed at
// (margin, margin), transparent where the paper is: what the preview draws
// over the screen. Carries `dpr` as device pixel ratio.
QImage overlay(const QSize& size, qreal dpr);

// The capture cut to its torn outline, with its shadow, on a transparent
// margin.
QPixmap apply(const QPixmap& capture);

} // namespace TornEdge
