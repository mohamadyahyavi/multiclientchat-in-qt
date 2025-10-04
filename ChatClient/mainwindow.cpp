#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Create socket
    socket = new QTcpSocket(this);

    // Connect signals
    connect(socket, &QTcpSocket::connected, this, &MainWindow::onConnected);
    connect(socket, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &MainWindow::onErrorOccurred);

    // Connect to server
    socket->connectToHost("127.0.0.1", 1234);  // change IP/port if needed
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onConnected()
{
    ui->textEdit->append("Connected to server!");
}

void MainWindow::onReadyRead()
{
    QByteArray data = socket->readAll();
    ui->textEdit->append(QString::fromUtf8(data));
}

void MainWindow::on_sendButton_clicked()
{
    QString msg = ui->lineEdit->text();
    if (!msg.isEmpty()) {
        socket->write(msg.toUtf8());
        ui->lineEdit->clear();
    }
}

void MainWindow::onErrorOccurred(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    QMessageBox::warning(this, "Connection Error", socket->errorString());
}
