#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void calculate();
    void clearAll();
    void copyResult();

private:
    QTextEdit *m_input;
    QLineEdit *m_output;
    QPushButton *m_calcBtn;
    QPushButton *m_clearBtn;
    QPushButton *m_copyBtn;
    QLabel *m_status;
};

#endif // MAINWINDOW_H
