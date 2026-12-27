#include "pet.h"

#include <QPainter>
#include <QMouseEvent>
#include <QContextMenuEvent>
#include <QMenu>
#include <QRandomGenerator>
#include <cmath>

PetWindow::PetWindow(QWidget *parent) : QWidget(parent) {
    // 1) 透明、无边框、始终置顶 —— 跨平台三个标志都由 Qt 统一封装
    setWindowFlags(Qt::FramelessWindowHint
                 | Qt::WindowStaysOnTopHint
                 | Qt::Tool);            // Tool: 不在任务栏显示
    setAttribute(Qt::WA_TranslucentBackground);   // 窗口背景透明

    resize(120, 120);
    // 初始位置：屏幕右下角
    if (screen()) {
        QRect g = screen()->availableGeometry();
        move(g.right() - width() - 40, g.bottom() - height() - 40);
    }

    // 2) 定时器驱动待机动画：12 帧/秒循环
    connect(&m_timer, &QTimer::timeout, this, &PetWindow::onAnimationFrame);
    m_timer.start(1000 / 12);
}

void PetWindow::loadFrames(const QVector<QPixmap> &frames) {
    m_frames = frames;
    if (!m_frames.isEmpty())
        resize(m_frames[0].size());
}

void PetWindow::onAnimationFrame() {
    m_frame = (m_frame + 1) % 8;        // 8 帧循环
    onTick(m_frame);                    // 触发接口事件
    update();                           // 请求重绘
}

// ---------------------------------------------------------------------------
// 交互接口实现（后续点击反馈就在这里加）
// ---------------------------------------------------------------------------
void PetWindow::onTick(int frame) {
    Q_UNUSED(frame);   // 示例留空；可在此做随机走动、眨眼等
}

void PetWindow::onClicked() {
    // 示例反馈：原地小跳 —— 把窗口往上挪 18px，400ms 后落回
    QPoint origin = pos();
    move(origin + QPoint(0, -18));
    QTimer::singleShot(400, this, [this, origin]() { move(origin); });
}

// ---------------------------------------------------------------------------
// 绘制：优先用外部精灵帧，否则画内置示例形象（一只上下浮动的圆脸）
// ---------------------------------------------------------------------------
void PetWindow::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    if (!m_frames.isEmpty()) {
        p.drawPixmap(0, 0, m_frames[m_frame % m_frames.size()]);
        return;
    }
    drawFrame(p, m_frame);
}

void PetWindow::drawFrame(QPainter &p, int frame) {
    // 用 sin 做上下浮动，让 8 帧看起来是平滑的待机呼吸
    double t = frame / 8.0 * 2 * M_PI;
    int bob = static_cast<int>(6 * std::sin(t));

    // 身体
    p.setBrush(QColor(255, 200, 80));
    p.setPen(QPen(QColor(120, 80, 10), 3));
    p.drawEllipse(20, 25 + bob, 80, 70);

    // 眼睛（每 32 帧眨一次眼的效果由帧序列体现，这里简化为常开）
    p.setBrush(Qt::black);
    p.drawEllipse(QPoint(45, 50 + bob), 6, 8);
    p.drawEllipse(QPoint(75, 50 + bob), 6, 8);

    // 腮红
    p.setBrush(QColor(255, 120, 120, 160));
    p.drawEllipse(QPoint(34, 65 + bob), 6, 4);
    p.drawEllipse(QPoint(86, 65 + bob), 6, 4);

    // 嘴
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Qt::black, 2));
    p.drawArc(QRect(50, 58 + bob, 20, 14), 180 * 16, 180 * 16);
}

// ---------------------------------------------------------------------------
// 3) 鼠标拖动
// ---------------------------------------------------------------------------
void PetWindow::mousePressEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton) {
        m_dragging = true;
        m_moved = false;
        m_pressPos = pos();
        m_dragOffset = e->globalPosition().toPoint() - pos();   // 记住按下点
        raise();        // 拖动时保持在最前
    }
}

void PetWindow::mouseMoveEvent(QMouseEvent *e) {
    if (m_dragging) {
        m_moved = true;
        move(e->globalPosition().toPoint() - m_dragOffset);
    }
}

void PetWindow::mouseReleaseEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton && m_dragging) {
        m_dragging = false;
        if (m_moved)
            onDropped(pos());      // 拖动结束
        else
            onClicked();           // 没位移 = 单击
    }
}

void PetWindow::mouseDoubleClickEvent(QMouseEvent *) {
    onDoubleClicked();
}

// 右键菜单：退出（也演示如何调接口）
void PetWindow::contextMenuEvent(QContextMenuEvent *e) {
    QMenu menu(this);
    QAction *quit = menu.addAction(tr("退出"));
    connect(quit, &QAction::triggered, this, &QWidget::close);
    menu.exec(e->globalPos());
}
