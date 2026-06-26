#ifndef TOWERWIDGET_H
#define TOWERWIDGET_H

#include <QWidget>
#include <QPropertyAnimation>
#include <QVector>
#include <array>

class TowerWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animProgress READ animProgress WRITE setAnimProgress)
    Q_PROPERTY(double arrowScale READ arrowScale WRITE setArrowScale)

public:
    explicit TowerWidget(QWidget *parent = nullptr);

    void setPegState(int pegIndex, const std::vector<int> &disks);
    void setDiskCount(int count);

    void setSelectedPeg(int peg);
    void setTargetPeg(int peg);
    void clearSelection();
    int selectedPeg() const { return m_selectedPeg; }
    int targetPeg() const { return m_targetPeg; }

    void animateMove(int from, int to, std::function<void()> onComplete);
    void animateLift(int peg, std::function<void()> onComplete);
    void animateDrop(int peg, std::function<void()> onComplete);
    void animateInvalidMove(int peg);

    void showArrow(int from, int to, bool valid);
    void hideArrow();

    double animProgress() const { return m_animProgress; }
    void setAnimProgress(double p);

    double arrowScale() const { return m_arrowScale; }
    void setArrowScale(double s);

signals:
    void pegClicked(int pegIndex);
    void pegHovered(int pegIndex);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    QSize sizeHint() const override { return QSize(600, 360); }

private:
    struct PegVisual {
        QPointF baseCenter;
        QPointF topCenter;
        int pegIndex;
    };

    void drawPeg(QPainter &p, const PegVisual &pv);
    void drawDisks(QPainter &p, const PegVisual &pv, const std::vector<int> &disks, int pegIndex);
    void drawArrow(QPainter &p);
    void drawBase(QPainter &p);
    void drawLabels(QPainter &p);

    int pegAtPos(const QPoint &pos) const;
    QRectF pegHitRect(int pegIndex) const;
    QPointF diskPosition(int pegIndex, int diskOffset, int totalDisks) const;

    QColor diskColor(int diskSize, int totalDisks) const;
    static const QColor kDiskPalette[7];

    std::array<std::vector<int>, 3> m_pegs;
    int m_diskCount = 3;
    int m_selectedPeg = -1;
    int m_targetPeg = 0;
    bool m_showArrow = false;
    bool m_arrowValid = true;

    double m_animProgress = 0.0;
    double m_arrowScale = 1.0;
    std::array<QPointF, 3> m_pegBases;
    QRectF m_baseRect;

    // Track last hovered for re-entry detection
    int m_lastHoveredPeg = -1;

    static constexpr double kPegSpacing = 0.25;
    static constexpr double kPegHeight = 0.65;
    static constexpr double kBaseHeight = 0.08;
    static constexpr double kDiskHeight = 0.07;
    static constexpr double kMinDiskWidth = 0.08;
    static constexpr double kDiskWidthStep = 0.04;
    static constexpr double kPegWidth = 0.006;
    static constexpr double kLiftOffset = 0.05;
};

#endif // TOWERWIDGET_H
