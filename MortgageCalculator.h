#ifndef MORTGAGECALCULATOR_H
#define MORTGAGECALCULATOR_H

#include <QtWidgets>
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QTextEdit>
#include <QTabWidget>

// Forward declaration
struct Property;

struct MortgageInfo {
    double propertyPrice = 0.0;
    double downPayment = 0.0;
    double loanAmount = 0.0;
    double interestRate = 0.0;
    int loanTerm = 30; // years
    double monthlyPayment = 0.0;
    double totalInterest = 0.0;
    double totalPayment = 0.0;
    double monthlyIncome = 0.0;
    double debtToIncomeRatio = 0.0;
    bool isQualified = false;
};

class MortgageCalculator : public QDialog
{
    Q_OBJECT

public:
    explicit MortgageCalculator(const Property& property, QWidget *parent = nullptr);
    ~MortgageCalculator();
    MortgageInfo calculateMortgage();
    void updateCalculations();

private:
    void setupUI();
    void setupInputs();
    void setupResults();
    void setupAmortizationTable();
    void calculateAndDisplay();
    void updateQualificationStatus();
    void updateAmortizationTable();
    QString formatCurrency(double amount);
    QString formatPercentage(double percentage);
    
    Property* m_property;
    MortgageInfo m_mortgageInfo;
    
    // 입력 위젯들
    QDoubleSpinBox *m_propertyPriceSpin;
    QDoubleSpinBox *m_downPaymentSpin;
    QDoubleSpinBox *m_interestRateSpin;
    QSpinBox *m_loanTermSpin;
    QDoubleSpinBox *m_monthlyIncomeSpin;
    QDoubleSpinBox *m_monthlyDebtSpin;
    QComboBox *m_loanTypeCombo;
    QComboBox *m_paymentFrequencyCombo;
    
    // 결과 위젯들
    QLabel *m_loanAmountLabel;
    QLabel *m_monthlyPaymentLabel;
    QLabel *m_totalInterestLabel;
    QLabel *m_totalPaymentLabel;
    QLabel *m_debtToIncomeLabel;
    QLabel *m_qualificationLabel;
    QLabel *m_affordabilityLabel;
    
    // 상환표
    QTableWidget *m_amortizationTable;
    
    // 탭 위젯
    QTabWidget *m_tabWidget;
    
    // 버튼들
    QPushButton *m_calculateBtn;
    QPushButton *m_resetBtn;
    QPushButton *m_exportBtn;
    QPushButton *m_closeBtn;

private slots:
    void onCalculateClicked();
    void onResetClicked();
    void onExportClicked();
    void onInputChanged();
};

class AffordabilityCalculator : public QWidget
{
    Q_OBJECT

public:
    explicit AffordabilityCalculator(QWidget *parent = nullptr);

private:
    void setupUI();
    void calculateAffordability();
    void updateResults();
    void updateResults(double maxPrice, double maxLoan, double maxPayment);
    QString formatCurrency(double amount);
    
    QDoubleSpinBox *m_annualIncomeSpin;
    QDoubleSpinBox *m_monthlyDebtSpin;
    QDoubleSpinBox *m_downPaymentSpin;
    QDoubleSpinBox *m_interestRateSpin;
    QSpinBox *m_loanTermSpin;
    QComboBox *m_debtRatioCombo;
    
    QLabel *m_maxPriceLabel;
    QLabel *m_maxLoanLabel;
    QLabel *m_monthlyPaymentLabel;
    QLabel *m_qualificationLabel;
    
    QPushButton *m_calculateBtn;
    QPushButton *m_resetBtn;

private slots:
    void onCalculateClicked();
    void onResetClicked();
};

#endif // MORTGAGECALCULATOR_H