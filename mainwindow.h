#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineEdit;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

    enum Version {VerMajor=2,VerMinor=1,VerPatch=1};
    
private slots:
    void on_btnR2_clicked();

    void on_btnReplus_clicked();

    void on_btnI_clicked();

    void on_btnU_clicked();

    void on_btnR_clicked();

    void on_btnAbout_clicked();

    void on_btnUout_clicked();

    void on_btnUin_clicked();

    void on_btnDevR1_clicked();

    void on_btnDevR2_clicked();

    void on_btnP_clicked();

private:
    bool readValue(QLineEdit *edit, double &value);
    bool showResult(QLineEdit *edit, double value);
    bool checkFinite(double value);
    bool checkDividerRatio(double uin, double uout);
    void showError(QLineEdit *edit, const QString &message);
    static QString formatValue(double value);

    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
