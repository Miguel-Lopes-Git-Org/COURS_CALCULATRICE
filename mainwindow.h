#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    double calcul;
    std::vector<std::string> valeurs;

private:
    Ui::MainWindow *ui;
    void setClickableButton();
    void updateDisplay();
    void calculateResult();
    bool isOperator(const std::string& s);
    void addNumOrOperation(std::string oper, bool isNum);
};
#endif // MAINWINDOW_H
