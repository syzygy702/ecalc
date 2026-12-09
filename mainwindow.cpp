#include <QtGui>
#include <QtWidgets>
#include <cmath>

#include "mainwindow.h"
#include "ui_mainwindow.h"

namespace {

// The app works in the C locale, so '.' is the decimal point. Many users
// (e.g. Hungarian) type ',' instead; treat it as '.' rather than letting it
// be read as a group separator and silently parsed as 0.
class DecimalValidator : public QDoubleValidator
{
public:
    explicit DecimalValidator(QObject *parent, bool nonNegative = false)
        : QDoubleValidator(parent)
    {
        QLocale loc = locale();
        loc.setNumberOptions(QLocale::RejectGroupSeparator | QLocale::OmitGroupSeparator);
        setLocale(loc);
        if(nonNegative)
            setBottom(0);
    }

    State validate(QString &input, int &pos) const override
    {
        input.replace(',', '.');
        return QDoubleValidator::validate(input, pos);
    }
};

}

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->btnQt,SIGNAL(clicked()),qApp,SLOT(aboutQt()));
    // Resistances can't be negative; voltages and currents can.
    ui->eR1->setValidator(new DecimalValidator(ui->eR1, true));
    ui->eR2->setValidator(new DecimalValidator(ui->eR2, true));
    ui->eReplus->setValidator(new DecimalValidator(ui->eReplus, true));
    ui->eI->setValidator(new DecimalValidator(ui->eI));
    ui->eU->setValidator(new DecimalValidator(ui->eU));
    ui->eUin->setValidator(new DecimalValidator(ui->eUin));
    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);
    //layout()->setSizeConstraint(QLayout::SetFixedSize);

    QSettings settings;
    settings.beginGroup("MainWindow");
    restoreGeometry(settings.value("Geometry").toByteArray());
    settings.endGroup();
}

MainWindow::~MainWindow()
{
    QSettings settings;
    settings.beginGroup("MainWindow");
    settings.setValue("Geometry",saveGeometry());
    settings.endGroup();
    delete ui;
}

void MainWindow::on_btnR2_clicked()
{
    double r1, rp;
    if(!readValue(ui->eR1, r1) || !readValue(ui->eReplus, rp))
        return;
    if(rp >= r1)
    {
        showError(ui->eReplus, tr("The parallel resistance must be smaller than R1."));
        return;
    }
    showResult(ui->eR2, r1*rp/(r1-rp));
}

void MainWindow::on_btnReplus_clicked()
{
    double r1, r2;
    if(!readValue(ui->eR1, r1) || !readValue(ui->eR2, r2))
        return;
    showResult(ui->eReplus, r1*r2/(r1+r2));
}

void MainWindow::on_btnI_clicked()
{
    double u, r;
    if(!readValue(ui->eU, u) || !readValue(ui->eReplus, r))
        return;
    showResult(ui->eI, u/r);
}

void MainWindow::on_btnU_clicked()
{
    double i, r;
    if(!readValue(ui->eI, i) || !readValue(ui->eReplus, r))
        return;
    showResult(ui->eU, i*r);
}

void MainWindow::on_btnR_clicked()
{
    double u, i;
    if(!readValue(ui->eU, u) || !readValue(ui->eI, i))
        return;
    showResult(ui->eReplus, u/i);
}

void MainWindow::on_btnAbout_clicked()
{
    QString s;

    s = tr("<h2>Electrical Calculator %1.%2.%3</h2>"
           "<p>Copyright &copy; 2014 dani@weszta-t.hu</p>"
           "<p>Electrical Calculator is a simple utility for parallel resistance, Ohm's law and voltage divider calculations.</p>"
           "<p>This is an Open Source  application distributed under the GNU GPL.</p>" ).arg(VerMajor).arg(VerMinor).arg(VerPatch);
    QMessageBox::about(this,tr("About Electrical Calculator"),s);
}

void MainWindow::on_btnUout_clicked()
{
    double uin, r1, r2;
    if(!readValue(ui->eUin, uin) || !readValue(ui->eR1, r1) || !readValue(ui->eR2, r2))
        return;
    showResult(ui->eU, uin*r2/(r1+r2));
}

void MainWindow::on_btnUin_clicked()
{
    double uout, r1, r2;
    if(!readValue(ui->eU, uout) || !readValue(ui->eR1, r1) || !readValue(ui->eR2, r2))
        return;
    showResult(ui->eUin, uout*(r1+r2)/r2);
}

void MainWindow::on_btnDevR1_clicked()
{
    double uin, uout, r2;
    if(!readValue(ui->eUin, uin) || !readValue(ui->eU, uout) || !readValue(ui->eR2, r2))
        return;
    if(!checkDividerRatio(uin, uout))
        return;
    double d = uout/uin;
    showResult(ui->eR1, r2*(1-d)/d);
}

void MainWindow::on_btnDevR2_clicked()
{
    double uin, uout, r1;
    if(!readValue(ui->eUin, uin) || !readValue(ui->eU, uout) || !readValue(ui->eR1, r1))
        return;
    if(!checkDividerRatio(uin, uout))
        return;
    double d = uout/uin;
    showResult(ui->eR2, d*r1/(1-d));
}

void MainWindow::on_btnP_clicked()
{
    double p = 0;
    QString formula;
    QString note;
    if(ui->eU->text().isEmpty())
    {
        double i, r;
        if(!readValue(ui->eI, i) || !readValue(ui->eReplus, r))
            return;
        p = i*i*r;
        formula = tr("P = I&sup2;&middot;R");
    }
    else if(ui->eI->text().isEmpty())
    {
        double u, r;
        if(!readValue(ui->eU, u) || !readValue(ui->eReplus, r))
            return;
        p = u*u/r;
        formula = tr("P = U&sup2;/R");
    }
    else
    {
        double u, i;
        if(!readValue(ui->eU, u) || !readValue(ui->eI, i))
            return;
        p = u*i;
        formula = tr("P = U&middot;I");
        // R is also filled in: warn if it disagrees with U and I.
        bool rOk = false;
        const double r = QLocale().toDouble(ui->eReplus->text().trimmed(), &rOk);
        if(rOk && std::abs(u - i*r) > 1e-6 * std::max(std::abs(u), std::abs(i*r)))
        {
            note = tr("<p><b>Note:</b> U, I and R are inconsistent (U &ne; I&middot;R), "
                      "so R was ignored. Clear U or I to use R.</p>");
        }
    }
    if(!checkFinite(p))
        return;
    QMessageBox::information(this,tr("Power"),
                             tr("<p>The Power: %1 W</p><p>(%2)</p>%3")
                             .arg(formatValue(p), formula, note));
}

bool MainWindow::checkDividerRatio(double uin, double uout)
{
    // A resistive divider can only produce 0 < Uout < Uin.
    if(uin > 0 && uout > 0 && uout < uin)
        return true;
    QMessageBox::warning(this,tr("Error"),
                         tr("For a voltage divider the output voltage (U) must be "
                            "greater than 0 and smaller than Uin."));
    return false;
}

void MainWindow::showError(QLineEdit *edit, const QString &message)
{
    QMessageBox::warning(this,tr("Error"),message);
    edit->setFocus();
    edit->selectAll();
}

bool MainWindow::readValue(QLineEdit *edit, double &value)
{
    bool ok = false;
    const QString text = edit->text().trimmed();
    // Parse with the same locale the validators use (C, no group separators).
    value = QLocale().toDouble(text, &ok);
    if(ok && std::isfinite(value))
        return true;
    showError(edit, text.isEmpty()
                    ? tr("A required field is empty.")
                    : tr("\"%1\" is not a valid number.").arg(text));
    return false;
}

QString MainWindow::formatValue(double value)
{
    // Significant digits rather than fixed decimals, so small and large
    // values keep their precision (e.g. 5e-07 instead of 0.000001).
    return QString::number(value,'g',10);
}

bool MainWindow::checkFinite(double value)
{
    if(std::isfinite(value))
        return true;
    QMessageBox::warning(this,tr("Error"),
                         tr("The result is undefined (division by zero or invalid input)."));
    return false;
}

bool MainWindow::showResult(QLineEdit *edit, double value)
{
    if(!checkFinite(value))
    {
        edit->clear();
        return false;
    }
    edit->setText(formatValue(value));
    return true;
}
