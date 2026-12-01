//
// Created by hyf on 2026/1/5.
//

#include "readerwindow.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <QPainter>
#include <QPaintEvent>
#include <QDebug>
#include <QApplication>

static const char* FIFO_PATH = "/tmp/draw_pipe";

ReaderWindow::ReaderWindow(QWidget *parent)
        : QWidget(parent), canvas(800, 480, QImage::Format_RGB32)
{
    canvas.fill(Qt::white);

    // 创建 FIFO（如果不存在）
    mkfifo(FIFO_PATH, 0666);

    // 以只读、非阻塞方式打开
    fifoFd = open(FIFO_PATH, O_RDONLY | O_NONBLOCK);
    if (fifoFd == -1) {
        qCritical() << "Failed to open FIFO for reading:" << strerror(errno);
        return;
    }

    // 使用 QSocketNotifier 监听可读事件（不会阻塞 UI）
    notifier = new QSocketNotifier(fifoFd, QSocketNotifier::Read, this);
    connect(notifier, &QSocketNotifier::activated, this, &ReaderWindow::onFifoReadyRead);

    resize(800, 480);
    setWindowTitle("Draw Reader - Sync Display");
}

ReaderWindow::~ReaderWindow()
{
    if (notifier) {
        notifier->setEnabled(false);
        delete notifier;
    }
    if (fifoFd >= 0) {
        ::close(fifoFd);
    }
}

void ReaderWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawImage(0, 0, canvas);
}

void ReaderWindow::onFifoReadyRead()
{
    char buffer[256];
    ssize_t bytes;

    while ((bytes = read(fifoFd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes] = '\0';
        char *line = strtok(buffer, "\n");
        while (line) {
            int x, y, type;
            if (sscanf(line, "%d %d %d", &x, &y, &type) == 3) {
                QPoint pt(x, y);
                switch (type) {
                    case 1: // Press
                        lastPoint = pt;
                        drawing = true;
                        break;
                    case 2: // Move
                        if (drawing) {
                            drawLineTo(pt);
                            lastPoint = pt;
                        }
                        break;
                    case 3: // Release
                        drawing = false;
                        break;
                }
            }
            line = strtok(nullptr, "\n");
        }
    }

    update(); // 触发重绘
}

void ReaderWindow::drawPoint(const QPoint &pt, bool isPress)
{
    QPainter painter(&canvas);
    painter.setPen(QPen(Qt::black, 3, Qt::SolidLine, Qt::RoundCap));
    if (isPress) {
        painter.drawPoint(pt);
    }
}

void ReaderWindow::drawLineTo(const QPoint &endPt)
{
    QPainter painter(&canvas);
    painter.setPen(QPen(Qt::black, 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawLine(lastPoint, endPt);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ReaderWindow window;
    window.show();
    return app.exec();
}