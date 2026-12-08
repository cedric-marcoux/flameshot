// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Cedric Marcoux

#include "tornedge.h"

#include <QPainter>
#include <QRandomGenerator>
#include <algorithm>
#include <vector>

namespace {

// Greenshot defaults: teeth 12 px high, 20 px apart; shadow 60 % black
int toothHeight(qreal dpr)
{
    return qMax(2, qRound(12 * dpr));
}

int toothRange(qreal dpr)
{
    return qMax(4, qRound(20 * dpr));
}

int shadowOffset(qreal dpr)
{
    return qRound(5 * dpr);
}

// three box blurs of this radius approximate a gaussian blur
int blurRadius(qreal dpr)
{
    return qMax(1, qRound(4 * dpr));
}

constexpr int darkness = 153;

// fixed seed: the same size always gets the same teeth
constexpr quint32 seed = 42;

// Teeth along one side: positions from `length` to 0 or 0 to `length`,
// each tooth `range`/2..`range` wide and 0..`height` deep.
QList<QPointF> side(QRandomGenerator& rng, int length, int range, int height)
{
    QList<QPointF> teeth;
    for (int pos = 0; pos < length;
         pos += range / 2 + rng.bounded(range / 2 + 1)) {
        teeth << QPointF(pos, rng.bounded(height + 1));
    }
    return teeth;
}

void blur(std::vector<int>& alpha, int w, int h, int radius)
{
    // one box blur along a line of `len` values `step` apart
    std::vector<int> prefix;
    auto blurLine = [&](int start, int step, int len) {
        prefix.assign(len + 1, 0);
        for (int i = 0; i < len; ++i) {
            prefix[i + 1] = prefix[i] + alpha[start + i * step];
        }
        for (int i = 0; i < len; ++i) {
            const int lo = qMax(0, i - radius), hi = qMin(len, i + radius + 1);
            alpha[start + i * step] = (prefix[hi] - prefix[lo]) / (2 * radius + 1);
        }
    };
    for (int pass = 0; pass < 3; ++pass) {
        for (int y = 0; y < h; ++y) {
            blurLine(y * w, 1, w);
        }
        for (int x = 0; x < w; ++x) {
            blurLine(x, w, h);
        }
    }
}

QSize canvasSize(const QSize& size, qreal dpr)
{
    const int m = TornEdge::margin(dpr), o = shadowOffset(dpr);
    return { size.width() + 2 * m + o, size.height() + 2 * m + o };
}

// Shadow of the torn paper alone: black with blurred alpha.
QImage shadow(const QSize& size, const QPainterPath& paper, qreal dpr)
{
    const QSize canvas = canvasSize(size, dpr);
    const int m = TornEdge::margin(dpr), o = shadowOffset(dpr);

    QImage mask(canvas, QImage::Format_Alpha8);
    mask.fill(0);
    QPainter painter(&mask);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(m + o, m + o);
    painter.fillPath(paper, QColor(0, 0, 0, darkness));
    painter.end();

    const int w = canvas.width(), h = canvas.height();
    std::vector<int> alpha(static_cast<size_t>(w) * h);
    for (int y = 0; y < h; ++y) {
        const uchar* row = mask.constScanLine(y);
        std::copy(row, row + w, alpha.begin() + y * w);
    }
    blur(alpha, w, h, blurRadius(dpr));

    QImage out(canvas, QImage::Format_ARGB32_Premultiplied);
    for (int y = 0; y < h; ++y) {
        auto* row = reinterpret_cast<QRgb*>(out.scanLine(y));
        for (int x = 0; x < w; ++x) {
            row[x] = qRgba(0, 0, 0, alpha[y * w + x]);
        }
    }
    return out;
}

} // namespace

int TornEdge::margin(qreal dpr)
{
    return 3 * blurRadius(dpr);
}

QPainterPath TornEdge::outline(const QSize& size, qreal dpr)
{
    QRandomGenerator rng(seed);
    const int w = size.width(), h = size.height();
    const int range = toothRange(dpr);
    // teeth never eat more than a third of a small capture
    const int height = qMin(toothHeight(dpr), qMin(w, h) / 3);

    QPolygonF points;
    for (const QPointF& t : side(rng, w, range, height)) {
        points << QPointF(t.x(), t.y()); // top, left to right
    }
    for (const QPointF& t : side(rng, h, range, height)) {
        points << QPointF(w - t.y(), t.x()); // right, top to bottom
    }
    for (const QPointF& t : side(rng, w, range, height)) {
        points << QPointF(w - t.x(), h - t.y()); // bottom, right to left
    }
    for (const QPointF& t : side(rng, h, range, height)) {
        points << QPointF(t.y(), h - t.x()); // left, bottom to top
    }
    QPainterPath path;
    path.addPolygon(points);
    path.closeSubpath();
    return path;
}

QImage TornEdge::overlay(const QSize& size, qreal dpr)
{
    const QPainterPath paper = outline(size, dpr);
    const int m = margin(dpr);

    QImage out = shadow(size, paper, dpr);
    QPainter painter(&out);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setCompositionMode(QPainter::CompositionMode_Clear);
    painter.translate(m, m);
    painter.fillPath(paper, Qt::transparent);
    painter.end();
    out.setDevicePixelRatio(dpr);
    return out;
}

QPixmap TornEdge::apply(const QPixmap& capture)
{
    const qreal dpr = capture.devicePixelRatio();
    const QSize size = capture.size();
    const QPainterPath paper = outline(size, dpr);
    const int m = margin(dpr);

    QImage out = shadow(size, paper, dpr);
    QPixmap source(capture);
    source.setDevicePixelRatio(1);
    QPainter painter(&out);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(m, m);
    painter.setClipPath(paper);
    painter.drawPixmap(0, 0, source);
    painter.end();

    QPixmap result = QPixmap::fromImage(out);
    result.setDevicePixelRatio(dpr);
    return result;
}
