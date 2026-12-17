#pragma once

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class Calculator : public QWidget
{
    Q_OBJECT

public:
    explicit Calculator(QWidget *parent = nullptr);

private slots:
    void onDigitClicked();
    void onDotClicked();
    void onSignClicked();
    void onOperationClicked();
    void onEqualClicked();
    void onClearClicked();

private:
    void calculate(double secondNumber);

    QLineEdit *display;
    double firstNumber;
    QString currentOp;
    bool waitingForSecond;
};
