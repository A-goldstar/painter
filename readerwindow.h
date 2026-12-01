//
// Created by hyf on 2026/1/5.
//

#ifndef MYPAINT_READERWINDOW_H
#define MYPAINT_READERWINDOW_H
#include <QWidget>
#include <QImage>
#include <QPoint>
#include <QSocketNotifier>
#include <QList>

class ReaderWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ReaderWindow(QWidget *parent = nullptr);
    ~ReaderWindow();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onFifoReadyRead();

private:
    void drawPoint(const QPoint &pt, bool isPress);
    void drawLineTo(const QPoint &endPt);

    QImage canvas;
    QPoint lastPoint;
    bool drawing = false;

    int fifoFd = -1;
    QSocketNotifier *notifier = nullptr;
};
#endif //MYPAINT_READERWINDOW_H
