#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QClipboard>
#include <QApplication>
#include <QFont>
#include <QString>

#include <gmssl/sm3.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("SM3 哈希计算器 (GmSSL)");
    resize(640, 420);

    m_input = new QTextEdit(this);
    m_input->setPlaceholderText("在此输入要计算 SM3 哈希的文本...");
    m_input->setMinimumHeight(160);

    m_output = new QLineEdit(this);
    m_output->setReadOnly(true);
    m_output->setPlaceholderText("SM3 摘要 (64 位十六进制)");
    QFont mono("Consolas", 10);
    m_output->setFont(mono);

    m_calcBtn = new QPushButton("计算 SM3", this);
    m_clearBtn = new QPushButton("清空", this);
    m_copyBtn = new QPushButton("复制结果", this);

    m_status = new QLabel("就绪", this);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(m_calcBtn);
    btnLayout->addWidget(m_clearBtn);
    btnLayout->addWidget(m_copyBtn);
    btnLayout->addStretch();

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(new QLabel("输入文本:", this));
    mainLayout->addWidget(m_input);
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(new QLabel("SM3 结果:", this));
    mainLayout->addWidget(m_output);
    mainLayout->addWidget(m_status);

    QWidget *central = new QWidget(this);
    central->setLayout(mainLayout);
    setCentralWidget(central);

    connect(m_calcBtn, &QPushButton::clicked, this, &MainWindow::calculate);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::clearAll);
    connect(m_copyBtn, &QPushButton::clicked, this, &MainWindow::copyResult);
}

MainWindow::~MainWindow()
{
}

void MainWindow::calculate()
{
    QByteArray data = m_input->toPlainText().toUtf8();

    uint8_t dgst[SM3_DIGEST_SIZE];
    SM3_CTX ctx;
    sm3_init(&ctx);
    sm3_update(&ctx, reinterpret_cast<const uint8_t *>(data.constData()),
               static_cast<size_t>(data.size()));
    sm3_finish(&ctx, dgst);

    static const char hexChars[] = "0123456789abcdef";
    char hex[SM3_DIGEST_SIZE * 2 + 1];
    for (int i = 0; i < SM3_DIGEST_SIZE; ++i) {
        hex[i * 2]     = hexChars[dgst[i] >> 4];
        hex[i * 2 + 1] = hexChars[dgst[i] & 0x0F];
    }
    hex[SM3_DIGEST_SIZE * 2] = '\0';

    m_output->setText(QString::fromLatin1(hex));
    m_status->setText(QString("计算完成，输入 %1 字节").arg(data.size()));
}

void MainWindow::clearAll()
{
    m_input->clear();
    m_output->clear();
    m_status->setText("已清空");
}

void MainWindow::copyResult()
{
    QString result = m_output->text();
    if (!result.isEmpty()) {
        QApplication::clipboard()->setText(result);
        m_status->setText("结果已复制到剪贴板");
    }
}
