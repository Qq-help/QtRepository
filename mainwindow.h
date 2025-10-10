#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QKeyEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // 声明键盘按下事件处理函数
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onNumButtonClicked();
    void on_btnPeriod_clicked();
    void on_btnDel_clicked();
    void on_btnClearAll_clicked();
    void on_btnClearEntry_clicked();
    void onOperatorClicked();
    void on_btnEqual_clicked();
    void on_btnInverse_clicked();   // 倒数（1/x）
    void on_btnSquare_clicked();    // 平方（x²）
    void on_btnSqrt_clicked();      // 平方根（√x）
    void on_btnPercent_clicked();   // 百分比（%）
    void on_btnSign_clicked();      // 正负号（+/-）


private:
    Ui::MainWindow *ui;
    QString currentNumber;
    bool isInputting;
    bool isError;
    double firstOperand;
    double secondOperand;
    QString operatorSymbol;
    bool isOperatorSelected;
    bool isCalculated;
};

#endif // MAINWINDOW_H
