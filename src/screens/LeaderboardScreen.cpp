#include "LeaderboardScreen.h"
#include "data/LeaderboardDAO.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QFont>
#include <QFontDatabase>

LeaderboardScreen::LeaderboardScreen(LeaderboardDAO *dao, QWidget *parent)
    : QWidget(parent)
    , m_dao(dao)
{
    setAttribute(Qt::WA_StyledBackground);
    setStyleSheet("background: rgba(0,0,0,0.5);");
    QFont font("Ark Pixel 12px Prop zh_cn");
    font.setPixelSize(12);
    font.setStyleStrategy(QFont::NoAntialias);

    QFont titleFont("Ark Pixel 12px Prop zh_cn");
    titleFont.setPixelSize(18);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 10, 20, 10);
    layout->setSpacing(10);

    // Top bar
    auto *topBar = new QHBoxLayout();
    m_btnBack = new QPushButton("← 返回", this);
    m_btnBack->setFont(font);
    m_btnBack->setStyleSheet(
        "QPushButton { color: #ffffff; background: transparent; border: 1px solid #e94560; padding: 4px 12px; }"
        "QPushButton:hover { background: #e94560; }"
    );

    auto *title = new QLabel("排行榜", this);
    title->setFont(titleFont);
    title->setStyleSheet("color: #e94560;");

    topBar->addWidget(m_btnBack);
    topBar->addStretch();
    topBar->addWidget(title);
    topBar->addStretch();
    layout->addLayout(topBar);

    // Mode tabs
    auto *tabBar = new QHBoxLayout();
    tabBar->setSpacing(0);

    m_btnFree = new QPushButton("自由模式", this);
    m_btnChallenge = new QPushButton("挑战模式", this);
    for (auto *btn : {m_btnFree, m_btnChallenge}) {
        btn->setFont(font);
        btn->setCheckable(true);
        btn->setFixedHeight(35);
        btn->setFixedWidth(120);
        btn->setStyleSheet(
            "QPushButton { color: #a0a0b0; background: #0f3460; border: 1px solid #0f3460; }"
            "QPushButton:checked { color: #ffffff; background: #16213e; border-color: #16c79a; }"
            "QPushButton:hover { background: #16213e; }"
        );
    }
    m_btnFree->setChecked(true);

    tabBar->addStretch();
    tabBar->addWidget(m_btnFree);
    tabBar->addWidget(m_btnChallenge);
    tabBar->addStretch();
    layout->addLayout(tabBar);

    // Table
    m_table = new QTableWidget(this);
    m_table->setFont(font);
    m_table->setStyleSheet(
        "QTableWidget { background: #1a1a2e; color: #ffffff; border: 1px solid #0f3460; gridline-color: #0f3460; }"
        "QTableWidget::item { padding: 4px 8px; }"
        "QHeaderView::section { background: #0f3460; color: #ffffff; border: 1px solid #16213e; padding: 4px; }"
    );
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"#", "盘数", "步数", "时间", "得分"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->hide();
    m_table->setShowGrid(true);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionMode(QAbstractItemView::NoSelection);
    layout->addWidget(m_table, 1);

    // Empty label
    m_emptyLabel = new QLabel("暂无记录", this);
    m_emptyLabel->setFont(font);
    m_emptyLabel->setStyleSheet("color: #555555;");
    m_emptyLabel->setAlignment(Qt::AlignCenter);
    m_emptyLabel->hide();
    layout->addWidget(m_emptyLabel);

    // Connections
    connect(m_btnBack, &QPushButton::clicked, this, &LeaderboardScreen::backClicked);
    connect(m_btnFree, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(true);
        m_btnChallenge->setChecked(false);
        m_currentMode = "free";
        populateTable("free");
    });
    connect(m_btnChallenge, &QPushButton::clicked, this, [this]() {
        m_btnFree->setChecked(false);
        m_btnChallenge->setChecked(true);
        m_currentMode = "challenge";
        populateTable("challenge");
    });
}

void LeaderboardScreen::refresh()
{
    populateTable(m_currentMode);
}

void LeaderboardScreen::populateTable(const QString &mode)
{
    auto entries = m_dao->getTop(50, mode);

    if (entries.isEmpty()) {
        m_table->hide();
        m_emptyLabel->show();
        return;
    }

    m_emptyLabel->hide();
    m_table->show();
    m_table->setRowCount(entries.size());

    for (int i = 0; i < entries.size(); ++i) {
        const auto &e = entries[i];
        int mins = e.timeMs / 60000;
        int secs = (e.timeMs / 1000) % 60;
        QString timeStr = QString("%1:%2").arg(mins, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0'));

        m_table->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        m_table->setItem(i, 1, new QTableWidgetItem(QString::number(e.disks)));
        m_table->setItem(i, 2, new QTableWidgetItem(QString("%1/%2").arg(e.moves).arg(e.optimal)));
        m_table->setItem(i, 3, new QTableWidgetItem(timeStr));
        m_table->setItem(i, 4, new QTableWidgetItem(QString::number(e.score)));
    }
}
