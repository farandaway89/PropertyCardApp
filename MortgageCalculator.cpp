#include "MortgageCalculator.h"
#include "ModernPropertyCard.h"
#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QHeaderView>
#include <QDebug>
#include <cmath>

MortgageCalculator::MortgageCalculator(const Property& property, QWidget *parent)
    : QDialog(parent), m_property(new Property(property))
{
    setupUI();
    setWindowTitle(QString("대출 계산기 - %1").arg(m_property->address));
    setModal(true);
    resize(900, 700);
    
    // 부동산 가격으로 초기값 설정
    QString priceStr = m_property->price;
    priceStr.remove("₩").remove("억").remove(",");
    double price = priceStr.toDouble() * 100000000; // 억 단위를 원으로 변환
    m_propertyPriceSpin->setValue(price);
    
    calculateAndDisplay();
}

MortgageCalculator::~MortgageCalculator()
{
    delete m_property;
}

void MortgageCalculator::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 탭 위젯
    m_tabWidget = new QTabWidget();
    
    // 대출 계산 탭
    QWidget *calculatorTab = new QWidget();
    QHBoxLayout *calculatorLayout = new QHBoxLayout(calculatorTab);
    
    // 입력 영역
    QGroupBox *inputGroup = new QGroupBox("대출 정보 입력");
    inputGroup->setFixedWidth(350);
    setupInputs();
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->addWidget(inputGroup);
    
    // 결과 영역
    QGroupBox *resultGroup = new QGroupBox("계산 결과");
    setupResults();
    QVBoxLayout *resultLayout = new QVBoxLayout(resultGroup);
    resultLayout->addWidget(resultGroup);
    
    calculatorLayout->addWidget(inputGroup);
    calculatorLayout->addWidget(resultGroup);
    
    // 상환표 탭
    QWidget *amortizationTab = new QWidget();
    QVBoxLayout *amortizationLayout = new QVBoxLayout(amortizationTab);
    setupAmortizationTable();
    amortizationLayout->addWidget(m_amortizationTable);
    
    m_tabWidget->addTab(calculatorTab, "대출 계산");
    m_tabWidget->addTab(amortizationTab, "상환표");
    
    mainLayout->addWidget(m_tabWidget);
    
    // 버튼 영역
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_calculateBtn = new QPushButton("계산하기");
    m_calculateBtn->setStyleSheet("QPushButton { padding: 10px 20px; font-weight: bold; background-color: #4299e1; color: white; border-radius: 6px; }");
    connect(m_calculateBtn, &QPushButton::clicked, this, &MortgageCalculator::onCalculateClicked);
    
    m_resetBtn = new QPushButton("초기화");
    m_resetBtn->setStyleSheet("QPushButton { padding: 10px 20px; font-weight: bold; background-color: #e2e8f0; border-radius: 6px; }");
    connect(m_resetBtn, &QPushButton::clicked, this, &MortgageCalculator::onResetClicked);
    
    m_exportBtn = new QPushButton("내보내기");
    m_exportBtn->setStyleSheet("QPushButton { padding: 10px 20px; font-weight: bold; background-color: #48bb78; color: white; border-radius: 6px; }");
    connect(m_exportBtn, &QPushButton::clicked, this, &MortgageCalculator::onExportClicked);
    
    m_closeBtn = new QPushButton("닫기");
    m_closeBtn->setStyleSheet("QPushButton { padding: 10px 20px; font-weight: bold; background-color: #e53e3e; color: white; border-radius: 6px; }");
    connect(m_closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    
    buttonLayout->addWidget(m_calculateBtn);
    buttonLayout->addWidget(m_resetBtn);
    buttonLayout->addWidget(m_exportBtn);
    buttonLayout->addWidget(m_closeBtn);
    
    mainLayout->addLayout(buttonLayout);
}

void MortgageCalculator::setupInputs()
{
    QWidget *inputWidget = new QWidget();
    QGridLayout *inputLayout = new QGridLayout(inputWidget);
    
    // 부동산 가격
    inputLayout->addWidget(new QLabel("부동산 가격:"), 0, 0);
    m_propertyPriceSpin = new QDoubleSpinBox();
    m_propertyPriceSpin->setRange(0, 10000000000);
    m_propertyPriceSpin->setSuffix(" 원");
    m_propertyPriceSpin->setDecimals(0);
    m_propertyPriceSpin->setValue(0);
    connect(m_propertyPriceSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MortgageCalculator::onInputChanged);
    inputLayout->addWidget(m_propertyPriceSpin, 0, 1);
    
    // 계약금
    inputLayout->addWidget(new QLabel("계약금:"), 1, 0);
    m_downPaymentSpin = new QDoubleSpinBox();
    m_downPaymentSpin->setRange(0, 10000000000);
    m_downPaymentSpin->setSuffix(" 원");
    m_downPaymentSpin->setDecimals(0);
    m_downPaymentSpin->setValue(0);
    connect(m_downPaymentSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MortgageCalculator::onInputChanged);
    inputLayout->addWidget(m_downPaymentSpin, 1, 1);
    
    // 이자율
    inputLayout->addWidget(new QLabel("이자율:"), 2, 0);
    m_interestRateSpin = new QDoubleSpinBox();
    m_interestRateSpin->setRange(0.1, 20.0);
    m_interestRateSpin->setSuffix(" %");
    m_interestRateSpin->setDecimals(2);
    m_interestRateSpin->setValue(3.5);
    connect(m_interestRateSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MortgageCalculator::onInputChanged);
    inputLayout->addWidget(m_interestRateSpin, 2, 1);
    
    // 대출 기간
    inputLayout->addWidget(new QLabel("대출 기간:"), 3, 0);
    m_loanTermSpin = new QSpinBox();
    m_loanTermSpin->setRange(1, 50);
    m_loanTermSpin->setSuffix(" 년");
    m_loanTermSpin->setValue(30);
    connect(m_loanTermSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &MortgageCalculator::onInputChanged);
    inputLayout->addWidget(m_loanTermSpin, 3, 1);
    
    // 월 소득
    inputLayout->addWidget(new QLabel("월 소득:"), 4, 0);
    m_monthlyIncomeSpin = new QDoubleSpinBox();
    m_monthlyIncomeSpin->setRange(0, 100000000);
    m_monthlyIncomeSpin->setSuffix(" 원");
    m_monthlyIncomeSpin->setDecimals(0);
    m_monthlyIncomeSpin->setValue(0);
    connect(m_monthlyIncomeSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MortgageCalculator::onInputChanged);
    inputLayout->addWidget(m_monthlyIncomeSpin, 4, 1);
    
    // 월 부채
    inputLayout->addWidget(new QLabel("월 부채:"), 5, 0);
    m_monthlyDebtSpin = new QDoubleSpinBox();
    m_monthlyDebtSpin->setRange(0, 100000000);
    m_monthlyDebtSpin->setSuffix(" 원");
    m_monthlyDebtSpin->setDecimals(0);
    m_monthlyDebtSpin->setValue(0);
    connect(m_monthlyDebtSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MortgageCalculator::onInputChanged);
    inputLayout->addWidget(m_monthlyDebtSpin, 5, 1);
    
    // 대출 유형
    inputLayout->addWidget(new QLabel("대출 유형:"), 6, 0);
    m_loanTypeCombo = new QComboBox();
    m_loanTypeCombo->addItems(QStringList() << "주택담보대출" << "전세자금대출" << "신용대출");
    inputLayout->addWidget(m_loanTypeCombo, 6, 1);
    
    // 상환 주기
    inputLayout->addWidget(new QLabel("상환 주기:"), 7, 0);
    m_paymentFrequencyCombo = new QComboBox();
    m_paymentFrequencyCombo->addItems(QStringList() << "월 상환" << "분기 상환" << "연 상환");
    inputLayout->addWidget(m_paymentFrequencyCombo, 7, 1);
}

void MortgageCalculator::setupResults()
{
    QWidget *resultWidget = new QWidget();
    QGridLayout *resultLayout = new QGridLayout(resultWidget);
    
    // 대출 금액
    resultLayout->addWidget(new QLabel("대출 금액:"), 0, 0);
    m_loanAmountLabel = new QLabel("₩0");
    m_loanAmountLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    resultLayout->addWidget(m_loanAmountLabel, 0, 1);
    
    // 월 상환액
    resultLayout->addWidget(new QLabel("월 상환액:"), 1, 0);
    m_monthlyPaymentLabel = new QLabel("₩0");
    m_monthlyPaymentLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #e53e3e;");
    resultLayout->addWidget(m_monthlyPaymentLabel, 1, 1);
    
    // 총 이자
    resultLayout->addWidget(new QLabel("총 이자:"), 2, 0);
    m_totalInterestLabel = new QLabel("₩0");
    m_totalInterestLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
    resultLayout->addWidget(m_totalInterestLabel, 2, 1);
    
    // 총 상환액
    resultLayout->addWidget(new QLabel("총 상환액:"), 3, 0);
    m_totalPaymentLabel = new QLabel("₩0");
    m_totalPaymentLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
    resultLayout->addWidget(m_totalPaymentLabel, 3, 1);
    
    // 부채비율
    resultLayout->addWidget(new QLabel("부채비율:"), 4, 0);
    m_debtToIncomeLabel = new QLabel("0%");
    m_debtToIncomeLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
    resultLayout->addWidget(m_debtToIncomeLabel, 4, 1);
    
    // 대출 자격
    resultLayout->addWidget(new QLabel("대출 자격:"), 5, 0);
    m_qualificationLabel = new QLabel("미확인");
    m_qualificationLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #e53e3e;");
    resultLayout->addWidget(m_qualificationLabel, 5, 1);
    
    // 감당 가능성
    resultLayout->addWidget(new QLabel("감당 가능성:"), 6, 0);
    m_affordabilityLabel = new QLabel("미확인");
    m_affordabilityLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
    resultLayout->addWidget(m_affordabilityLabel, 6, 1);
}

void MortgageCalculator::setupAmortizationTable()
{
    m_amortizationTable = new QTableWidget();
    m_amortizationTable->setColumnCount(6);
    m_amortizationTable->setHorizontalHeaderLabels(QStringList() 
        << "회차" << "월 상환액" << "원금" << "이자" << "잔여 대출" << "누적 이자");
    
    m_amortizationTable->horizontalHeader()->setStretchLastSection(true);
    m_amortizationTable->setAlternatingRowColors(true);
    m_amortizationTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

MortgageInfo MortgageCalculator::calculateMortgage()
{
    MortgageInfo info;
    
    info.propertyPrice = m_propertyPriceSpin->value();
    info.downPayment = m_downPaymentSpin->value();
    info.loanAmount = info.propertyPrice - info.downPayment;
    info.interestRate = m_interestRateSpin->value() / 100.0;
    info.loanTerm = m_loanTermSpin->value();
    info.monthlyIncome = m_monthlyIncomeSpin->value();
    
    if (info.loanAmount <= 0) {
        return info;
    }
    
    // 월 상환액 계산 (원리금균등상환)
    double monthlyRate = info.interestRate / 12.0;
    int totalPayments = info.loanTerm * 12;
    
    if (monthlyRate > 0) {
        info.monthlyPayment = info.loanAmount * 
            (monthlyRate * pow(1 + monthlyRate, totalPayments)) / 
            (pow(1 + monthlyRate, totalPayments) - 1);
    } else {
        info.monthlyPayment = info.loanAmount / totalPayments;
    }
    
    info.totalPayment = info.monthlyPayment * totalPayments;
    info.totalInterest = info.totalPayment - info.loanAmount;
    
    // 부채비율 계산
    double monthlyDebt = m_monthlyDebtSpin->value();
    double totalMonthlyDebt = info.monthlyPayment + monthlyDebt;
    info.debtToIncomeRatio = (totalMonthlyDebt / info.monthlyIncome) * 100.0;
    
    // 대출 자격 확인 (부채비율 40% 이하)
    info.isQualified = info.debtToIncomeRatio <= 40.0;
    
    return info;
}

void MortgageCalculator::updateCalculations()
{
    m_mortgageInfo = calculateMortgage();
    
    // 결과 업데이트
    m_loanAmountLabel->setText(formatCurrency(m_mortgageInfo.loanAmount));
    m_monthlyPaymentLabel->setText(formatCurrency(m_mortgageInfo.monthlyPayment));
    m_totalInterestLabel->setText(formatCurrency(m_mortgageInfo.totalInterest));
    m_totalPaymentLabel->setText(formatCurrency(m_mortgageInfo.totalPayment));
    m_debtToIncomeLabel->setText(formatPercentage(m_mortgageInfo.debtToIncomeRatio));
    
    // 자격 상태 업데이트
    updateQualificationStatus();
    
    // 상환표 업데이트
    updateAmortizationTable();
}

void MortgageCalculator::updateQualificationStatus()
{
    if (m_mortgageInfo.monthlyIncome <= 0) {
        m_qualificationLabel->setText("소득 정보 필요");
        m_qualificationLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #a0aec0;");
        m_affordabilityLabel->setText("소득을 입력해주세요");
        return;
    }
    
    if (m_mortgageInfo.isQualified) {
        m_qualificationLabel->setText("✓ 대출 가능");
        m_qualificationLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #48bb78;");
        m_affordabilityLabel->setText("안전한 수준의 대출입니다");
    } else {
        m_qualificationLabel->setText("✗ 대출 어려움");
        m_qualificationLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #e53e3e;");
        m_affordabilityLabel->setText("부채비율이 높습니다. 계약금을 늘리거나 소득을 늘려보세요");
    }
}

void MortgageCalculator::updateAmortizationTable()
{
    if (m_mortgageInfo.loanAmount <= 0) {
        m_amortizationTable->setRowCount(0);
        return;
    }
    
    int totalPayments = m_mortgageInfo.loanTerm * 12;
    m_amortizationTable->setRowCount(totalPayments);
    
    double remainingBalance = m_mortgageInfo.loanAmount;
    double monthlyRate = m_mortgageInfo.interestRate / 12.0;
    double totalInterestPaid = 0.0;
    
    for (int i = 0; i < totalPayments; ++i) {
        double interestPayment = remainingBalance * monthlyRate;
        double principalPayment = m_mortgageInfo.monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;
        totalInterestPaid += interestPayment;
        
        // 회차
        m_amortizationTable->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        
        // 월 상환액
        m_amortizationTable->setItem(i, 1, new QTableWidgetItem(formatCurrency(m_mortgageInfo.monthlyPayment)));
        
        // 원금
        m_amortizationTable->setItem(i, 2, new QTableWidgetItem(formatCurrency(principalPayment)));
        
        // 이자
        m_amortizationTable->setItem(i, 3, new QTableWidgetItem(formatCurrency(interestPayment)));
        
        // 잔여 대출
        m_amortizationTable->setItem(i, 4, new QTableWidgetItem(formatCurrency(remainingBalance)));
        
        // 누적 이자
        m_amortizationTable->setItem(i, 5, new QTableWidgetItem(formatCurrency(totalInterestPaid)));
    }
}

QString MortgageCalculator::formatCurrency(double amount)
{
    if (amount >= 100000000) {
        return QString("₩%1억").arg(amount / 100000000, 0, 'f', 1);
    } else if (amount >= 10000) {
        return QString("₩%1만").arg(amount / 10000, 0, 'f', 0);
    } else {
        return QString("₩%1").arg(amount, 0, 'f', 0);
    }
}

QString MortgageCalculator::formatPercentage(double percentage)
{
    return QString("%1%").arg(percentage, 0, 'f', 1);
}

void MortgageCalculator::calculateAndDisplay()
{
    updateCalculations();
}

void MortgageCalculator::onCalculateClicked()
{
    calculateAndDisplay();
}

void MortgageCalculator::onResetClicked()
{
    m_propertyPriceSpin->setValue(0);
    m_downPaymentSpin->setValue(0);
    m_interestRateSpin->setValue(3.5);
    m_loanTermSpin->setValue(30);
    m_monthlyIncomeSpin->setValue(0);
    m_monthlyDebtSpin->setValue(0);
    m_loanTypeCombo->setCurrentIndex(0);
    m_paymentFrequencyCombo->setCurrentIndex(0);
    
    calculateAndDisplay();
}

void MortgageCalculator::onExportClicked()
{
    QString filename = QFileDialog::getSaveFileName(this, "대출 계산 결과 내보내기", "mortgage_calculation.txt", "Text Files (*.txt)");
    if (filename.isEmpty()) return;
    
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "오류", "파일을 저장할 수 없습니다.");
        return;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    
    out << "=== 대출 계산 결과 ===\n\n";
    out << "부동산 주소: " << m_property->address << "\n";
    out << "부동산 가격: " << formatCurrency(m_mortgageInfo.propertyPrice) << "\n";
    out << "계약금: " << formatCurrency(m_mortgageInfo.downPayment) << "\n";
    out << "대출 금액: " << formatCurrency(m_mortgageInfo.loanAmount) << "\n";
    out << "이자율: " << formatPercentage(m_mortgageInfo.interestRate * 100) << "\n";
    out << "대출 기간: " << m_mortgageInfo.loanTerm << "년\n";
    out << "월 상환액: " << formatCurrency(m_mortgageInfo.monthlyPayment) << "\n";
    out << "총 이자: " << formatCurrency(m_mortgageInfo.totalInterest) << "\n";
    out << "총 상환액: " << formatCurrency(m_mortgageInfo.totalPayment) << "\n";
    out << "부채비율: " << formatPercentage(m_mortgageInfo.debtToIncomeRatio) << "\n";
    out << "대출 자격: " << (m_mortgageInfo.isQualified ? "가능" : "어려움") << "\n\n";
    
    out << "=== 상환표 ===\n";
    out << "회차\t월상환액\t원금\t이자\t잔여대출\t누적이자\n";
    
    for (int i = 0; i < m_amortizationTable->rowCount(); ++i) {
        for (int j = 0; j < m_amortizationTable->columnCount(); ++j) {
            QTableWidgetItem *item = m_amortizationTable->item(i, j);
            if (item) {
                out << item->text() << "\t";
            }
        }
        out << "\n";
    }
    
    file.close();
    QMessageBox::information(this, "내보내기 완료", "대출 계산 결과가 성공적으로 내보내졌습니다.");
}

void MortgageCalculator::onInputChanged()
{
    calculateAndDisplay();
}

// AffordabilityCalculator 구현
AffordabilityCalculator::AffordabilityCalculator(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void AffordabilityCalculator::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    QGroupBox *inputGroup = new QGroupBox("소득 및 부채 정보");
    QGridLayout *inputLayout = new QGridLayout(inputGroup);
    
    // 연 소득
    inputLayout->addWidget(new QLabel("연 소득:"), 0, 0);
    m_annualIncomeSpin = new QDoubleSpinBox();
    m_annualIncomeSpin->setRange(0, 1000000000);
    m_annualIncomeSpin->setSuffix(" 원");
    m_annualIncomeSpin->setDecimals(0);
    inputLayout->addWidget(m_annualIncomeSpin, 0, 1);
    
    // 월 부채
    inputLayout->addWidget(new QLabel("월 부채:"), 1, 0);
    m_monthlyDebtSpin = new QDoubleSpinBox();
    m_monthlyDebtSpin->setRange(0, 100000000);
    m_monthlyDebtSpin->setSuffix(" 원");
    m_monthlyDebtSpin->setDecimals(0);
    inputLayout->addWidget(m_monthlyDebtSpin, 1, 1);
    
    // 계약금
    inputLayout->addWidget(new QLabel("계약금:"), 2, 0);
    m_downPaymentSpin = new QDoubleSpinBox();
    m_downPaymentSpin->setRange(0, 10000000000);
    m_downPaymentSpin->setSuffix(" 원");
    m_downPaymentSpin->setDecimals(0);
    inputLayout->addWidget(m_downPaymentSpin, 2, 1);
    
    // 이자율
    inputLayout->addWidget(new QLabel("이자율:"), 3, 0);
    m_interestRateSpin = new QDoubleSpinBox();
    m_interestRateSpin->setRange(0.1, 20.0);
    m_interestRateSpin->setSuffix(" %");
    m_interestRateSpin->setDecimals(2);
    m_interestRateSpin->setValue(3.5);
    inputLayout->addWidget(m_interestRateSpin, 3, 1);
    
    // 대출 기간
    inputLayout->addWidget(new QLabel("대출 기간:"), 4, 0);
    m_loanTermSpin = new QSpinBox();
    m_loanTermSpin->setRange(1, 50);
    m_loanTermSpin->setSuffix(" 년");
    m_loanTermSpin->setValue(30);
    inputLayout->addWidget(m_loanTermSpin, 4, 1);
    
    // 부채비율
    inputLayout->addWidget(new QLabel("부채비율:"), 5, 0);
    m_debtRatioCombo = new QComboBox();
    m_debtRatioCombo->addItems(QStringList() << "30%" << "35%" << "40%" << "45%" << "50%");
    m_debtRatioCombo->setCurrentIndex(2); // 40%
    inputLayout->addWidget(m_debtRatioCombo, 5, 1);
    
    mainLayout->addWidget(inputGroup);
    
    // 결과 영역
    QGroupBox *resultGroup = new QGroupBox("계산 결과");
    QGridLayout *resultLayout = new QGridLayout(resultGroup);
    
    resultLayout->addWidget(new QLabel("최대 구매 가능 가격:"), 0, 0);
    m_maxPriceLabel = new QLabel("₩0");
    m_maxPriceLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748;");
    resultLayout->addWidget(m_maxPriceLabel, 0, 1);
    
    resultLayout->addWidget(new QLabel("최대 대출 가능 금액:"), 1, 0);
    m_maxLoanLabel = new QLabel("₩0");
    m_maxLoanLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #4299e1;");
    resultLayout->addWidget(m_maxLoanLabel, 1, 1);
    
    resultLayout->addWidget(new QLabel("월 상환 가능 금액:"), 2, 0);
    m_monthlyPaymentLabel = new QLabel("₩0");
    m_monthlyPaymentLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
    resultLayout->addWidget(m_monthlyPaymentLabel, 2, 1);
    
    resultLayout->addWidget(new QLabel("대출 자격:"), 3, 0);
    m_qualificationLabel = new QLabel("미확인");
    m_qualificationLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
    resultLayout->addWidget(m_qualificationLabel, 3, 1);
    
    mainLayout->addWidget(resultGroup);
    
    // 버튼 영역
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_calculateBtn = new QPushButton("계산하기");
    m_calculateBtn->setStyleSheet("QPushButton { padding: 10px 20px; font-weight: bold; background-color: #4299e1; color: white; border-radius: 6px; }");
    connect(m_calculateBtn, &QPushButton::clicked, this, &AffordabilityCalculator::onCalculateClicked);
    
    m_resetBtn = new QPushButton("초기화");
    m_resetBtn->setStyleSheet("QPushButton { padding: 10px 20px; font-weight: bold; background-color: #e2e8f0; border-radius: 6px; }");
    connect(m_resetBtn, &QPushButton::clicked, this, &AffordabilityCalculator::onResetClicked);
    
    buttonLayout->addWidget(m_calculateBtn);
    buttonLayout->addWidget(m_resetBtn);
    
    mainLayout->addLayout(buttonLayout);
}

void AffordabilityCalculator::calculateAffordability()
{
    double annualIncome = m_annualIncomeSpin->value();
    double monthlyIncome = annualIncome / 12.0;
    double monthlyDebt = m_monthlyDebtSpin->value();
    double downPayment = m_downPaymentSpin->value();
    double interestRate = m_interestRateSpin->value() / 100.0;
    int loanTerm = m_loanTermSpin->value();
    
    // 부채비율에서 최대 월 상환 가능 금액 계산
    QString debtRatioStr = m_debtRatioCombo->currentText();
    debtRatioStr.remove("%");
    double maxDebtRatio = debtRatioStr.toDouble() / 100.0;
    
    double maxMonthlyPayment = (monthlyIncome * maxDebtRatio) - monthlyDebt;
    
    if (maxMonthlyPayment <= 0) {
        m_maxPriceLabel->setText("₩0");
        m_maxLoanLabel->setText("₩0");
        m_monthlyPaymentLabel->setText("₩0");
        m_qualificationLabel->setText("소득이 부족합니다");
        m_qualificationLabel->setStyleSheet("font-size: 14px; color: #e53e3e;");
        return;
    }
    
    // 최대 대출 가능 금액 계산
    double monthlyRate = interestRate / 12.0;
    int totalPayments = loanTerm * 12;
    
    double maxLoanAmount;
    if (monthlyRate > 0) {
        maxLoanAmount = maxMonthlyPayment * 
            (pow(1 + monthlyRate, totalPayments) - 1) / 
            (monthlyRate * pow(1 + monthlyRate, totalPayments));
    } else {
        maxLoanAmount = maxMonthlyPayment * totalPayments;
    }
    
    double maxPropertyPrice = maxLoanAmount + downPayment;
    
    // 결과 업데이트
    updateResults(maxPropertyPrice, maxLoanAmount, maxMonthlyPayment);
}

void AffordabilityCalculator::updateResults(double maxPrice, double maxLoan, double maxPayment)
{
    m_maxPriceLabel->setText(formatCurrency(maxPrice));
    m_maxLoanLabel->setText(formatCurrency(maxLoan));
    m_monthlyPaymentLabel->setText(formatCurrency(maxPayment));
    
    if (maxPrice > 0) {
        m_qualificationLabel->setText("✓ 대출 가능");
        m_qualificationLabel->setStyleSheet("font-size: 14px; color: #48bb78;");
    } else {
        m_qualificationLabel->setText("✗ 대출 어려움");
        m_qualificationLabel->setStyleSheet("font-size: 14px; color: #e53e3e;");
    }
}

QString AffordabilityCalculator::formatCurrency(double amount)
{
    if (amount >= 100000000) {
        return QString("₩%1억").arg(amount / 100000000, 0, 'f', 1);
    } else if (amount >= 10000) {
        return QString("₩%1만").arg(amount / 10000, 0, 'f', 0);
    } else {
        return QString("₩%1").arg(amount, 0, 'f', 0);
    }
}

void AffordabilityCalculator::onCalculateClicked()
{
    calculateAffordability();
}

void AffordabilityCalculator::onResetClicked()
{
    m_annualIncomeSpin->setValue(0);
    m_monthlyDebtSpin->setValue(0);
    m_downPaymentSpin->setValue(0);
    m_interestRateSpin->setValue(3.5);
    m_loanTermSpin->setValue(30);
    m_debtRatioCombo->setCurrentIndex(2);
    
    m_maxPriceLabel->setText("₩0");
    m_maxLoanLabel->setText("₩0");
    m_monthlyPaymentLabel->setText("₩0");
    m_qualificationLabel->setText("미확인");
    m_qualificationLabel->setStyleSheet("font-size: 14px; color: #4a5568;");
}