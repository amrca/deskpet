#pragma once
#include <QWidget>
#include <QTimer>
#include <QPixmap>
#include <QVector>
#include <QPoint>

// ---------------------------------------------------------------------------
// 交互事件接口：后续扩展点击反馈时，继承 / 覆盖这些虚函数即可，不用改动画逻辑
// ---------------------------------------------------------------------------
class PetInteractions {
public:
    virtual ~PetInteractions() = default;

    // 单击宠物（默认实现：随机播放一段"受惊"动画）
    virtual void onClicked() {}
    // 双击宠物（预留）
    virtual void onDoubleClicked() {}
    // 按住并拖动结束（预留，比如放下时播放落地动画）
    virtual void onDropped(const QPoint &newPos) { Q_UNUSED(newPos); }
    // 每秒一次的"心跳"事件（预留：随机走动、眨眼等）
    virtual void onTick(int frame) { Q_UNUSED(frame); }
};

Q_DECLARE_INTERFACE(PetInteractions, "com.example.DesktopPet.PetInteractions/1.0")

// ---------------------------------------------------------------------------
// 宠物主窗口：透明无边框 + 始终置顶 + 定时器动画 + 鼠标拖动
// ---------------------------------------------------------------------------
class PetWindow : public QWidget, public PetInteractions {
    Q_OBJECT
    Q_INTERFACES(PetInteractions)
public:
    explicit PetWindow(QWidget *parent = nullptr);

    // 预留：以后可以把精灵图换成外部 PNG 序列，而不是程序内画形状
    void loadFrames(const QVector<QPixmap> &frames);

protected:
    // ---- PetInteractions 接口 ----
    void onClicked() override;
    void onTick(int frame) override;

    // ---- Qt 事件 ----
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;

private slots:
    void onAnimationFrame();   // 定时器：推进动画帧

private:
    void drawFrame(QPainter &p, int frame);   // 程序内置的示例宠物形象

    QTimer m_timer;                 // 动画定时器
    QVector<QPixmap> m_frames;      // 外部精灵帧（可选）
    int m_frame = 0;                // 当前帧索引
    QPoint m_dragOffset;            // 按下点相对窗口左上角的偏移
    QPoint m_pressPos;              // 按下时的窗口位置
    bool m_dragging = false;        // 是否正在拖动
    bool m_moved = false;           // 按下后是否发生了移动
};
