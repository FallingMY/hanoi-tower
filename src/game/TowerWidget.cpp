#include "TowerWidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QSequentialAnimationGroup>
#include <QPropertyAnimation>
#include <QtMath>
#include <algorithm>

// Disk palette — using UI color guide: primary blue, secondary red, accent gold
const QColor TowerWidget::kDiskPalette[7] = {
    QColor("#E63946"),  // secondary brick red
    QColor("#FFB703"),  // accent gold
    QColor("#3A86FF"),  // primary blue
    QColor("#06D6A0"),  // success green
    QColor("#D90429"),  // error red
    QColor("#8D99AE"),  // muted gray
    QColor("#3A86FF"),  // primary blue (repeat)
};

TowerWidget::TowerWidget(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    m_lastHoveredPeg = -1;
}

void TowerWidget::setPegState(int pegIndex, const std::vector<int> &disks)
{
    if (pegIndex >= 0 && pegIndex < 3)
        m_pegs[pegIndex] = disks;
    update();
}

void TowerWidget::setDiskCount(int count)
{
    m_diskCount = count;
    update();
}

void TowerWidget::setSelectedPeg(int peg)
{
    m_selectedPeg = peg;
    m_targetPeg = peg;
    m_showArrow = false;
    update();
}

void TowerWidget::setTargetPeg(int peg)
{
    if (peg < 0 || peg > 2)
        return;

    m_targetPeg = peg;
    if (m_selectedPeg >= 0 && m_selectedPeg != peg)
        showArrow(m_selectedPeg, peg, true);
    else
        m_showArrow = false;
    update();
}

void TowerWidget::clearSelection()
{
    m_selectedPeg = -1;
    if (m_targetPeg < 0)
        m_targetPeg = 0;
    m_showArrow = false;
    update();
}

void TowerWidget::animateMove(int from, int to, std::function<void()> onComplete)
{
    // Simple visual update — actual smooth animation via QPropertyAnimation
    auto *anim = new QPropertyAnimation(this, "animProgress");
    anim->setDuration(350);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);

    connect(anim, &QPropertyAnimation::finished, this, [this, from, to, onComplete]() {
        // After animation, update actual peg state
        if (!m_pegs[from].empty()) {
            m_pegs[to].push_back(m_pegs[from].back());
            m_pegs[from].pop_back();
        }
        m_selectedPeg = -1;
        m_targetPeg = to;
        m_showArrow = false;
        update();
        if (onComplete)
            onComplete();
    });

    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void TowerWidget::animateLift(int peg, std::function<void()> onComplete)
{
    auto *anim = new QPropertyAnimation(this, "animProgress");
    anim->setDuration(150);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);

    connect(anim, &QPropertyAnimation::finished, this, [onComplete]() {
        if (onComplete) onComplete();
    });
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void TowerWidget::animateDrop(int peg, std::function<void()> onComplete)
{
    animateLift(peg, onComplete); // same mechanism, reverse direction
}

void TowerWidget::animateInvalidMove(int peg)
{
    // Shake animation via progress
    auto *shake = new QPropertyAnimation(this, "animProgress");
    shake->setDuration(400);
    shake->setStartValue(0.0);
    shake->setEndValue(3.0); // 3 shake cycles
    shake->setEasingCurve(QEasingCurve::SineCurve);

    connect(shake, &QPropertyAnimation::finished, this, [this]() {
        update();
    });
    shake->start(QAbstractAnimation::DeleteWhenStopped);
}

void TowerWidget::showArrow(int from, int to, bool valid)
{
    m_showArrow = true;
    m_arrowValid = valid;
    m_targetPeg = to;

    // Ensure we have valid peg positions before animating
    if (m_pegBases[0].isNull())
        return;

    // Animate arrow scale: 50% → 100% with overshoot curve
    auto *anim = new QPropertyAnimation(this, "arrowScale");
    anim->setDuration(250);
    anim->setStartValue(0.5);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    anim->start(QAbstractAnimation::DeleteWhenStopped);

    update();
}

void TowerWidget::hideArrow()
{
    m_showArrow = false;
    m_arrowScale = 1.0;
    update();
}

void TowerWidget::setAnimProgress(double p)
{
    m_animProgress = p;
    update();
}

void TowerWidget::setArrowScale(double s)
{
    m_arrowScale = s;
    update();
}

void TowerWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, false); // pixel-art sharpness
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);

    double w = width();
    double h = height();

    // Layout
    double baseY = h * (1.0 - kBaseHeight);
    double topY = baseY - h * kPegHeight;
    double pegX[3] = {
        w * 0.25,
        w * 0.50,
        w * 0.75
    };

    m_pegBases[0] = QPointF(pegX[0], baseY);
    m_pegBases[1] = QPointF(pegX[1], baseY);
    m_pegBases[2] = QPointF(pegX[2], baseY);

    // Draw base
    drawBase(p);

    // Draw pegs
    for (int i = 0; i < 3; ++i) {
        PegVisual pv;
        pv.baseCenter = m_pegBases[i];
        pv.topCenter = QPointF(pegX[i], topY);
        pv.pegIndex = i;

        // Draw pegs behind disks
        drawPeg(p, pv);

        // Draw disks (bottom-up)
        drawDisks(p, pv, m_pegs[i], i);
    }

    // Draw labels
    drawLabels(p);

    // Draw arrow if shown
    if (m_showArrow && m_selectedPeg >= 0 && m_targetPeg >= 0 && m_selectedPeg != m_targetPeg)
        drawArrow(p);
}

void TowerWidget::drawPeg(QPainter &p, const PegVisual &pv)
{
    double w = width();
    double pegW = w * kPegWidth;

    p.setPen(QPen(QColor("#8D99AE"), pegW, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QLineF(pv.topCenter, pv.baseCenter));

    if (m_targetPeg >= 0 && pv.pegIndex == m_targetPeg) {
        QPen highlightPen(QColor("#3A86FF"), qMax(2.0, w * kPegWidth * 2), Qt::SolidLine, Qt::RoundCap);
        p.setPen(highlightPen);
        double ringSize = w * 0.02;
        p.drawEllipse(pv.topCenter, ringSize, ringSize);
        p.setPen(QPen(QColor("#8D99AE"), pegW, Qt::SolidLine, Qt::RoundCap));
    }
}

void TowerWidget::drawDisks(QPainter &p, const PegVisual &pv,
                             const std::vector<int> &disks, int pegIndex)
{
    double w = width();
        double diskH = w * kDiskHeight;
        double baseY = pv.baseCenter.y() - w * kBaseHeight * 0.5;
        double h = height();

    for (int i = 0; i < static_cast<int>(disks.size()); ++i) {
        int diskSize = disks[i];
        double diskW = (kMinDiskWidth + diskSize * kDiskWidthStep) * w;

        double y = baseY - i * diskH;

        // Lift the top disk if this peg is selected
        if (pegIndex == m_selectedPeg && i == static_cast<int>(disks.size()) - 1) {
            y -= h * kLiftOffset; // lifted
        }

        QRectF diskRect(pv.baseCenter.x() - diskW / 2, y - diskH, diskW, diskH);

        QColor color = diskColor(diskSize, m_diskCount);

        // 1px shadow at bottom for pixel-art depth
        QRectF shadowRect(pv.baseCenter.x() - diskW / 2, y - 1, diskW, 1);
        p.setPen(Qt::NoPen);
        p.setBrush(color.darker(200));
        p.drawRect(shadowRect);

        // 1px highlight at top
        QRectF highlightRect(pv.baseCenter.x() - diskW / 2, y - diskH, diskW, 1);
        p.setBrush(QColor(255, 255, 255, 80));
        p.drawRect(highlightRect);

        // Main disk body
        p.setPen(QPen(color.darker(150), 1));
        p.setBrush(color);
        p.drawRect(diskRect);
    }
}

void TowerWidget::drawArrow(QPainter &p)
{
    if (m_selectedPeg < 0 || m_targetPeg < 0)
        return;

    // Don't show arrow if target is the same as source
    if (m_selectedPeg == m_targetPeg)
        return;

    double w = width();
    double h = height();
    double baseY = h * (1.0 - kBaseHeight);
    double topY = baseY - h * kPegHeight;

    QPointF from(m_pegBases[m_selectedPeg].x(), topY - h * kLiftOffset - 10);
    QPointF to(m_pegBases[m_targetPeg].x(), topY - 5);

    QColor arrowColor = m_arrowValid ? QColor("#16c79a") : QColor("#e94560");

    // Apply scale anchored at 'from' point
    p.save();
    p.translate(from);
    p.scale(m_arrowScale, m_arrowScale);
    p.translate(-from);

    QPainterPath path;
    path.moveTo(from);

    // Arc control points
    double cx = (from.x() + to.x()) / 2.0;
    double cy = qMin(from.y(), to.y()) - w * 0.08;
    path.quadTo(QPointF(cx, cy), to);

    p.setPen(QPen(arrowColor, 2, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);

    // Arrowhead
    double angle = std::atan2(to.y() - cy, to.x() - cx);
    double arrowSize = 8;
    QPointF arrowTip(to);
    QPointF arrowLeft(to.x() - arrowSize * std::cos(angle - 0.5),
                      to.y() - arrowSize * std::sin(angle - 0.5));
    QPointF arrowRight(to.x() - arrowSize * std::cos(angle + 0.5),
                       to.y() - arrowSize * std::sin(angle + 0.5));

    QPolygonF arrowHead;
    arrowHead << arrowTip << arrowLeft << arrowRight;
    p.setBrush(arrowColor);
    p.drawPolygon(arrowHead);

    p.restore();
}

void TowerWidget::drawBase(QPainter &p)
{
    double w = width();
    double h = height();
    double baseY = h * (1.0 - kBaseHeight);
    double baseH = h * kBaseHeight;

    QRectF baseRect(w * 0.10, baseY, w * 0.80, baseH);
    m_baseRect = baseRect;

    p.setPen(QPen(QColor("#FFFFFF"), 1));
    p.setBrush(QColor("#24242C"));
    p.drawRect(baseRect);
}

void TowerWidget::drawLabels(QPainter &p)
{
    QFont font("Ark Pixel 12px Prop zh_cn");
    font.setPixelSize(14);
    font.setStyleStrategy(QFont::NoAntialias);
    p.setFont(font);
    p.setPen(QColor("#ffffff"));

    QFontMetrics fm(font);
    for (int i = 0; i < 3; ++i) {
        QString label = QString("  %1  ").arg(QChar('A' + i));
        QPointF pos(m_pegBases[i].x() - fm.horizontalAdvance(label) / 2.0,
                    m_pegBases[i].y() + 20);
        p.drawText(pos.x(), pos.y(), label);
    }
}

int TowerWidget::pegAtPos(const QPoint &pos) const
{
    double w = width();
    double h = height();

    double pegX[3] = {
        w * 0.25,
        w * 0.50,
        w * 0.75
    };

    double hitRadius = w * 0.10;
    for (int i = 0; i < 3; ++i) {
        double dx = pos.x() - pegX[i];
        double dy = pos.y() - (h * (1.0 - kBaseHeight) - h * kPegHeight * 0.5);
        if (std::abs(dx) < hitRadius && pos.y() > h * (1.0 - kBaseHeight) - h * kPegHeight)
            return i;
    }
    return -1;
}

QRectF TowerWidget::pegHitRect(int pegIndex) const
{
    double w = width();
    double h = height();
    double pegX = w * (0.25 + pegIndex * 0.25);
    double hitW = w * 0.16;
    double hitH = h * kPegHeight + h * kBaseHeight;
    double baseY = h * (1.0 - kBaseHeight);
    return QRectF(pegX - hitW / 2, baseY - hitH, hitW, hitH);
}

QPointF TowerWidget::diskPosition(int pegIndex, int diskOffset, int totalDisks) const
{
    Q_UNUSED(diskOffset)
    Q_UNUSED(totalDisks)
    return m_pegBases[pegIndex];
}

QColor TowerWidget::diskColor(int diskSize, int totalDisks) const
{
    Q_UNUSED(totalDisks)
    int idx = (diskSize - 1) % 7;
    return kDiskPalette[idx];
}

void TowerWidget::mousePressEvent(QMouseEvent *event)
{
    int peg = pegAtPos(event->pos());
    if (peg >= 0)
        emit pegClicked(peg);
}

void TowerWidget::mouseMoveEvent(QMouseEvent *event)
{
    int peg = pegAtPos(event->pos());
    if (peg != m_lastHoveredPeg) {
        m_lastHoveredPeg = peg;
        emit pegHovered(peg);
    }
}

void TowerWidget::keyPressEvent(QKeyEvent *event)
{
    int current = m_targetPeg;
    if (current < 0)
        current = 0;

    switch (event->key()) {
    case Qt::Key_Left:
        setTargetPeg((current + 2) % 3);
        event->accept();
        break;
    case Qt::Key_Right:
        setTargetPeg((current + 1) % 3);
        event->accept();
        break;
    case Qt::Key_Space:
        event->ignore();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}
