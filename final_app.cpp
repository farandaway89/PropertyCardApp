#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QGroupBox>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QWebEngineView>
#include <QSlider>
#include <QMessageBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QStackedWidget>
#include <QCheckBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QFont>
#include <QBrush>
#include <QColor>
#include <QDebug>
#include "final_app.h"
#include "PropertyDetailDialog.h"

FinalApp::FinalApp(QWidget *parent) : QWidget(parent), m_darkMode(false)
{
    setupUI();
}

void FinalApp::setupUI()
{
    setWindowTitle("🏠 스마트 부동산 검색 - 최종 버전");
    setMinimumSize(1400, 900);
    resize(1600, 1000);
    
    // 데이터베이스 연결 초기화
    m_dbConnected = false;
    
    // 언어 설정 초기화
    m_englishMode = false;

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // 상단 네비게이션 바
    QFrame *navBar = new QFrame();
    navBar->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2); padding: 0px;");
    navBar->setFixedHeight(70);
    QHBoxLayout *navLayout = new QHBoxLayout(navBar);
    navLayout->setContentsMargins(20, 0, 20, 0);
    navLayout->setSpacing(20);

    // 로고/제목
    m_logoLabel = new QLabel("🏠 스마트 부동산 검색");
    m_logoLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: white;");
    navLayout->addWidget(m_logoLabel);

    navLayout->addStretch();

    // 네비게이션 버튼들
    m_searchTabBtn = new QPushButton("🔍 검색");
    m_searchTabBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 15px 30px; font-size: 16px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #3182ce; } QPushButton:pressed { background-color: #2c5282; }");
    m_searchTabBtn->setFixedHeight(50);
    connect(m_searchTabBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(0); });
    navLayout->addWidget(m_searchTabBtn);

    m_mapTabBtn = new QPushButton("🗺️ 지도");
    m_mapTabBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: 2px solid white; padding: 13px 28px; font-size: 16px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: white; color: #2d3748; }");
    m_mapTabBtn->setFixedHeight(50);
    connect(m_mapTabBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(1); });
    navLayout->addWidget(m_mapTabBtn);

    m_favoritesTabBtn = new QPushButton("❤️ 즐겨찾기");
    m_favoritesTabBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: 2px solid white; padding: 13px 28px; font-size: 16px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: white; color: #2d3748; }");
    m_favoritesTabBtn->setFixedHeight(50);
    connect(m_favoritesTabBtn, &QPushButton::clicked, [this]() { 
        m_stackedWidget->setCurrentIndex(2); 
        updateFavoritesList(); 
    });
    navLayout->addWidget(m_favoritesTabBtn);

    m_settingsTabBtn = new QPushButton("⚙️ 설정");
    m_settingsTabBtn->setStyleSheet("QPushButton { background-color: transparent; color: white; border: 2px solid white; padding: 13px 28px; font-size: 16px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: white; color: #2d3748; }");
    m_settingsTabBtn->setFixedHeight(50);
    connect(m_settingsTabBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(3); });
    navLayout->addWidget(m_settingsTabBtn);

    mainLayout->addWidget(navBar);

    // 스택 위젯
    m_stackedWidget = new QStackedWidget();
    m_stackedWidget->setStyleSheet("QStackedWidget { background-color: #f7fafc; }");

    // 탭들을 올바른 순서로 설정
    setupSearchTab();    // 인덱스 0
    setupMapTab();       // 인덱스 1
    setupFavoritesTab(); // 인덱스 2
    setupSettingsTab();  // 인덱스 3

    mainLayout->addWidget(m_stackedWidget);
}

void FinalApp::setupSearchTab()
{
    qDebug() << "setupSearchTab() called";
    m_searchTab = new QWidget();
    QHBoxLayout *mainLayout = new QHBoxLayout(m_searchTab);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // 왼쪽 필터 패널
    QFrame *filterPanel = new QFrame();
    filterPanel->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    filterPanel->setFixedWidth(500);  // 650에서 500으로 줄임
    QVBoxLayout *filterLayout = new QVBoxLayout(filterPanel);

    // 검색 섹션
    m_searchTitle = new QLabel("🔍 검색");
    m_searchTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748; margin-bottom: 10px; padding: 8px 5px; min-width: 100px; min-height: 30px;");
    m_searchTitle->setMinimumHeight(25);
    filterLayout->addWidget(m_searchTitle);

    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("주소, 지역명, 아파트명으로 검색...");
    m_searchEdit->setStyleSheet("QLineEdit { padding: 12px; border: 2px solid #e2e8f0; border-radius: 8px; font-size: 14px; min-width: 300px; } QLineEdit:focus { border-color: #4299e1; }");
    m_searchEdit->setFixedHeight(45);
    m_searchEdit->setMinimumWidth(320);  // 최소 너비를 더 늘림
    filterLayout->addWidget(m_searchEdit);

    m_searchButton = new QPushButton("검색하기");
    m_searchButton->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #3182ce; }");
    m_searchButton->setFixedHeight(45);
    connect(m_searchButton, &QPushButton::clicked, this, &FinalApp::onSearchClicked);
    filterLayout->addWidget(m_searchButton);

    // 필터 및 초기화 버튼 추가
    QHBoxLayout *filterButtonLayout = new QHBoxLayout();
    
    m_filterButton = new QPushButton("필터 적용");
    m_filterButton->setStyleSheet("QPushButton { background-color: #48bb78; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #38a169; }");
    m_filterButton->setFixedHeight(45);
    connect(m_filterButton, &QPushButton::clicked, this, &FinalApp::onFilterClicked);
    filterButtonLayout->addWidget(m_filterButton);
    
    m_resetButton = new QPushButton("초기화");
    m_resetButton->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #dd6b20; }");
    m_resetButton->setFixedHeight(45);
    connect(m_resetButton, &QPushButton::clicked, this, &FinalApp::onResetClicked);
    filterButtonLayout->addWidget(m_resetButton);
    
    m_refreshButton = new QPushButton("🔄 새로고침");
    m_refreshButton->setStyleSheet("QPushButton { background-color: #9f7aea; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #805ad5; }");
    m_refreshButton->setFixedHeight(45);
    connect(m_refreshButton, &QPushButton::clicked, this, &FinalApp::refreshPropertyList);
    filterButtonLayout->addWidget(m_refreshButton);
    
    filterLayout->addLayout(filterButtonLayout);
    filterLayout->addSpacing(20);

    // 가격 필터
    m_priceTitle = new QLabel("💰 가격 범위");
    m_priceTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 8px; padding: 6px 5px; min-width: 120px; min-height: 25px;");
    m_priceTitle->setMinimumHeight(20);
    filterLayout->addWidget(m_priceTitle);

    QHBoxLayout *priceLayout = new QHBoxLayout();
    priceLayout->setSpacing(8);  // 요소 간 간격 설정
    
    m_minPriceSpin = new QSpinBox();
    m_minPriceSpin->setRange(0, 100000);
    m_minPriceSpin->setSuffix("만원");
    m_minPriceSpin->setValue(0);
    m_minPriceSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; min-width: 100px; }");
    m_minPriceSpin->setFixedHeight(35);
    m_minPriceSpin->setMinimumWidth(100);  // 최소 너비 설정
    priceLayout->addWidget(m_minPriceSpin);

    QLabel *priceLabel = new QLabel("~");
    priceLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #4a5568; min-width: 20px;");
    priceLabel->setAlignment(Qt::AlignCenter);
    priceLabel->setMinimumWidth(20);  // 최소 너비 설정
    priceLayout->addWidget(priceLabel);

    m_maxPriceSpin = new QSpinBox();
    m_maxPriceSpin->setRange(0, 100000);
    m_maxPriceSpin->setSuffix("만원");
    m_maxPriceSpin->setValue(100000);
    m_maxPriceSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; min-width: 100px; }");
    m_maxPriceSpin->setFixedHeight(35);
    m_maxPriceSpin->setMinimumWidth(100);  // 최소 너비 설정
    priceLayout->addWidget(m_maxPriceSpin);
    filterLayout->addLayout(priceLayout);

    // 침실/욕실 필터
    m_roomsTitle = new QLabel("🛏️ 침실/욕실");
    m_roomsTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 8px; margin-top: 10px; padding: 6px 5px; min-width: 120px; min-height: 25px;");
    filterLayout->addWidget(m_roomsTitle);

    QHBoxLayout *bedsLayout = new QHBoxLayout();
    bedsLayout->setSpacing(8);  // 요소 간 간격 설정
    
    m_bedsLabel = new QLabel("침실:");
    m_bedsLabel->setStyleSheet("font-size: 12px; color: #4a5568; padding: 2px; min-width: 40px;");
    m_bedsLabel->setMinimumHeight(20);
    m_bedsLabel->setMinimumWidth(40);  // 최소 너비 설정
    bedsLayout->addWidget(m_bedsLabel);
    
    m_minBedsSpin = new QSpinBox();
    m_minBedsSpin->setRange(0, 10);
    m_minBedsSpin->setValue(0);
    m_minBedsSpin->setStyleSheet("QSpinBox { padding: 6px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 4px; min-width: 60px; }");
    m_minBedsSpin->setFixedHeight(30);
    m_minBedsSpin->setMinimumWidth(60);  // 최소 너비 설정
    bedsLayout->addWidget(m_minBedsSpin);
    
    QLabel *bedsSeparator = new QLabel("~");
    bedsSeparator->setStyleSheet("font-size: 12px; color: #4a5568; min-width: 15px;");
    bedsSeparator->setAlignment(Qt::AlignCenter);
    bedsSeparator->setMinimumWidth(15);  // 최소 너비 설정
    bedsLayout->addWidget(bedsSeparator);
    
    m_maxBedsSpin = new QSpinBox();
    m_maxBedsSpin->setRange(0, 10);
    m_maxBedsSpin->setValue(10);
    m_maxBedsSpin->setStyleSheet("QSpinBox { padding: 6px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 4px; min-width: 60px; }");
    m_maxBedsSpin->setFixedHeight(30);
    m_maxBedsSpin->setMinimumWidth(60);  // 최소 너비 설정
    bedsLayout->addWidget(m_maxBedsSpin);
    filterLayout->addLayout(bedsLayout);

    QHBoxLayout *bathsLayout = new QHBoxLayout();
    bathsLayout->setSpacing(8);  // 요소 간 간격 설정
    
    m_bathsLabel = new QLabel("욕실:");
    m_bathsLabel->setStyleSheet("font-size: 12px; color: #4a5568; padding: 2px; min-width: 40px;");
    m_bathsLabel->setMinimumHeight(20);
    m_bathsLabel->setMinimumWidth(40);  // 최소 너비 설정
    bathsLayout->addWidget(m_bathsLabel);
    
    m_minBathsSpin = new QSpinBox();
    m_minBathsSpin->setRange(0, 10);
    m_minBathsSpin->setValue(0);
    m_minBathsSpin->setStyleSheet("QSpinBox { padding: 6px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 4px; min-width: 60px; }");
    m_minBathsSpin->setFixedHeight(30);
    m_minBathsSpin->setMinimumWidth(60);  // 최소 너비 설정
    bathsLayout->addWidget(m_minBathsSpin);
    
    QLabel *bathsSeparator = new QLabel("~");
    bathsSeparator->setStyleSheet("font-size: 12px; color: #4a5568; min-width: 15px;");
    bathsSeparator->setAlignment(Qt::AlignCenter);
    bathsSeparator->setMinimumWidth(15);  // 최소 너비 설정
    bathsLayout->addWidget(bathsSeparator);
    
    m_maxBathsSpin = new QSpinBox();
    m_maxBathsSpin->setRange(0, 10);
    m_maxBathsSpin->setValue(10);
    m_maxBathsSpin->setStyleSheet("QSpinBox { padding: 6px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 4px; min-width: 60px; }");
    m_maxBathsSpin->setFixedHeight(30);
    m_maxBathsSpin->setMinimumWidth(60);  // 최소 너비 설정
    bathsLayout->addWidget(m_maxBathsSpin);
    filterLayout->addLayout(bathsLayout);

    // 타입 필터
    m_typeTitle = new QLabel("🏠 부동산 타입");
    m_typeTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 8px; margin-top: 10px; padding: 6px 5px; min-width: 120px; min-height: 25px;");
    filterLayout->addWidget(m_typeTitle);

    m_typeCombo = new QComboBox();
    m_typeCombo->addItems(QStringList() << "전체" << "아파트" << "빌라" << "단독주택" << "오피스텔" << "상가" << "원룸" << "투룸");
    m_typeCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    m_typeCombo->setFixedHeight(35);
    filterLayout->addWidget(m_typeCombo);

    // 상태 필터
    m_statusTitle = new QLabel("📋 거래 상태");
    m_statusTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 8px; margin-top: 10px; padding: 6px 5px; min-width: 120px; min-height: 25px;");
    filterLayout->addWidget(m_statusTitle);

    m_statusCombo = new QComboBox();
    m_statusCombo->addItems(QStringList() << "전체" << "매매" << "전세" << "월세" << "계약완료" << "예약중");
    m_statusCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    m_statusCombo->setFixedHeight(35);
    filterLayout->addWidget(m_statusCombo);

    // 신뢰도 필터
    m_trustTitle = new QLabel("⭐ 신뢰도");
    m_trustTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 8px; margin-top: 10px; padding: 6px 5px; min-width: 120px; min-height: 25px;");
    filterLayout->addWidget(m_trustTitle);

    m_trustSlider = new QSlider(Qt::Horizontal);
    m_trustSlider->setRange(0, 100);
    m_trustSlider->setValue(0);
    m_trustSlider->setFixedHeight(25);
    m_trustSlider->setStyleSheet("QSlider::groove:horizontal { border: 1px solid #e2e8f0; height: 6px; background: #e2e8f0; border-radius: 3px; } QSlider::handle:horizontal { background: #4299e1; border: 1px solid #4299e1; width: 18px; margin: -6px 0; border-radius: 9px; }");
    filterLayout->addWidget(m_trustSlider);

    m_trustValueLabel = new QLabel("0% 이상");
    m_trustValueLabel->setStyleSheet("font-size: 12px; color: #4299e1; font-weight: bold; padding: 2px;");
    m_trustValueLabel->setMinimumHeight(20);
    filterLayout->addWidget(m_trustValueLabel);

    // 정렬 필터
    m_sortTitle = new QLabel("📊 정렬 기준");
    m_sortTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 8px; margin-top: 10px; padding: 6px 5px; min-width: 120px; min-height: 25px;");
    filterLayout->addWidget(m_sortTitle);

    m_sortCombo = new QComboBox();
    m_sortCombo->addItems(QStringList() << "가격 낮은순" << "가격 높은순" << "최신순" << "신뢰도 높은순" << "면적 큰순" << "면적 작은순");
    m_sortCombo->setStyleSheet("QComboBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    m_sortCombo->setFixedHeight(35);
    filterLayout->addWidget(m_sortCombo);

    filterLayout->addStretch();

    // 필터 버튼들
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_filterButton = new QPushButton("필터 적용");
    m_filterButton->setStyleSheet("QPushButton { background-color: #48bb78; color: white; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #38a169; }");
    m_filterButton->setFixedHeight(40);
    connect(m_filterButton, &QPushButton::clicked, this, &FinalApp::onFilterClicked);
    buttonLayout->addWidget(m_filterButton);

    m_resetButton = new QPushButton("초기화");
    m_resetButton->setStyleSheet("QPushButton { background-color: #e2e8f0; color: #4a5568; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #cbd5e0; }");
    m_resetButton->setFixedHeight(40);
    connect(m_resetButton, &QPushButton::clicked, this, &FinalApp::onResetClicked);
    buttonLayout->addWidget(m_resetButton);

    filterLayout->addLayout(buttonLayout);

    mainLayout->addWidget(filterPanel);

    // 오른쪽 결과 패널
    QFrame *resultPanel = new QFrame();
    resultPanel->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    QVBoxLayout *resultLayout = new QVBoxLayout(resultPanel);

    m_resultTitle = new QLabel("🏠 검색 결과");
    m_resultTitle->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748; margin-bottom: 20px;");
    resultLayout->addWidget(m_resultTitle);

    // 부동산 목록 (테이블 형태)
    m_propertyTable = new QTableWidget();
    m_propertyTable->setColumnCount(6);
    QStringList headers;
    headers << "이미지" << "주소" << "가격" << "타입" << "상세정보" << "액션";
    m_propertyTable->setHorizontalHeaderLabels(headers);
    m_propertyTable->setStyleSheet("QTableWidget { border: 1px solid #e2e8f0; border-radius: 8px; } QHeaderView::section { background-color: #f7fafc; padding: 10px; border: none; font-weight: bold; }");
    m_propertyTable->horizontalHeader()->setStretchLastSection(true);
    m_propertyTable->setAlternatingRowColors(true);
    m_propertyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_propertyTable->setRowCount(50);
    
    // 컬럼 너비 설정 (버튼 공간 확보를 위해 조정)
    m_propertyTable->setColumnWidth(0, 70);   // 이미지
    m_propertyTable->setColumnWidth(1, 280);  // 주소
    m_propertyTable->setColumnWidth(2, 120);  // 가격
    m_propertyTable->setColumnWidth(3, 70);   // 타입
    m_propertyTable->setColumnWidth(4, 300);  // 상세정보
    m_propertyTable->setColumnWidth(5, 200);  // 액션 (더 넓은 공간)
    
    // 행 높이 설정 (상세정보가 2줄이므로 더 높게)
    m_propertyTable->verticalHeader()->setDefaultSectionSize(70);

    // 데이터베이스 연결 시도
    QList<Property> properties;
    if (connectToDatabase()) {
        qDebug() << "데이터베이스에 연결되었습니다.";
        // 데이터베이스에서 부동산 데이터 로드
        properties = loadPropertiesFromDatabase();
        if (!properties.isEmpty()) {
            qDebug() << "데이터베이스에서" << properties.size() << "개의 부동산을 로드했습니다.";
            // 즐겨찾기 데이터베이스에서 로드
            loadFavoritesFromDatabase();
        } else {
            qDebug() << "데이터베이스가 비어있어 샘플 데이터를 사용합니다.";
            properties = generateSampleProperties();
        }
    } else {
        qDebug() << "데이터베이스 연결 실패. 샘플 데이터를 사용합니다.";
        properties = generateSampleProperties();
    }
    
    qDebug() << "총" << properties.size() << "개의 부동산 데이터를 로드했습니다.";
    
    // 테이블 행 수 설정
    m_propertyTable->setRowCount(properties.size());

    for (int i = 0; i < properties.size(); ++i) {
        const Property& property = properties[i];
        
        // 이미지 (간단한 아이콘)
        QLabel *imageLabel = new QLabel("🏠");
        imageLabel->setStyleSheet("font-size: 24px; text-align: center;");
        imageLabel->setAlignment(Qt::AlignCenter);
        m_propertyTable->setCellWidget(i, 0, imageLabel);
        
        // 주소
        QTableWidgetItem *addressItem = new QTableWidgetItem(property.address);
        addressItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        addressItem->setFont(QFont("Arial", 12, QFont::Bold));
        addressItem->setForeground(QBrush(QColor("#2d3748")));
        m_propertyTable->setItem(i, 1, addressItem);
        
        // 가격
        QString priceText = QString("₩%1").arg(property.price);
        QTableWidgetItem *priceItem = new QTableWidgetItem(priceText);
        priceItem->setTextAlignment(Qt::AlignCenter);
        priceItem->setFont(QFont("Arial", 14, QFont::Bold));
        priceItem->setForeground(QBrush(QColor("#e53e3e")));
        m_propertyTable->setItem(i, 2, priceItem);
        
        // 타입
        QTableWidgetItem *typeItem = new QTableWidgetItem(property.propertyType);
        typeItem->setTextAlignment(Qt::AlignCenter);
        typeItem->setForeground(QBrush(QColor("#4299e1")));
        m_propertyTable->setItem(i, 3, typeItem);
        
        // 상세정보 (더 풍부한 정보)
        QString detailText = QString("침실: %1개 | 욕실: %2개 | 면적: %3㎡ | 신뢰도: %4%\n건물연도: %5년 | 관리비: %6만원 | 주차: %7대 | 엘리베이터: %8")
                            .arg(2 + (i % 4))    // 침실 (2-5개)
                            .arg(1 + (i % 3))    // 욕실 (1-3개)
                            .arg(60 + (i % 40))  // 면적 (60-99㎡)
                            .arg(70 + (i % 30))  // 신뢰도 (70-99%)
                            .arg(2020 + (i % 5)) // 건물연도 (2020-2024)
                            .arg(15 + (i % 20))  // 관리비 (15-34만원)
                            .arg(1 + (i % 3))    // 주차 (1-3대)
                            .arg((i % 2) ? "있음" : "없음");  // 엘리베이터
        QTableWidgetItem *detailItem = new QTableWidgetItem(detailText);
        detailItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        detailItem->setFont(QFont("Arial", 9));
        detailItem->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        m_propertyTable->setItem(i, 4, detailItem);
        
        // 액션 버튼 (최적화된 크기)
        QWidget *actionWidget = new QWidget();
        QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
        actionLayout->setContentsMargins(6, 6, 6, 6);
        actionLayout->setSpacing(6);
        
        QPushButton *detailBtn = new QPushButton("상세");
        detailBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #3182ce; }");
        detailBtn->setFixedSize(55, 30);
        connect(detailBtn, &QPushButton::clicked, this, &FinalApp::onPropertyClicked);
        actionLayout->addWidget(detailBtn);
        
        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #dd6b20; }");
        mapBtn->setFixedSize(55, 30);
        connect(mapBtn, &QPushButton::clicked, this, &FinalApp::onMapClicked);
        actionLayout->addWidget(mapBtn);
        
        QPushButton *favBtn = new QPushButton("♡");
        favBtn->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #c53030; }");
        favBtn->setFixedSize(45, 30);
        connect(favBtn, &QPushButton::clicked, this, &FinalApp::onFavoriteClicked);
        actionLayout->addWidget(favBtn);
        
        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }

    m_propertyTable->resizeColumnsToContents();
    resultLayout->addWidget(m_propertyTable);

    mainLayout->addWidget(resultPanel);

    m_stackedWidget->addWidget(m_searchTab);
    qDebug() << "Search Tab added at index:" << m_stackedWidget->count() - 1;
}

void FinalApp::setupMapTab()
{
    qDebug() << "setupMapTab() called";
    m_mapTab = new QWidget();
    QVBoxLayout *mapLayout = new QVBoxLayout(m_mapTab);
    mapLayout->setContentsMargins(0, 0, 0, 0);

    // 지도 헤더
    QFrame *mapHeader = new QFrame();
    mapHeader->setStyleSheet("background-color: white; padding: 20px; border-bottom: 1px solid #e2e8f0;");
    mapHeader->setFixedHeight(80);
    QHBoxLayout *headerLayout = new QHBoxLayout(mapHeader);

    m_mapTitle = new QLabel("🗺️ 부동산 지도");
    m_mapTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #2d3748; margin-right: 15px;");
    m_mapTitle->setMinimumWidth(150);
    headerLayout->addWidget(m_mapTitle);

    headerLayout->addStretch();

    m_mapSubtitle = new QLabel("지도에서 부동산 위치를 확인하세요");
    m_mapSubtitle->setStyleSheet("font-size: 12px; color: #718096;");
    headerLayout->addWidget(m_mapSubtitle);

    mapLayout->addWidget(mapHeader);

    // 지도 위젯
    m_webView = new QWebEngineView();
    m_webView->setMinimumSize(1400, 800);
    
    QString mapHTML = "<!DOCTYPE html><html><head><meta charset='utf-8'><title>부동산 지도</title><link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css' /><script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script><style>body{margin:0;padding:0}#map{height:100vh;width:100%}.map-controls{position:absolute;top:10px;right:10px;z-index:1000;background-color:white;padding:10px;border-radius:5px;box-shadow:0 2px 4px rgba(0,0,0,0.1)}.control-btn{background-color:#4299e1;color:white;border:none;padding:8px 12px;border-radius:4px;cursor:pointer;font-size:12px;font-weight:bold;margin:2px}.control-btn:hover{background-color:#3182ce}</style></head><body><div id='map'></div><div class='map-controls'><button class='control-btn' onclick='fitBounds()'>전체 보기</button><button class='control-btn' onclick='toggleMarkers()'>마커 토글</button></div><script>let map=L.map('map').setView([37.5665,126.9780],13);let markers=[];L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png',{attribution:'© OpenStreetMap contributors'}).addTo(map);const properties=[{lat:37.5665,lng:126.9780,name:'강남구 역삼동',price:'12억 5천만원',type:'아파트'},{lat:37.4947,lng:127.0276,name:'서초구 서초동',price:'9억 8천만원',type:'빌라'},{lat:37.5133,lng:127.1028,name:'송파구 잠실동',price:'18억원',type:'단독주택'},{lat:37.5563,lng:126.9226,name:'마포구 홍대입구역',price:'6억 5천만원',type:'오피스텔'},{lat:37.5636,lng:126.9826,name:'중구 명동',price:'35억원',type:'상가'},{lat:37.5347,lng:126.9944,name:'용산구 이태원동',price:'15억 2천만원',type:'아파트'}];properties.forEach(property=>{const marker=L.marker([property.lat,property.lng]).addTo(map).bindPopup('<div style=\"min-width:200px;\"><h3>'+property.name+'</h3><p><strong>'+property.price+'</strong></p><p>'+property.type+'</p></div>');markers.push(marker)});function fitBounds(){if(markers.length>0){const group=new L.featureGroup(markers);map.fitBounds(group.getBounds().pad(0.1))}}function toggleMarkers(){markers.forEach(marker=>{if(map.hasLayer(marker)){map.removeLayer(marker)}else{map.addLayer(marker)}})}</script></body></html>";
    
    m_webView->setHtml(mapHTML);
    mapLayout->addWidget(m_webView);

    m_stackedWidget->addWidget(m_mapTab);
    qDebug() << "Map Tab added at index:" << m_stackedWidget->count() - 1;
}

void FinalApp::setupFavoritesTab()
{
    qDebug() << "setupFavoritesTab() called";
    m_favoritesTab = new QWidget();
    QVBoxLayout *favoritesLayout = new QVBoxLayout(m_favoritesTab);
    favoritesLayout->setContentsMargins(20, 20, 20, 20);

    QFrame *favoritesFrame = new QFrame();
    favoritesFrame->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    QVBoxLayout *frameLayout = new QVBoxLayout(favoritesFrame);

    m_favoritesTitle = new QLabel("❤️ 즐겨찾기");
    m_favoritesTitle->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748; margin-bottom: 20px;");
    frameLayout->addWidget(m_favoritesTitle);

    m_favoritesList = new QListWidget();
    m_favoritesList->setStyleSheet("QListWidget { border: 1px solid #e2e8f0; border-radius: 8px; padding: 10px; } QListWidget::item { padding: 15px; border-bottom: 1px solid #f7fafc; } QListWidget::item:hover { background-color: #f7fafc; }");
    m_favoritesList->setAlternatingRowColors(true);
    frameLayout->addWidget(m_favoritesList);

    m_favoritesHelp = new QLabel("목록에서 ♡ 버튼을 클릭하여 관심 부동산을 추가하세요.");
    m_favoritesHelp->setStyleSheet("font-size: 14px; color: #718096; text-align: center; padding: 20px;");
    m_favoritesHelp->setAlignment(Qt::AlignCenter);
    frameLayout->addWidget(m_favoritesHelp);

    favoritesLayout->addWidget(favoritesFrame);
    m_stackedWidget->addWidget(m_favoritesTab);
    qDebug() << "Favorites Tab added at index:" << m_stackedWidget->count() - 1;
}

void FinalApp::setupSettingsTab()
{
    qDebug() << "setupSettingsTab() called";
    m_settingsTab = new QWidget();
    QVBoxLayout *settingsLayout = new QVBoxLayout(m_settingsTab);
    settingsLayout->setContentsMargins(20, 20, 20, 20);

    QFrame *settingsFrame = new QFrame();
    settingsFrame->setStyleSheet("background-color: white; border-radius: 12px; padding: 40px; border: 1px solid #e2e8f0;");
    QVBoxLayout *frameLayout = new QVBoxLayout(settingsFrame);

    m_settingsTitle = new QLabel("⚙️ 설정");
    m_settingsTitle->setStyleSheet("font-size: 32px; font-weight: bold; color: #2d3748; margin-bottom: 30px;");
    frameLayout->addWidget(m_settingsTitle);

    // 언어 설정 (화면 설정 제거)
    QGroupBox *displayGroup = new QGroupBox();
    displayGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #2d3748; margin-top: 20px; } QGroupBox::title { padding: 0 15px; }");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayGroup);

    QCheckBox *englishLangCheck = new QCheckBox("English Language");
    englishLangCheck->setStyleSheet("font-size: 16px; padding: 10px;");
    connect(englishLangCheck, &QCheckBox::toggled, this, &FinalApp::toggleEnglishLanguage);
    displayLayout->addWidget(englishLangCheck);

    m_darkModeCheckBox = new QCheckBox("다크 모드");
    m_darkModeCheckBox->setStyleSheet("font-size: 16px; padding: 10px;");
    m_darkModeCheckBox->setChecked(m_darkMode);
    connect(m_darkModeCheckBox, &QCheckBox::toggled, this, &FinalApp::toggleDarkMode);
    displayLayout->addWidget(m_darkModeCheckBox);

    frameLayout->addWidget(displayGroup);
    frameLayout->addStretch();

    settingsLayout->addWidget(settingsFrame);
    m_stackedWidget->addWidget(m_settingsTab);
    qDebug() << "Settings Tab added at index:" << m_stackedWidget->count() - 1;
}

void FinalApp::onSearchClicked()
{
    updatePropertyList();
}

void FinalApp::onFilterClicked()
{
    updatePropertyList();
}

void FinalApp::onResetClicked()
{
    m_searchEdit->clear();
    m_minPriceSpin->setValue(0);
    m_maxPriceSpin->setValue(100000);
    m_minBedsSpin->setValue(0);
    m_maxBedsSpin->setValue(10);
    m_minBathsSpin->setValue(0);
    m_maxBathsSpin->setValue(10);
    m_typeCombo->setCurrentIndex(0);
    m_statusCombo->setCurrentIndex(0);
    m_trustSlider->setValue(0);
    m_sortCombo->setCurrentIndex(0);
    QMessageBox::information(this, "초기화", "모든 필터가 초기화되었습니다.");
}

void FinalApp::onPropertyClicked()
{
    // 버튼이 클릭된 행 찾기
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    // 버튼의 부모 위젯에서 행 번호 찾기
    QWidget *actionWidget = button->parentWidget();
    if (!actionWidget) return;
    
    int row = -1;
    for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
        if (m_propertyTable->cellWidget(i, 5) == actionWidget) {
            row = i;
            break;
        }
    }
    
    if (row < 0) {
        QMessageBox::warning(this, "선택 오류", "부동산을 선택해주세요.");
        return;
    }
    
    // 선택된 부동산 정보 가져오기
    QString address = m_propertyTable->item(row, 1)->text();
    QString priceText = m_propertyTable->item(row, 2)->text();
    QString type = m_propertyTable->item(row, 3)->text();
    
    // 가격에서 숫자만 추출
    QString priceStr = priceText;
    priceStr.remove("₩");
    priceStr.remove(",");
    int price = priceStr.toInt();
    
    // Property 객체 생성
    Property property;
    property.id = row + 1;
    property.address = address;
    property.price = price;
    property.propertyType = type;
    property.beds = 2 + (row % 4);  // 2-5개
    property.baths = 1 + (row % 3); // 1-3개
    property.sqft = QString("%1㎡").arg(60 + (row % 40)); // 60-99㎡
    property.trustScore = 70 + (row % 30); // 70-99%
    property.latitude = 37.5665 + (row * 0.01); // 서울 근처
    property.longitude = 126.9780 + (row * 0.01);
    
    // 상세정보 다이얼로그 표시
    PropertyDetailDialog dialog(property, this);
    dialog.exec();
}

void FinalApp::onMapClicked()
{
    // 버튼이 클릭된 행 찾기
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    // 버튼의 부모 위젯에서 행 번호 찾기
    QWidget *actionWidget = button->parentWidget();
    if (!actionWidget) return;
    
    int row = -1;
    for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
        if (m_propertyTable->cellWidget(i, 5) == actionWidget) {
            row = i;
            break;
        }
    }
    
    if (row < 0) {
        QMessageBox::warning(this, "선택 오류", "부동산을 선택해주세요.");
        return;
    }
    
    // 선택된 부동산 정보 가져오기
    QString address = m_propertyTable->item(row, 1)->text();
    QString priceText = m_propertyTable->item(row, 2)->text();
    QString type = m_propertyTable->item(row, 3)->text();
    
    // 지도 탭으로 전환
    m_stackedWidget->setCurrentIndex(1);
    
    // 지도에 해당 부동산 위치 표시
    showPropertyOnMap(address, row);
}

void FinalApp::onDetailClicked()
{
    // 버튼이 클릭된 행 찾기
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    // 버튼의 부모 위젯에서 행 번호 찾기
    QWidget *actionWidget = button->parentWidget();
    if (!actionWidget) return;
    
    int row = -1;
    for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
        if (m_propertyTable->cellWidget(i, 5) == actionWidget) {
            row = i;
            break;
        }
    }
    
    if (row < 0) {
        QMessageBox::warning(this, "선택 오류", "부동산을 선택해주세요.");
        return;
    }
    
    // 선택된 부동산 정보 가져오기
    QString address = m_propertyTable->item(row, 1)->text();
    QString priceText = m_propertyTable->item(row, 2)->text();
    QString type = m_propertyTable->item(row, 3)->text();
    QString details = m_propertyTable->item(row, 4)->text();
    
    // 상세 정보 다이얼로그 표시
    Property prop;
    prop.address = address;
    prop.price = priceText;
    prop.propertyType = type;
    prop.description = details;
    
    PropertyDetailDialog dialog(prop, this);
    dialog.exec();
}

void FinalApp::onFavoriteClicked()
{
    // 버튼이 클릭된 행 찾기
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    // 버튼의 부모 위젯에서 행 번호 찾기
    QWidget *actionWidget = button->parentWidget();
    if (!actionWidget) return;
    
    int row = -1;
    for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
        if (m_propertyTable->cellWidget(i, 5) == actionWidget) {
            row = i;
            break;
        }
    }
    
    if (row < 0) {
        QMessageBox::warning(this, "선택 오류", "부동산을 선택해주세요.");
        return;
    }
    
    // 실제 데이터베이스 ID 가져오기
    int propertyId = getPropertyIdFromRow(row);
    if (propertyId == -1) {
        QMessageBox::warning(this, "오류", "부동산 ID를 찾을 수 없습니다.");
        return;
    }
    
    if (m_favoriteIds.contains(propertyId)) {
        // 이미 즐겨찾기에 있으면 제거
        m_favoriteIds.removeAll(propertyId);
        removeFavoriteFromDatabase(propertyId);
        button->setText("♡");
        button->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 3px 8px; font-size: 10px; font-weight: bold; border-radius: 3px; } QPushButton:hover { background-color: #c53030; }");
        QMessageBox::information(this, "즐겨찾기", "즐겨찾기에서 제거되었습니다.");
    } else {
        // 즐겨찾기에 추가
        m_favoriteIds.append(propertyId);
        addFavoriteToDatabase(propertyId);
        button->setText("♥");
        button->setStyleSheet("QPushButton { background-color: #c53030; color: white; border: none; padding: 3px 8px; font-size: 10px; font-weight: bold; border-radius: 3px; } QPushButton:hover { background-color: #9c2626; }");
        QMessageBox::information(this, "즐겨찾기", "즐겨찾기에 추가되었습니다.\n\n관심 부동산 목록에서 확인할 수 있습니다.");
    }
    
    // 즐겨찾기 목록 업데이트
    updateFavoritesList();
}

void FinalApp::onTabChanged(int index)
{
    // 탭 변경 시 처리
    if (index == 2) { // 즐겨찾기 탭
        updateFavoritesList();
    }
}

void FinalApp::updatePropertyList()
{
    // 모든 부동산 데이터 (한국 + 미국)
    QList<Property> allProperties;
    
    // 한국 부동산
    Property k1, k2, k3, k4, k5, k6, k7, k8, k9, k10;
    k1.id = 1; k1.address = "강남구 역삼동 테헤란로 123"; k1.price = "15억 5천만원"; k1.propertyType = "아파트"; k1.beds = 3; k1.baths = 2; k1.sqft = "120㎡"; k1.trustScore = 85; k1.latitude = 37.5665; k1.longitude = 126.9780;
    k2.id = 2; k2.address = "서초구 서초동 서초대로 456"; k2.price = "12억 8천만원"; k2.propertyType = "빌라"; k2.beds = 4; k2.baths = 3; k2.sqft = "180㎡"; k2.trustScore = 90; k2.latitude = 37.4947; k2.longitude = 127.0276;
    k3.id = 3; k3.address = "송파구 잠실동 올림픽로 789"; k3.price = "22억 5천만원"; k3.propertyType = "아파트"; k3.beds = 4; k3.baths = 3; k3.sqft = "150㎡"; k3.trustScore = 88; k3.latitude = 37.5133; k3.longitude = 127.1028;
    k4.id = 4; k4.address = "마포구 홍대입구역 와우산로 258"; k4.price = "6억 5천만원"; k4.propertyType = "오피스텔"; k4.beds = 2; k4.baths = 1; k4.sqft = "80㎡"; k4.trustScore = 75; k4.latitude = 37.5563; k4.longitude = 126.9226;
    k5.id = 5; k5.address = "용산구 이태원동 이태원로 741"; k5.price = "15억 2천만원"; k5.propertyType = "빌라"; k5.beds = 4; k5.baths = 3; k5.sqft = "140㎡"; k5.trustScore = 82; k5.latitude = 37.5347; k5.longitude = 126.9944;
    k6.id = 6; k6.address = "중구 명동 명동길 963"; k6.price = "35억원"; k6.propertyType = "상가"; k6.beds = 0; k6.baths = 2; k6.sqft = "500㎡"; k6.trustScore = 95; k6.latitude = 37.5636; k6.longitude = 126.9826;
    k7.id = 7; k7.address = "강동구 천호동 천호대로 357"; k7.price = "7억 2천만원"; k7.propertyType = "아파트"; k7.beds = 2; k7.baths = 2; k7.sqft = "95㎡"; k7.trustScore = 78; k7.latitude = 37.5384; k7.longitude = 127.1238;
    k8.id = 8; k8.address = "노원구 상계동 노원로 579"; k8.price = "4억 5천만원"; k8.propertyType = "아파트"; k8.beds = 2; k8.baths = 1; k8.sqft = "75㎡"; k8.trustScore = 72; k8.latitude = 37.6542; k8.longitude = 127.0568;
    k9.id = 9; k9.address = "강서구 화곡동 화곡로 913"; k9.price = "5억 1천만원"; k9.propertyType = "아파트"; k9.beds = 2; k9.baths = 2; k9.sqft = "85㎡"; k9.trustScore = 76; k9.latitude = 37.5431; k9.longitude = 126.8405;
    k10.id = 10; k10.address = "영등포구 여의도 여의대로 135"; k10.price = "8억 5천만원"; k10.propertyType = "오피스텔"; k10.beds = 3; k10.baths = 2; k10.sqft = "90㎡"; k10.trustScore = 80; k10.latitude = 37.5219; k10.longitude = 126.9242;
    
    // 미국 부동산
    Property u1, u2, u3, u4, u5, u6, u7, u8, u9, u10;
    u1.id = 11; u1.address = "123 Main St, New York, NY 10001"; u1.price = "$1,250,000"; u1.propertyType = "Condo"; u1.beds = 2; u1.baths = 2; u1.sqft = "1,200 sqft"; u1.trustScore = 88; u1.latitude = 40.7589; u1.longitude = -73.9851;
    u2.id = 12; u2.address = "456 Oak Ave, Los Angeles, CA 90210"; u2.price = "$2,100,000"; u2.propertyType = "House"; u2.beds = 4; u2.baths = 3; u2.sqft = "2,500 sqft"; u2.trustScore = 92; u2.latitude = 34.0736; u2.longitude = -118.4004;
    u3.id = 13; u3.address = "789 Pine St, San Francisco, CA 94102"; u3.price = "$3,500,000"; u3.propertyType = "Townhouse"; u3.beds = 3; u3.baths = 2; u3.sqft = "1,800 sqft"; u3.trustScore = 95; u3.latitude = 37.7749; u3.longitude = -122.4194;
    u4.id = 14; u4.address = "321 Elm St, Chicago, IL 60601"; u4.price = "$850,000"; u4.propertyType = "Apartment"; u4.beds = 2; u4.baths = 1; u4.sqft = "1,000 sqft"; u4.trustScore = 82; u4.latitude = 41.8781; u4.longitude = -87.6298;
    u5.id = 15; u5.address = "654 Maple Dr, Miami, FL 33101"; u5.price = "$1,800,000"; u5.propertyType = "Penthouse"; u5.beds = 3; u5.baths = 3; u5.sqft = "2,200 sqft"; u5.trustScore = 90; u5.latitude = 25.7617; u5.longitude = -80.1918;
    u6.id = 16; u6.address = "987 Cedar Ln, Seattle, WA 98101"; u6.price = "$1,450,000"; u6.propertyType = "House"; u6.beds = 3; u6.baths = 2; u6.sqft = "1,600 sqft"; u6.trustScore = 85; u6.latitude = 47.6062; u6.longitude = -122.3321;
    u7.id = 17; u7.address = "147 Birch St, Boston, MA 02101"; u7.price = "$1,650,000"; u7.propertyType = "Condo"; u7.beds = 2; u7.baths = 2; u7.sqft = "1,300 sqft"; u7.trustScore = 87; u7.latitude = 42.3601; u7.longitude = -71.0589;
    u8.id = 18; u8.address = "258 Spruce Ave, Austin, TX 78701"; u8.price = "$950,000"; u8.propertyType = "House"; u8.beds = 3; u8.baths = 2; u8.sqft = "1,400 sqft"; u8.trustScore = 83; u8.latitude = 30.2672; u8.longitude = -97.7431;
    u9.id = 19; u9.address = "369 Willow Way, Denver, CO 80201"; u9.price = "$1,200,000"; u9.propertyType = "Townhouse"; u9.beds = 3; u9.baths = 2; u9.sqft = "1,500 sqft"; u9.trustScore = 86; u9.latitude = 39.7392; u9.longitude = -104.9903;
    u10.id = 20; u10.address = "741 Ash Blvd, Portland, OR 97201"; u10.price = "$1,100,000"; u10.propertyType = "House"; u10.beds = 2; u10.baths = 2; u10.sqft = "1,350 sqft"; u10.trustScore = 84; u10.latitude = 45.5152; u10.longitude = -122.6784;
    
    allProperties << k1 << k2 << k3 << k4 << k5 << k6 << k7 << k8 << k9 << k10;
    allProperties << u1 << u2 << u3 << u4 << u5 << u6 << u7 << u8 << u9 << u10;
    
    // 필터 적용
    QList<Property> filteredProperties;
    QString searchTerm = m_searchEdit->text().toLower();
    int minPrice = m_minPriceSpin->value();
    int maxPrice = m_maxPriceSpin->value();
    int minBeds = m_minBedsSpin->value();
    int maxBeds = m_maxBedsSpin->value();
    int minBaths = m_minBathsSpin->value();
    int maxBaths = m_maxBathsSpin->value();
    QString selectedType = m_typeCombo->currentText();
    int minTrust = m_trustSlider->value();
    
    for (const Property& property : allProperties) {
        bool matches = true;
        
        // 검색어 필터
        if (!searchTerm.isEmpty()) {
            if (!property.address.toLower().contains(searchTerm) && 
                !property.propertyType.toLower().contains(searchTerm)) {
                matches = false;
            }
        }
        
        // 가격 필터 (한국 부동산은 억 단위로 변환)
        if (property.price.contains("억")) {
            QString priceStr = property.price;
            priceStr.remove("억").remove("천만원").remove("만원");
            int price = priceStr.toInt() * 10000; // 억을 만원으로 변환
            if (price < minPrice || price > maxPrice) {
                matches = false;
            }
        } else if (property.price.contains("$")) {
            // 미국 부동산은 달러를 만원으로 변환 (1달러 = 1300원)
            QString priceStr = property.price;
            priceStr.remove("$").remove(",");
            int price = priceStr.toInt() * 1300 / 10000; // 달러를 만원으로 변환
            if (price < minPrice || price > maxPrice) {
                matches = false;
            }
        }
        
        // 침실 필터
        if (property.beds < minBeds || property.beds > maxBeds) {
            matches = false;
        }
        
        // 욕실 필터
        if (property.baths < minBaths || property.baths > maxBaths) {
            matches = false;
        }
        
        // 타입 필터
        if (selectedType != "전체" && property.propertyType != selectedType) {
            matches = false;
        }
        
        // 신뢰도 필터
        if (property.trustScore < minTrust) {
            matches = false;
        }
        
        if (matches) {
            filteredProperties.append(property);
        }
    }
    
    // 정렬 적용
    QString sortBy = m_sortCombo->currentText();
    if (sortBy == "가격 낮은순") {
        std::sort(filteredProperties.begin(), filteredProperties.end(), 
                 [](const Property& a, const Property& b) {
                     // 가격 비교 로직 (간단하게)
                     return a.price < b.price;
                 });
    } else if (sortBy == "가격 높은순") {
        std::sort(filteredProperties.begin(), filteredProperties.end(), 
                 [](const Property& a, const Property& b) {
                     return a.price > b.price;
                 });
    } else if (sortBy == "신뢰도 높은순") {
        std::sort(filteredProperties.begin(), filteredProperties.end(), 
                 [](const Property& a, const Property& b) {
                     return a.trustScore > b.trustScore;
                 });
    }
    
    // 테이블 업데이트
    m_propertyTable->setRowCount(filteredProperties.size());
    
    for (int i = 0; i < filteredProperties.size(); ++i) {
        const Property& property = filteredProperties[i];

        // 이미지
        QLabel *imageLabel = new QLabel("🏠");
        imageLabel->setStyleSheet("font-size: 24px; text-align: center;");
        imageLabel->setAlignment(Qt::AlignCenter);
        m_propertyTable->setCellWidget(i, 0, imageLabel);

        // 주소
        QTableWidgetItem *addressItem = new QTableWidgetItem(property.address);
        addressItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        addressItem->setFont(QFont("Arial", 12, QFont::Bold));
        addressItem->setForeground(QBrush(QColor("#2d3748")));
        m_propertyTable->setItem(i, 1, addressItem);

        // 가격
        QTableWidgetItem *priceItem = new QTableWidgetItem(property.price);
        priceItem->setTextAlignment(Qt::AlignCenter);
        priceItem->setFont(QFont("Arial", 14, QFont::Bold));
        priceItem->setForeground(QBrush(QColor("#e53e3e")));
        m_propertyTable->setItem(i, 2, priceItem);

        // 타입
        QTableWidgetItem *typeItem = new QTableWidgetItem(property.propertyType);
        typeItem->setTextAlignment(Qt::AlignCenter);
        typeItem->setForeground(QBrush(QColor("#4299e1")));
        m_propertyTable->setItem(i, 3, typeItem);

        // 상세정보
        QString detailText = QString("침실: %1개 | 욕실: %2개 | 면적: %3 | 신뢰도: %4%")
                            .arg(property.beds)
                            .arg(property.baths)
                            .arg(property.sqft)
                            .arg(property.trustScore);
        QTableWidgetItem *detailItem = new QTableWidgetItem(detailText);
        detailItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        detailItem->setFont(QFont("Arial", 9));
        detailItem->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        m_propertyTable->setItem(i, 4, detailItem);

        // 액션 버튼
        QWidget *actionWidget = new QWidget();
        QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
        actionLayout->setContentsMargins(6, 6, 6, 6);
        actionLayout->setSpacing(6);

        QPushButton *detailBtn = new QPushButton("상세");
        detailBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #3182ce; }");
        detailBtn->setFixedSize(55, 30);
        connect(detailBtn, &QPushButton::clicked, this, &FinalApp::onPropertyClicked);
        actionLayout->addWidget(detailBtn);

        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #dd6b20; }");
        mapBtn->setFixedSize(55, 30);
        connect(mapBtn, &QPushButton::clicked, this, &FinalApp::onMapClicked);
        actionLayout->addWidget(mapBtn);

        QPushButton *favBtn = new QPushButton("♡");
        favBtn->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #c53030; }");
        favBtn->setFixedSize(45, 30);
        connect(favBtn, &QPushButton::clicked, this, &FinalApp::onFavoriteClicked);
        actionLayout->addWidget(favBtn);

        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }

    m_propertyTable->resizeColumnsToContents();
}

void FinalApp::updateFavoritesList()
{
    qDebug() << "=== updateFavoritesList() called ===";
    qDebug() << "m_favoritesList is null:" << (m_favoritesList == nullptr);
    
    if (!m_favoritesList) {
        qDebug() << "❌ m_favoritesList is null, cannot update favorites list";
        return;
    }
    
    m_favoritesList->clear();
    
    // 데이터베이스에서 즐겨찾기 목록 로드
    loadFavoritesFromDatabase();
    
    qDebug() << "Current favorite IDs:" << m_favoriteIds;
    qDebug() << "Property table row count:" << m_propertyTable->rowCount();
    
    int addedCount = 0;
    for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
        int propertyId = getPropertyIdFromRow(i);
        if (propertyId != -1 && m_favoriteIds.contains(propertyId)) {
            QString address = m_propertyTable->item(i, 1)->text();
            QString price = m_propertyTable->item(i, 2)->text();
            QString type = m_propertyTable->item(i, 3)->text();
            
            QString itemText = QString("🏠 %1 | 💰 %2 | 📋 %3").arg(address).arg(price).arg(type);
            QListWidgetItem *item = new QListWidgetItem(itemText);
            item->setData(Qt::UserRole, propertyId);
            m_favoritesList->addItem(item);
            addedCount++;
            qDebug() << "✅ Added to favorites list:" << itemText;
        }
    }
    
    qDebug() << "✅ Favorites list updated with" << m_favoritesList->count() << "items (added:" << addedCount << ")";
}

void FinalApp::toggleDarkMode(bool enabled)
{
    m_darkMode = enabled;
    
    if (enabled) {
        // 다크모드 스타일 적용 - 모든 위젯에 개별적으로 적용
        QString darkStyle = R"(
            QWidget {
                background-color: #1a202c;
                color: #e2e8f0;
            }
            QFrame {
                background-color: #2d3748;
                color: #e2e8f0;
                border: 1px solid #4a5568;
            }
            QTableWidget {
                background-color: #2d3748;
                color: #e2e8f0;
                border: 1px solid #4a5568;
                gridline-color: #4a5568;
            }
            QTableWidget::item {
                background-color: #2d3748;
                color: #e2e8f0;
                border-bottom: 1px solid #4a5568;
            }
            QTableWidget::item:selected {
                background-color: #4a5568;
                color: #e2e8f0;
            }
            QHeaderView::section {
                background-color: #4a5568;
                color: #e2e8f0;
                padding: 10px;
                border: none;
                font-weight: bold;
            }
            QLineEdit {
                background-color: #2d3748;
                color: #e2e8f0;
                border: 2px solid #4a5568;
                border-radius: 8px;
                padding: 12px;
            }
            QLineEdit:focus {
                border-color: #4299e1;
            }
            QSpinBox {
                background-color: #2d3748;
                color: #e2e8f0;
                border: 1px solid #4a5568;
                border-radius: 6px;
                padding: 8px;
            }
            QComboBox {
                background-color: #2d3748;
                color: #e2e8f0;
                border: 1px solid #4a5568;
                border-radius: 6px;
                padding: 8px;
            }
            QComboBox::drop-down {
                border: none;
            }
            QComboBox::down-arrow {
                image: none;
                border-left: 5px solid transparent;
                border-right: 5px solid transparent;
                border-top: 5px solid #e2e8f0;
            }
            QSlider::groove:horizontal {
                border: 1px solid #4a5568;
                height: 6px;
                background: #4a5568;
                border-radius: 3px;
            }
            QSlider::handle:horizontal {
                background: #4299e1;
                border: 1px solid #4299e1;
                width: 18px;
                margin: -6px 0;
                border-radius: 9px;
            }
            QPushButton {
                background-color: #4299e1;
                color: white;
                border: none;
                padding: 10px 20px;
                font-size: 14px;
                font-weight: bold;
                border-radius: 6px;
            }
            QPushButton:hover {
                background-color: #3182ce;
            }
            QGroupBox {
                color: #e2e8f0;
                font-weight: bold;
                font-size: 16px;
                margin-top: 20px;
            }
            QGroupBox::title {
                padding: 0 15px;
                color: #e2e8f0;
            }
            QListWidget {
                background-color: #2d3748;
                color: #e2e8f0;
                border: 1px solid #4a5568;
                border-radius: 8px;
                padding: 10px;
            }
            QListWidget::item {
                padding: 15px;
                border-bottom: 1px solid #4a5568;
            }
            QListWidget::item:hover {
                background-color: #4a5568;
            }
            QCheckBox {
                color: #e2e8f0;
                font-size: 16px;
                padding: 10px;
            }
            QCheckBox::indicator {
                width: 18px;
                height: 18px;
            }
            QCheckBox::indicator:unchecked {
                background-color: #2d3748;
                border: 2px solid #4a5568;
                border-radius: 3px;
            }
            QCheckBox::indicator:checked {
                background-color: #4299e1;
                border: 2px solid #4299e1;
                border-radius: 3px;
            }
            QLabel {
                color: #e2e8f0;
            }
            QStackedWidget {
                background-color: #1a202c;
                color: #e2e8f0;
            }
        )";
        
        // 모든 위젯에 다크모드 스타일 적용
        setStyleSheet(darkStyle);
        m_stackedWidget->setStyleSheet(darkStyle);
        m_searchTab->setStyleSheet(darkStyle);
        m_mapTab->setStyleSheet(darkStyle);
        m_favoritesTab->setStyleSheet(darkStyle);
        m_settingsTab->setStyleSheet(darkStyle);
        m_propertyTable->setStyleSheet(darkStyle);
        
        // 각 탭의 모든 자식 위젯에도 스타일 적용
        applyDarkModeToChildren(m_searchTab);
        applyDarkModeToChildren(m_mapTab);
        applyDarkModeToChildren(m_favoritesTab);
        applyDarkModeToChildren(m_settingsTab);
        
    } else {
        // 라이트모드 스타일 적용 (기본 스타일)
        QString lightStyle = R"(
            QWidget {
                background-color: #f7fafc;
                color: #2d3748;
            }
            QFrame {
                background-color: white;
                color: #2d3748;
                border: 1px solid #e2e8f0;
            }
            QTableWidget {
                background-color: white;
                color: #2d3748;
                border: 1px solid #e2e8f0;
                border-radius: 8px;
                gridline-color: #e2e8f0;
            }
            QTableWidget::item {
                background-color: white;
                color: #2d3748;
                border-bottom: 1px solid #f7fafc;
            }
            QTableWidget::item:selected {
                background-color: #edf2f7;
                color: #2d3748;
            }
            QHeaderView::section {
                background-color: #f7fafc;
                color: #2d3748;
                padding: 10px;
                border: none;
                font-weight: bold;
            }
            QLineEdit {
                background-color: white;
                color: #2d3748;
                border: 2px solid #e2e8f0;
                border-radius: 8px;
                padding: 12px;
            }
            QLineEdit:focus {
                border-color: #4299e1;
            }
            QSpinBox {
                background-color: white;
                color: #2d3748;
                border: 1px solid #e2e8f0;
                border-radius: 6px;
                padding: 8px;
            }
            QComboBox {
                background-color: white;
                color: #2d3748;
                border: 1px solid #e2e8f0;
                border-radius: 6px;
                padding: 8px;
            }
            QPushButton {
                background-color: #4299e1;
                color: white;
                border: none;
                padding: 10px 20px;
                font-size: 14px;
                font-weight: bold;
                border-radius: 6px;
            }
            QPushButton:hover {
                background-color: #3182ce;
            }
            QGroupBox {
                color: #2d3748;
                font-weight: bold;
                font-size: 16px;
                margin-top: 20px;
            }
            QGroupBox::title {
                padding: 0 15px;
                color: #2d3748;
            }
            QListWidget {
                background-color: white;
                color: #2d3748;
                border: 1px solid #e2e8f0;
                border-radius: 8px;
                padding: 10px;
            }
            QListWidget::item {
                padding: 15px;
                border-bottom: 1px solid #f7fafc;
            }
            QListWidget::item:hover {
                background-color: #f7fafc;
            }
            QCheckBox {
                color: #2d3748;
                font-size: 16px;
                padding: 10px;
            }
            QLabel {
                color: #2d3748;
            }
            QStackedWidget {
                background-color: #f7fafc;
                color: #2d3748;
            }
        )";
        
        setStyleSheet(lightStyle);
        m_stackedWidget->setStyleSheet(lightStyle);
        m_searchTab->setStyleSheet(lightStyle);
        m_mapTab->setStyleSheet(lightStyle);
        m_favoritesTab->setStyleSheet(lightStyle);
        m_settingsTab->setStyleSheet(lightStyle);
        m_propertyTable->setStyleSheet(lightStyle);
        
        // 각 탭의 모든 자식 위젯에도 라이트모드 스타일 적용
        applyLightModeToChildren(m_searchTab);
        applyLightModeToChildren(m_mapTab);
        applyLightModeToChildren(m_favoritesTab);
        applyLightModeToChildren(m_settingsTab);
    }
}

void FinalApp::applyDarkModeToChildren(QWidget* widget)
{
    if (!widget) return;
    
    QString darkStyle = R"(
        QWidget {
            background-color: #1a202c;
            color: #e2e8f0;
        }
        QFrame {
            background-color: #2d3748;
            color: #e2e8f0;
            border: 1px solid #4a5568;
        }
        QLabel {
            color: #e2e8f0;
        }
        QLineEdit {
            background-color: #2d3748;
            color: #e2e8f0;
            border: 2px solid #4a5568;
            border-radius: 8px;
            padding: 12px;
        }
        QSpinBox {
            background-color: #2d3748;
            color: #e2e8f0;
            border: 1px solid #4a5568;
            border-radius: 6px;
            padding: 8px;
        }
        QComboBox {
            background-color: #2d3748;
            color: #e2e8f0;
            border: 1px solid #4a5568;
            border-radius: 6px;
            padding: 8px;
        }
        QPushButton {
            background-color: #4299e1;
            color: white;
            border: none;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: bold;
            border-radius: 6px;
        }
        QGroupBox {
            color: #e2e8f0;
            font-weight: bold;
            font-size: 16px;
            margin-top: 20px;
        }
        QListWidget {
            background-color: #2d3748;
            color: #e2e8f0;
            border: 1px solid #4a5568;
            border-radius: 8px;
            padding: 10px;
        }
        QCheckBox {
            color: #e2e8f0;
            font-size: 16px;
            padding: 10px;
        }
    )";
    
    widget->setStyleSheet(darkStyle);
    
    // 모든 자식 위젯에도 재귀적으로 적용
    for (QObject* child : widget->children()) {
        if (QWidget* childWidget = qobject_cast<QWidget*>(child)) {
            applyDarkModeToChildren(childWidget);
        }
    }
}

void FinalApp::applyLightModeToChildren(QWidget* widget)
{
    if (!widget) return;
    
    QString lightStyle = R"(
        QWidget {
            background-color: #f7fafc;
            color: #2d3748;
        }
        QFrame {
            background-color: white;
            color: #2d3748;
            border: 1px solid #e2e8f0;
        }
        QLabel {
            color: #2d3748;
        }
        QLineEdit {
            background-color: white;
            color: #2d3748;
            border: 2px solid #e2e8f0;
            border-radius: 8px;
            padding: 12px;
        }
        QSpinBox {
            background-color: white;
            color: #2d3748;
            border: 1px solid #e2e8f0;
            border-radius: 6px;
            padding: 8px;
        }
        QComboBox {
            background-color: white;
            color: #2d3748;
            border: 1px solid #e2e8f0;
            border-radius: 6px;
            padding: 8px;
        }
        QPushButton {
            background-color: #4299e1;
            color: white;
            border: none;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: bold;
            border-radius: 6px;
        }
        QGroupBox {
            color: #2d3748;
            font-weight: bold;
            font-size: 16px;
            margin-top: 20px;
        }
        QListWidget {
            background-color: white;
            color: #2d3748;
            border: 1px solid #e2e8f0;
            border-radius: 8px;
            padding: 10px;
        }
        QCheckBox {
            color: #2d3748;
            font-size: 16px;
            padding: 10px;
        }
    )";
    
    widget->setStyleSheet(lightStyle);
    
    // 모든 자식 위젯에도 재귀적으로 적용
    for (QObject* child : widget->children()) {
        if (QWidget* childWidget = qobject_cast<QWidget*>(child)) {
            applyLightModeToChildren(childWidget);
        }
    }
}

void FinalApp::toggleEnglishLanguage(bool enabled)
{
    m_englishMode = enabled;
    
    if (enabled) {
        // 영어 언어로 변경
        setWindowTitle("🏠 Smart Property Search - English Version");
        
        // 테이블 헤더 변경
        QStringList englishHeaders;
        englishHeaders << "Image" << "Address" << "Price" << "Type" << "Details" << "Actions";
        m_propertyTable->setHorizontalHeaderLabels(englishHeaders);
        
        // 검색 필터 라벨 변경
        if (m_searchEdit) {
            m_searchEdit->setPlaceholderText("Search by address, area name, apartment name...");
        }
        
        // 로고 및 제목 변경
        if (m_logoLabel) m_logoLabel->setText("🏠 Smart Property Search");
        if (m_searchTitle) m_searchTitle->setText("🔍 Search");
        if (m_resultTitle) m_resultTitle->setText("🏠 Search Results");
        if (m_mapTitle) m_mapTitle->setText("🗺️ Property Map");
        if (m_mapSubtitle) m_mapSubtitle->setText("Check property locations on the map");
        if (m_favoritesTitle) m_favoritesTitle->setText("❤️ Favorites");
        if (m_favoritesHelp) m_favoritesHelp->setText("Click the ♡ button in the list to add properties to favorites.");
        if (m_settingsTitle) m_settingsTitle->setText("⚙️ Settings");
        
        // 필터 라벨들 변경
        if (m_priceTitle) m_priceTitle->setText("💰 Price Range");
        if (m_roomsTitle) m_roomsTitle->setText("🛏️ Bedrooms/Bathrooms");
        if (m_bedsLabel) m_bedsLabel->setText("Bedrooms:");
        if (m_bathsLabel) m_bathsLabel->setText("Bathrooms:");
        if (m_typeTitle) m_typeTitle->setText("🏠 Property Type");
        if (m_statusTitle) m_statusTitle->setText("📋 Transaction Status");
        if (m_trustTitle) m_trustTitle->setText("⭐ Trust Score");
        if (m_trustValueLabel) m_trustValueLabel->setText("0% or higher");
        if (m_sortTitle) m_sortTitle->setText("📊 Sort By");
        
        // 탭 버튼 텍스트 변경
        if (m_searchTabBtn) m_searchTabBtn->setText("🔍 Search");
        if (m_mapTabBtn) m_mapTabBtn->setText("🗺️ Map");
        if (m_favoritesTabBtn) m_favoritesTabBtn->setText("❤️ Favorites");
        if (m_settingsTabBtn) m_settingsTabBtn->setText("⚙️ Settings");
        
        // 버튼 텍스트 변경 - 직접 참조
        if (m_searchButton) m_searchButton->setText("Search");
        if (m_filterButton) m_filterButton->setText("Apply Filter");
        if (m_resetButton) m_resetButton->setText("Reset");
        
        // 테이블의 액션 버튼들도 업데이트
        for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
            QPushButton* detailBtn = qobject_cast<QPushButton*>(m_propertyTable->cellWidget(i, 5));
            if (detailBtn) {
                detailBtn->setText("Details");
            }
        }
        
        // 콤보박스 아이템 변경
        if (m_typeCombo) {
            m_typeCombo->clear();
            m_typeCombo->addItems(QStringList() << "All" << "Apartment" << "Villa" << "Office" << "Commercial" << "House");
        }
        
        if (m_statusCombo) {
            m_statusCombo->clear();
            m_statusCombo->addItems(QStringList() << "All" << "For Sale" << "Sold" << "Pending" << "Rent");
        }
        
        if (m_sortCombo) {
            m_sortCombo->clear();
            m_sortCombo->addItems(QStringList() << "Price Low to High" << "Price High to Low" << "Latest" << "Trust Score High" << "Area Large" << "Area Small");
        }
        
        QMessageBox::information(this, "Language Changed", "Language has been changed to English.\n\nSome text may still appear in Korean due to hardcoded values.");
    } else {
        // 한국어로 변경
        setWindowTitle("🏠 스마트 부동산 검색 - 한국어 버전");
        
        // 테이블 헤더 변경
        QStringList koreanHeaders;
        koreanHeaders << "이미지" << "주소" << "가격" << "타입" << "상세정보" << "액션";
        m_propertyTable->setHorizontalHeaderLabels(koreanHeaders);
        
        // 검색 필터 라벨 변경
        if (m_searchEdit) {
            m_searchEdit->setPlaceholderText("주소, 지역명, 아파트명으로 검색...");
        }
        
        // 로고 및 제목 변경
        if (m_logoLabel) m_logoLabel->setText("🏠 스마트 부동산 검색");
        if (m_searchTitle) m_searchTitle->setText("🔍 검색");
        if (m_resultTitle) m_resultTitle->setText("🏠 검색 결과");
        if (m_mapTitle) m_mapTitle->setText("🗺️ 부동산 지도");
        if (m_mapSubtitle) m_mapSubtitle->setText("지도에서 부동산 위치를 확인하세요");
        if (m_favoritesTitle) m_favoritesTitle->setText("❤️ 즐겨찾기");
        if (m_favoritesHelp) m_favoritesHelp->setText("목록에서 ♡ 버튼을 클릭하여 관심 부동산을 추가하세요.");
        if (m_settingsTitle) m_settingsTitle->setText("⚙️ 설정");
        
        // 필터 라벨들 변경
        if (m_priceTitle) m_priceTitle->setText("💰 가격 범위");
        if (m_roomsTitle) m_roomsTitle->setText("🛏️ 침실/욕실");
        if (m_bedsLabel) m_bedsLabel->setText("침실:");
        if (m_bathsLabel) m_bathsLabel->setText("욕실:");
        if (m_typeTitle) m_typeTitle->setText("🏠 부동산 타입");
        if (m_statusTitle) m_statusTitle->setText("📋 거래 상태");
        if (m_trustTitle) m_trustTitle->setText("⭐ 신뢰도");
        if (m_trustValueLabel) m_trustValueLabel->setText("0% 이상");
        if (m_sortTitle) m_sortTitle->setText("📊 정렬 기준");
        
        // 탭 버튼 텍스트 변경
        if (m_searchTabBtn) m_searchTabBtn->setText("🔍 검색");
        if (m_mapTabBtn) m_mapTabBtn->setText("🗺️ 지도");
        if (m_favoritesTabBtn) m_favoritesTabBtn->setText("❤️ 즐겨찾기");
        if (m_settingsTabBtn) m_settingsTabBtn->setText("⚙️ 설정");
        
        // 버튼 텍스트 변경 - 직접 참조
        if (m_searchButton) m_searchButton->setText("검색하기");
        if (m_filterButton) m_filterButton->setText("필터 적용");
        if (m_resetButton) m_resetButton->setText("초기화");
        
        // 테이블의 액션 버튼들도 업데이트
        for (int i = 0; i < m_propertyTable->rowCount(); ++i) {
            QPushButton* detailBtn = qobject_cast<QPushButton*>(m_propertyTable->cellWidget(i, 5));
            if (detailBtn) {
                detailBtn->setText("상세");
            }
        }
        
        // 콤보박스 아이템 변경
        if (m_typeCombo) {
            m_typeCombo->clear();
            m_typeCombo->addItems(QStringList() << "전체" << "아파트" << "빌라" << "오피스텔" << "상가" << "단독주택");
        }
        
        if (m_statusCombo) {
            m_statusCombo->clear();
            m_statusCombo->addItems(QStringList() << "전체" << "매매" << "매매완료" << "대기" << "전세");
        }
        
        if (m_sortCombo) {
            m_sortCombo->clear();
            m_sortCombo->addItems(QStringList() << "가격 낮은순" << "가격 높은순" << "최신순" << "신뢰도 높은순" << "면적 큰순" << "면적 작은순");
        }
        
        // 지도 업데이트
        if (m_webView) {
            m_webView->setHtml(generateMapHTML());
        }
        
        QMessageBox::information(this, "언어 변경", "언어가 한국어로 변경되었습니다.");
    }
}

void FinalApp::showPropertyOnMap(const QString& address, int propertyIndex)
{
    qDebug() << "=== showPropertyOnMap called ===";
    qDebug() << "Address:" << address;
    qDebug() << "Property Index:" << propertyIndex;
    
    // 데이터베이스에서 실제 좌표 가져오기
    double lat = 0.0, lng = 0.0;
    
    if (m_db.isOpen()) {
        QSqlQuery query(m_db);
        query.prepare("SELECT latitude, longitude FROM properties WHERE address = ?");
        query.addBindValue(address);
        
        if (query.exec() && query.next()) {
            lat = query.value("latitude").toDouble();
            lng = query.value("longitude").toDouble();
            qDebug() << "✅ Found coordinates from database:" << lat << lng;
        } else {
            qDebug() << "❌ Failed to find coordinates for address:" << address;
            qDebug() << "Error:" << query.lastError().text();
            
            // 기본 좌표 (서울 중심)
            lat = 37.5665;
            lng = 126.9780;
        }
    } else {
        qDebug() << "❌ Database not open, using default coordinates";
        lat = 37.5665;
        lng = 126.9780;
    }
    
    if (lat != 0.0 && lng != 0.0) {
        
        // 선택된 부동산의 가격과 타입 가져오기
        QString priceText = m_propertyTable->item(propertyIndex, 2)->text();
        QString type = m_propertyTable->item(propertyIndex, 3)->text();
        
        qDebug() << "Price:" << priceText;
        qDebug() << "Type:" << type;
        
        // 지도 HTML 업데이트
        QString mapHTML = QString(R"(
<!DOCTYPE html>
<html>
<head>
    <meta charset='utf-8'>
    <title>부동산 지도</title>
    <link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css' />
    <script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script>
    <style>
        body { margin: 0; padding: 0; }
        #map { height: 100vh; width: 100%; }
        .map-controls {
            position: absolute;
            top: 10px;
            right: 10px;
            z-index: 1000;
            background-color: white;
            padding: 10px;
            border-radius: 5px;
            box-shadow: 0 2px 4px rgba(0,0,0,0.1);
        }
        .control-btn {
            background-color: #4299e1;
            color: white;
            border: none;
            padding: 8px 12px;
            border-radius: 4px;
            cursor: pointer;
            font-size: 12px;
            font-weight: bold;
            margin: 2px;
        }
        .control-btn:hover { background-color: #3182ce; }
    </style>
</head>
<body>
    <div id='map'></div>
    <div class='map-controls'>
        <button class='control-btn' onclick='fitBounds()'>전체 보기</button>
        <button class='control-btn' onclick='toggleMarkers()'>마커 토글</button>
    </div>
    <script>
        let map = L.map('map').setView([%1, %2], 15);
        let markers = [];
        
        L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
            attribution: '© OpenStreetMap contributors'
        }).addTo(map);
        
        // 선택된 부동산 마커
        const selectedProperty = {
            lat: %1,
            lng: %2,
            name: '%3',
            price: '%4',
            type: '%5'
        };
        
        const marker = L.marker([selectedProperty.lat, selectedProperty.lng])
            .addTo(map)
            .bindPopup('<div style="min-width: 200px;"><h3>' + selectedProperty.name + '</h3><p><strong>' + selectedProperty.price + '</strong></p><p>' + selectedProperty.type + '</p></div>');
        
        markers.push(marker);
        
        // 팝업 자동 열기
        marker.openPopup();
        
        function fitBounds() {
            if (markers.length > 0) {
                const group = new L.featureGroup(markers);
                map.fitBounds(group.getBounds().pad(0.1));
            }
        }
        
        function toggleMarkers() {
            markers.forEach(marker => {
                if (map.hasLayer(marker)) {
                    map.removeLayer(marker);
                } else {
                    map.addLayer(marker);
                }
            });
        }
    </script>
</body>
</html>
        )").arg(lat).arg(lng).arg(address).arg(priceText).arg(type);
        
        m_webView->setHtml(mapHTML);
        qDebug() << "✅ Map updated with coordinates:" << lat << lng;
    } else {
        qDebug() << "❌ Invalid coordinates, cannot show map";
        QMessageBox::warning(this, "지도 오류", "해당 부동산의 위치 정보를 찾을 수 없습니다.");
    }
}

bool FinalApp::connectToDatabase()
{
    qDebug() << "=== 데이터베이스 연결 시도 시작 ===";
    
    // MySQL 드라이버 확인
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qDebug() << "❌ MySQL driver not available";
        qDebug() << "Available drivers:" << QSqlDatabase::drivers();
        return false;
    }
    qDebug() << "✅ MySQL driver is available";
    
    // 기존 연결이 있다면 제거
    if (QSqlDatabase::contains("property_connection")) {
        QSqlDatabase::removeDatabase("property_connection");
        qDebug() << "기존 연결 제거됨";
    }
    
    // 데이터베이스 연결
    m_db = QSqlDatabase::addDatabase("QMYSQL", "property_connection");
    m_db.setHostName("localhost");
    m_db.setDatabaseName("property_db");
    m_db.setUserName("root");
    m_db.setPassword("1234");
    m_db.setPort(3306);
    
    qDebug() << "연결 설정:";
    qDebug() << "  Host:" << m_db.hostName();
    qDebug() << "  Database:" << m_db.databaseName();
    qDebug() << "  User:" << m_db.userName();
    qDebug() << "  Port:" << m_db.port();
    
    if (!m_db.open()) {
        qDebug() << "❌ Database connection failed:";
        qDebug() << "  Error:" << m_db.lastError().text();
        qDebug() << "  Error Type:" << m_db.lastError().type();
        qDebug() << "  Error Number:" << m_db.lastError().number();
        return false;
    }
    
    qDebug() << "✅ Database connected successfully";
    m_dbConnected = true;
    
    // 테이블 생성
    createTables();
    
    return true;
}

void FinalApp::createTables()
{
    if (!m_dbConnected) return;
    
    QSqlQuery query(m_db);
    
    // properties 테이블 생성
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS properties (
            id INT AUTO_INCREMENT PRIMARY KEY,
            address VARCHAR(255) NOT NULL,
            price VARCHAR(50) NOT NULL,
            type VARCHAR(50) NOT NULL,
            description TEXT,
            latitude DECIMAL(10, 8),
            longitude DECIMAL(11, 8),
            bedrooms INT,
            bathrooms INT,
            area DECIMAL(10, 2),
            trust_score INT,
            status VARCHAR(50),
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
        )
    )";
    
    if (!query.exec(createTableSQL)) {
        qDebug() << "Failed to create properties table:" << query.lastError().text();
        return;
    }
    
    // favorites 테이블 생성
    QString createFavoritesSQL = R"(
        CREATE TABLE IF NOT EXISTS favorites (
            id INT AUTO_INCREMENT PRIMARY KEY,
            property_id INT,
            user_id VARCHAR(50) DEFAULT 'default',
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (property_id) REFERENCES properties(id) ON DELETE CASCADE
        )
    )";
    
    if (!query.exec(createFavoritesSQL)) {
        qDebug() << "Failed to create favorites table:" << query.lastError().text();
        return;
    }
    
    qDebug() << "Tables created successfully";
}

QList<Property> FinalApp::loadPropertiesFromDatabase()
{
    QList<Property> properties;
    
    if (!m_dbConnected) {
        qDebug() << "Database not connected, using sample data";
        // 샘플 데이터 생성
        return generateSampleProperties();
    }
    
    QSqlQuery query(m_db);
    QString selectSQL = "SELECT * FROM properties ORDER BY created_at DESC";
    
    if (!query.exec(selectSQL)) {
        qDebug() << "Failed to load properties:" << query.lastError().text();
        return properties;
    }
    
    while (query.next()) {
        Property prop;
        prop.id = query.value("id").toInt();
        prop.address = query.value("address").toString();
        prop.price = query.value("price").toString();
        prop.propertyType = query.value("property_type").toString();
        prop.description = query.value("description").toString();
        prop.latitude = query.value("latitude").toDouble();
        prop.longitude = query.value("longitude").toDouble();
        prop.beds = query.value("beds").toInt();
        prop.baths = query.value("baths").toInt();
        prop.sqft = query.value("sqft").toString();
        prop.trustScore = query.value("trust_score").toInt();
        prop.status = query.value("status").toString();
        
        properties.append(prop);
    }
    
    if (properties.isEmpty()) {
        qDebug() << "No properties found in database, inserting sample data";
        insertSampleData();
        return loadPropertiesFromDatabase(); // 재귀 호출로 다시 시도
    }
    
    qDebug() << "Loaded" << properties.size() << "properties from database";
    
    // 테이블에 데이터 표시
    m_propertyTable->setRowCount(properties.size());
    
    for (int i = 0; i < properties.size(); ++i) {
        const Property &prop = properties[i];
        
        // 이미지 (이모지)
        QLabel *imageLabel = new QLabel("🏠");
        imageLabel->setStyleSheet("font-size: 24px; text-align: center;");
        imageLabel->setAlignment(Qt::AlignCenter);
        m_propertyTable->setCellWidget(i, 0, imageLabel);
        
        // 주소
        QTableWidgetItem *addressItem = new QTableWidgetItem(prop.address);
        addressItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_propertyTable->setItem(i, 1, addressItem);
        
        // 가격
        QTableWidgetItem *priceItem = new QTableWidgetItem(prop.price);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_propertyTable->setItem(i, 2, priceItem);
        
        // 타입
        QTableWidgetItem *typeItem = new QTableWidgetItem(prop.propertyType);
        typeItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 3, typeItem);
        
        // 상세정보
        QString details = QString("침실: %1 | 욕실: %2 | 면적: %3 | 신뢰도: %4%")
                         .arg(prop.beds).arg(prop.baths).arg(prop.sqft).arg(prop.trustScore);
        QTableWidgetItem *detailsItem = new QTableWidgetItem(details);
        detailsItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_propertyTable->setItem(i, 4, detailsItem);
        
        // 액션 버튼들
        QWidget *actionWidget = new QWidget();
        QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
        actionLayout->setContentsMargins(6, 6, 6, 6);
        actionLayout->setSpacing(6);

        QPushButton *detailBtn = new QPushButton("상세");
        detailBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #3182ce; }");
        detailBtn->setFixedSize(55, 30);
        connect(detailBtn, &QPushButton::clicked, this, &FinalApp::onDetailClicked);
        actionLayout->addWidget(detailBtn);

        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #dd6b20; }");
        mapBtn->setFixedSize(55, 30);
        connect(mapBtn, &QPushButton::clicked, this, &FinalApp::onMapClicked);
        actionLayout->addWidget(mapBtn);

        QPushButton *favBtn = new QPushButton("♡");
        favBtn->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #c53030; }");
        favBtn->setFixedSize(45, 30);
        connect(favBtn, &QPushButton::clicked, this, &FinalApp::onFavoriteClicked);
        actionLayout->addWidget(favBtn);
        
        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }
    
    return properties;
}

void FinalApp::refreshPropertyList()
{
    qDebug() << "Refreshing property list from database...";
    
    // 데이터베이스에서 최신 데이터 로드
    QList<Property> properties = loadPropertiesFromDatabase();
    
    if (properties.isEmpty()) {
        QMessageBox::warning(this, "새로고침", "데이터베이스에서 부동산 데이터를 로드할 수 없습니다.");
        return;
    }
    
    // 테이블 업데이트
    m_propertyTable->setRowCount(properties.size());
    
    for (int i = 0; i < properties.size(); ++i) {
        const Property& property = properties[i];
        
        // 이미지 (간단한 아이콘)
        QLabel *imageLabel = new QLabel("🏠");
        imageLabel->setStyleSheet("font-size: 24px; text-align: center;");
        imageLabel->setAlignment(Qt::AlignCenter);
        m_propertyTable->setCellWidget(i, 0, imageLabel);
        
        // 주소
        QTableWidgetItem *addressItem = new QTableWidgetItem(property.address);
        addressItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        addressItem->setFont(QFont("Arial", 12, QFont::Bold));
        m_propertyTable->setItem(i, 1, addressItem);
        
        // 가격
        QTableWidgetItem *priceItem = new QTableWidgetItem(property.price);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        priceItem->setFont(QFont("Arial", 12, QFont::Bold));
        priceItem->setForeground(QBrush(QColor("#e53e3e")));
        m_propertyTable->setItem(i, 2, priceItem);
        
        // 타입
        QTableWidgetItem *typeItem = new QTableWidgetItem(property.propertyType);
        typeItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 3, typeItem);
        
        // 상세 정보
        QString details = QString("%1침 %2욕 • %3").arg(property.beds).arg(property.baths).arg(property.sqft);
        QTableWidgetItem *detailsItem = new QTableWidgetItem(details);
        detailsItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 4, detailsItem);
        
        // 액션 버튼들
        QWidget *actionWidget = new QWidget();
        QHBoxLayout *actionLayout = new QHBoxLayout(actionWidget);
        actionLayout->setContentsMargins(6, 6, 6, 6);
        actionLayout->setSpacing(6);

        QPushButton *detailBtn = new QPushButton("상세");
        detailBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #3182ce; }");
        detailBtn->setFixedSize(55, 30);
        connect(detailBtn, &QPushButton::clicked, this, &FinalApp::onDetailClicked);
        actionLayout->addWidget(detailBtn);

        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #48bb78; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #38a169; }");
        mapBtn->setFixedSize(55, 30);
        connect(mapBtn, &QPushButton::clicked, this, &FinalApp::onMapClicked);
        actionLayout->addWidget(mapBtn);

        QPushButton *favBtn = new QPushButton("♡");
        favBtn->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 6px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #c53030; }");
        favBtn->setFixedSize(45, 30);
        connect(favBtn, &QPushButton::clicked, this, &FinalApp::onFavoriteClicked);
        actionLayout->addWidget(favBtn);
        
        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }
    
    m_propertyTable->resizeColumnsToContents();
    
    QMessageBox::information(this, "새로고침", QString("부동산 목록이 새로고침되었습니다. (총 %1개)").arg(properties.size()));
}

void FinalApp::insertSampleData()
{
    if (!m_dbConnected) return;
    
    QSqlQuery query(m_db);
    
    // 기존 데이터 삭제
    query.exec("DELETE FROM properties");
    query.exec("DELETE FROM favorites");
    
    // 샘플 데이터 삽입
    QString insertSQL = R"(
        INSERT INTO properties (address, price, type, description, latitude, longitude, bedrooms, bathrooms, area, trust_score, status) VALUES
        ('서울특별시 강남구 역삼동 테헤란로 123', '15억 5천만원', '아파트', '강남 중심가 최고급 아파트', 37.5665, 126.9780, 3, 2, 84.5, 95, '매매'),
        ('서울특별시 서초구 서초동 서초대로 456', '12억 3천만원', '아파트', '서초구 프리미엄 아파트', 37.4947, 127.0267, 2, 2, 72.3, 92, '매매'),
        ('서울특별시 송파구 잠실동 올림픽로 789', '18억 7천만원', '아파트', '잠실 래미안 아파트', 37.5133, 127.1028, 4, 3, 102.7, 98, '매매'),
        ('서울특별시 마포구 홍대입구역 상수동 101', '8억 5천만원', '오피스텔', '홍대 상권 오피스텔', 37.5563, 126.9236, 1, 1, 33.2, 85, '매매'),
        ('서울특별시 용산구 이태원동 이태원로 202', '6억 2천만원', '빌라', '이태원 빌라', 37.5347, 126.9947, 2, 1, 45.8, 78, '매매'),
        ('서울특별시 강동구 천호동 천호대로 303', '9억 8천만원', '아파트', '천호동 신축 아파트', 37.5384, 127.1234, 3, 2, 78.9, 88, '매매'),
        ('서울특별시 노원구 상계동 노원로 404', '7억 1천만원', '아파트', '노원구 아파트', 37.6542, 127.0568, 2, 2, 65.4, 82, '매매'),
        ('서울특별시 도봉구 쌍문동 도봉로 505', '5억 9천만원', '빌라', '도봉구 빌라', 37.6489, 127.0345, 2, 1, 42.1, 75, '매매'),
        ('서울특별시 성북구 성북동 성북로 606', '11억 2천만원', '아파트', '성북구 아파트', 37.5894, 127.0037, 3, 2, 89.3, 90, '매매'),
        ('서울특별시 중랑구 망우동 망우로 707', '6억 8천만원', '아파트', '중랑구 아파트', 37.5990, 127.0924, 2, 2, 71.6, 80, '매매'),
        ('New York, NY 10001, USA', '$1,200,000', 'Apartment', 'Manhattan luxury apartment', 40.7589, -73.9851, 2, 2, 120.5, 95, 'For Sale'),
        ('Los Angeles, CA 90210, USA', '$850,000', 'House', 'Beverly Hills house', 34.0736, -118.4004, 3, 3, 200.0, 92, 'For Sale'),
        ('Chicago, IL 60601, USA', '$650,000', 'Condo', 'Downtown Chicago condo', 41.8781, -87.6298, 2, 2, 95.0, 88, 'For Sale'),
        ('Miami, FL 33101, USA', '$750,000', 'Apartment', 'Miami Beach apartment', 25.7617, -80.1918, 2, 2, 110.0, 85, 'For Sale'),
        ('Seattle, WA 98101, USA', '$900,000', 'House', 'Seattle modern house', 47.6062, -122.3321, 4, 3, 180.0, 90, 'For Sale'),
        ('Boston, MA 02101, USA', '$1,100,000', 'Townhouse', 'Boston townhouse', 42.3601, -71.0589, 3, 2, 150.0, 93, 'For Sale'),
        ('San Francisco, CA 94102, USA', '$1,500,000', 'Condo', 'SF downtown condo', 37.7749, -122.4194, 2, 2, 85.0, 96, 'For Sale'),
        ('Austin, TX 78701, USA', '$650,000', 'House', 'Austin modern house', 30.2672, -97.7431, 3, 2, 160.0, 87, 'For Sale'),
        ('Denver, CO 80202, USA', '$550,000', 'Condo', 'Denver mountain view condo', 39.7392, -104.9903, 2, 2, 100.0, 84, 'For Sale'),
        ('Portland, OR 97201, USA', '$700,000', 'House', 'Portland eco-friendly house', 45.5152, -122.6784, 3, 2, 140.0, 89, 'For Sale')
    )";
    
    if (!query.exec(insertSQL)) {
        qDebug() << "Failed to insert sample data:" << query.lastError().text();
        return;
    }
    
    qDebug() << "Sample data inserted successfully";
    
    // 데이터 다시 로드
    loadPropertiesFromDatabase();
}

QString FinalApp::generateMapHTML()
{
    QString fitBoundsText = m_englishMode ? "Fit All" : "전체 보기";
    QString toggleMarkersText = m_englishMode ? "Toggle Markers" : "마커 토글";
    QString mapTitle = m_englishMode ? "Property Map" : "부동산 지도";
    
    QString mapHTML = QString(R"(
<!DOCTYPE html>
<html>
<head>
    <meta charset='utf-8'>
    <title>%1</title>
    <link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css' />
    <script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script>
    <style>
        body { margin: 0; padding: 0; }
        #map { height: 100vh; width: 100%; }
        .map-controls {
            position: absolute;
            top: 10px;
            right: 10px;
            z-index: 1000;
            background-color: white;
            padding: 10px;
            border-radius: 5px;
            box-shadow: 0 2px 4px rgba(0,0,0,0.1);
        }
        .control-btn {
            background-color: #4299e1;
            color: white;
            border: none;
            padding: 8px 12px;
            border-radius: 4px;
            cursor: pointer;
            font-size: 12px;
            font-weight: bold;
            margin: 2px;
        }
        .control-btn:hover {
            background-color: #3182ce;
        }
    </style>
</head>
<body>
    <div id='map'></div>
    <div class='map-controls'>
        <button class='control-btn' onclick='fitBounds()'>%2</button>
        <button class='control-btn' onclick='toggleMarkers()'>%3</button>
    </div>
    <script>
        let map = L.map('map').setView([37.5665, 126.9780], 13);
        let markers = [];
        
        L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
            attribution: '© OpenStreetMap contributors'
        }).addTo(map);
        
        const properties = [
            {lat: 37.5665, lng: 126.9780, name: '강남구 역삼동', price: '12억 5천만원', type: '아파트'},
            {lat: 37.4947, lng: 127.0276, name: '서초구 서초동', price: '9억 8천만원', type: '빌라'},
            {lat: 37.5133, lng: 127.1028, name: '송파구 잠실동', price: '18억원', type: '단독주택'},
            {lat: 37.5563, lng: 126.9226, name: '마포구 홍대입구역', price: '6억 5천만원', type: '오피스텔'},
            {lat: 37.5636, lng: 126.9826, name: '중구 명동', price: '35억원', type: '상가'},
            {lat: 37.5347, lng: 126.9944, name: '용산구 이태원동', price: '15억 2천만원', type: '아파트'}
        ];
        
        properties.forEach(property => {
            const marker = L.marker([property.lat, property.lng])
                .addTo(map)
                .bindPopup('<div style="min-width: 200px;"><h3>' + property.name + '</h3><p><strong>' + property.price + '</strong></p><p>' + property.type + '</p></div>');
            markers.push(marker);
        });
        
        function fitBounds() {
            if (markers.length > 0) {
                const group = new L.featureGroup(markers);
                map.fitBounds(group.getBounds().pad(0.1));
            }
        }
        
        function toggleMarkers() {
            markers.forEach(marker => {
                if (map.hasLayer(marker)) {
                    map.removeLayer(marker);
                } else {
                    map.addLayer(marker);
                }
            });
        }
    </script>
</body>
</html>
    )").arg(mapTitle, fitBoundsText, toggleMarkersText);
    
    return mapHTML;
}

int FinalApp::getPropertyIdFromRow(int row)
{
    qDebug() << "=== getPropertyIdFromRow called ===";
    qDebug() << "Row:" << row;
    qDebug() << "Table row count:" << m_propertyTable->rowCount();
    qDebug() << "Database connected:" << m_dbConnected;
    qDebug() << "Database open:" << m_db.isOpen();
    
    if (!m_db.isOpen() || row < 0 || row >= m_propertyTable->rowCount()) {
        qDebug() << "❌ Invalid conditions for getting property ID";
        return -1;
    }
    
    // 테이블에서 주소를 가져와서 데이터베이스에서 실제 ID 찾기
    QString address = m_propertyTable->item(row, 1)->text();
    qDebug() << "Looking for address:" << address;
    
    QSqlQuery query(m_db);
    query.prepare("SELECT id FROM properties WHERE address = ?");
    query.addBindValue(address);
    
    if (query.exec() && query.next()) {
        int id = query.value(0).toInt();
        qDebug() << "✅ Found property ID" << id << "for address:" << address;
        return id;
    } else {
        qDebug() << "❌ Failed to find property ID for address:" << address;
        qDebug() << "  Error:" << query.lastError().text();
        
        // 대안: 행 번호 + 1을 ID로 사용 (샘플 데이터의 경우)
        int fallbackId = row + 1;
        qDebug() << "Using fallback ID:" << fallbackId;
        return fallbackId;
    }
}

void FinalApp::addFavoriteToDatabase(int propertyId)
{
    qDebug() << "=== addFavoriteToDatabase called ===";
    qDebug() << "Database connected:" << m_dbConnected;
    qDebug() << "Database open:" << m_db.isOpen();
    qDebug() << "Property ID:" << propertyId;
    
    if (!m_db.isOpen()) {
        qDebug() << "❌ Database not open, cannot add favorite";
        return;
    }
    
    // 중복 확인
    QSqlQuery checkQuery(m_db);
    checkQuery.prepare("SELECT COUNT(*) FROM favorites WHERE property_id = ?");
    checkQuery.addBindValue(propertyId);
    
    if (checkQuery.exec() && checkQuery.next()) {
        int count = checkQuery.value(0).toInt();
        if (count > 0) {
            qDebug() << "⚠️ Favorite already exists for property ID:" << propertyId;
            return;
        }
    }
    
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO favorites (property_id, created_at) VALUES (?, NOW())");
    query.addBindValue(propertyId);
    
    if (query.exec()) {
        qDebug() << "✅ Favorite added to database for property ID:" << propertyId;
    } else {
        qDebug() << "❌ Failed to add favorite to database:";
        qDebug() << "  Error:" << query.lastError().text();
        qDebug() << "  Error Type:" << query.lastError().type();
        qDebug() << "  Error Number:" << query.lastError().number();
    }
}

void FinalApp::removeFavoriteFromDatabase(int propertyId)
{
    qDebug() << "=== removeFavoriteFromDatabase called ===";
    qDebug() << "Database connected:" << m_dbConnected;
    qDebug() << "Database open:" << m_db.isOpen();
    qDebug() << "Property ID:" << propertyId;
    
    if (!m_db.isOpen()) {
        qDebug() << "❌ Database not open, cannot remove favorite";
        return;
    }
    
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM favorites WHERE property_id = ?");
    query.addBindValue(propertyId);
    
    if (query.exec()) {
        qDebug() << "✅ Favorite removed from database for property ID:" << propertyId;
        qDebug() << "  Rows affected:" << query.numRowsAffected();
    } else {
        qDebug() << "❌ Failed to remove favorite from database:";
        qDebug() << "  Error:" << query.lastError().text();
        qDebug() << "  Error Type:" << query.lastError().type();
        qDebug() << "  Error Number:" << query.lastError().number();
    }
}

void FinalApp::loadFavoritesFromDatabase()
{
    qDebug() << "=== loadFavoritesFromDatabase called ===";
    qDebug() << "Database connected:" << m_dbConnected;
    qDebug() << "Database open:" << m_db.isOpen();
    
    if (!m_db.isOpen()) {
        qDebug() << "❌ Database not open, cannot load favorites";
        return;
    }
    
    qDebug() << "Loading favorites from database...";
    m_favoriteIds.clear();
    
    QSqlQuery query(m_db);
    query.prepare("SELECT property_id FROM favorites ORDER BY created_at DESC");
    
    if (query.exec()) {
        while (query.next()) {
            int propertyId = query.value(0).toInt();
            m_favoriteIds.append(propertyId);
            qDebug() << "Found favorite property ID:" << propertyId;
        }
        qDebug() << "✅ Loaded" << m_favoriteIds.size() << "favorites from database";
    } else {
        qDebug() << "❌ Failed to load favorites from database:";
        qDebug() << "  Error:" << query.lastError().text();
        qDebug() << "  Error Type:" << query.lastError().type();
        qDebug() << "  Error Number:" << query.lastError().number();
    }
}

QList<Property> FinalApp::generateSampleProperties()
{
    QList<Property> properties;
    
    // 한국 부동산 샘플 데이터
    Property k1, k2, k3, k4, k5, k6, k7, k8, k9, k10;
    k1.id = 1; k1.address = "강남구 역삼동 테헤란로 123"; k1.price = "15억 5천만원"; k1.propertyType = "아파트"; k1.beds = 3; k1.baths = 2; k1.sqft = "120㎡"; k1.trustScore = 85; k1.latitude = 37.5665; k1.longitude = 126.9780;
    k2.id = 2; k2.address = "서초구 서초동 서초대로 456"; k2.price = "12억 8천만원"; k2.propertyType = "빌라"; k2.beds = 4; k2.baths = 3; k2.sqft = "180㎡"; k2.trustScore = 90; k2.latitude = 37.4947; k2.longitude = 127.0276;
    k3.id = 3; k3.address = "송파구 잠실동 올림픽로 789"; k3.price = "22억 5천만원"; k3.propertyType = "아파트"; k3.beds = 4; k3.baths = 3; k3.sqft = "150㎡"; k3.trustScore = 88; k3.latitude = 37.5133; k3.longitude = 127.1028;
    k4.id = 4; k4.address = "마포구 홍대입구역 와우산로 258"; k4.price = "6억 5천만원"; k4.propertyType = "오피스텔"; k4.beds = 2; k4.baths = 1; k4.sqft = "80㎡"; k4.trustScore = 75; k4.latitude = 37.5563; k4.longitude = 126.9226;
    k5.id = 5; k5.address = "용산구 이태원동 이태원로 741"; k5.price = "15억 2천만원"; k5.propertyType = "빌라"; k5.beds = 4; k5.baths = 3; k5.sqft = "140㎡"; k5.trustScore = 82; k5.latitude = 37.5347; k5.longitude = 126.9944;
    k6.id = 6; k6.address = "중구 명동 명동길 963"; k6.price = "35억원"; k6.propertyType = "상가"; k6.beds = 0; k6.baths = 2; k6.sqft = "500㎡"; k6.trustScore = 95; k6.latitude = 37.5636; k6.longitude = 126.9826;
    k7.id = 7; k7.address = "강동구 천호동 천호대로 357"; k7.price = "7억 2천만원"; k7.propertyType = "아파트"; k7.beds = 2; k7.baths = 2; k7.sqft = "95㎡"; k7.trustScore = 78; k7.latitude = 37.5384; k7.longitude = 127.1238;
    k8.id = 8; k8.address = "노원구 상계동 노원로 579"; k8.price = "4억 5천만원"; k8.propertyType = "아파트"; k8.beds = 2; k8.baths = 1; k8.sqft = "75㎡"; k8.trustScore = 72; k8.latitude = 37.6542; k8.longitude = 127.0568;
    k9.id = 9; k9.address = "강서구 화곡동 화곡로 913"; k9.price = "5억 1천만원"; k9.propertyType = "아파트"; k9.beds = 2; k9.baths = 2; k9.sqft = "85㎡"; k9.trustScore = 76; k9.latitude = 37.5431; k9.longitude = 126.8405;
    k10.id = 10; k10.address = "영등포구 여의도 여의대로 135"; k10.price = "8억 5천만원"; k10.propertyType = "오피스텔"; k10.beds = 3; k10.baths = 2; k10.sqft = "90㎡"; k10.trustScore = 80; k10.latitude = 37.5219; k10.longitude = 126.9242;
    
    // 미국 부동산 샘플 데이터
    Property u1, u2, u3, u4, u5, u6, u7, u8, u9, u10;
    u1.id = 11; u1.address = "123 Main St, New York, NY 10001"; u1.price = "$1,250,000"; u1.propertyType = "Condo"; u1.beds = 2; u1.baths = 2; u1.sqft = "1,200 sqft"; u1.trustScore = 88; u1.latitude = 40.7589; u1.longitude = -73.9851;
    u2.id = 12; u2.address = "456 Oak Ave, Los Angeles, CA 90210"; u2.price = "$2,100,000"; u2.propertyType = "House"; u2.beds = 4; u2.baths = 3; u2.sqft = "2,500 sqft"; u2.trustScore = 92; u2.latitude = 34.0736; u2.longitude = -118.4004;
    u3.id = 13; u3.address = "789 Pine St, San Francisco, CA 94102"; u3.price = "$3,500,000"; u3.propertyType = "Townhouse"; u3.beds = 3; u3.baths = 2; u3.sqft = "1,800 sqft"; u3.trustScore = 95; u3.latitude = 37.7749; u3.longitude = -122.4194;
    u4.id = 14; u4.address = "321 Elm St, Chicago, IL 60601"; u4.price = "$850,000"; u4.propertyType = "Apartment"; u4.beds = 2; u4.baths = 1; u4.sqft = "1,000 sqft"; u4.trustScore = 82; u4.latitude = 41.8781; u4.longitude = -87.6298;
    u5.id = 15; u5.address = "654 Maple Dr, Miami, FL 33101"; u5.price = "$1,800,000"; u5.propertyType = "Penthouse"; u5.beds = 3; u5.baths = 3; u5.sqft = "2,200 sqft"; u5.trustScore = 90; u5.latitude = 25.7617; u5.longitude = -80.1918;
    u6.id = 16; u6.address = "987 Cedar Ln, Seattle, WA 98101"; u6.price = "$1,450,000"; u6.propertyType = "House"; u6.beds = 3; u6.baths = 2; u6.sqft = "1,600 sqft"; u6.trustScore = 85; u6.latitude = 47.6062; u6.longitude = -122.3321;
    u7.id = 17; u7.address = "147 Birch St, Boston, MA 02101"; u7.price = "$1,650,000"; u7.propertyType = "Condo"; u7.beds = 2; u7.baths = 2; u7.sqft = "1,300 sqft"; u7.trustScore = 87; u7.latitude = 42.3601; u7.longitude = -71.0589;
    u8.id = 18; u8.address = "258 Spruce Ave, Austin, TX 78701"; u8.price = "$950,000"; u8.propertyType = "House"; u8.beds = 3; u8.baths = 2; u8.sqft = "1,400 sqft"; u8.trustScore = 83; u8.latitude = 30.2672; u8.longitude = -97.7431;
    u9.id = 19; u9.address = "369 Willow Way, Denver, CO 80201"; u9.price = "$1,200,000"; u9.propertyType = "Townhouse"; u9.beds = 3; u9.baths = 2; u9.sqft = "1,500 sqft"; u9.trustScore = 86; u9.latitude = 39.7392; u9.longitude = -104.9903;
    u10.id = 20; u10.address = "741 Ash Blvd, Portland, OR 97201"; u10.price = "$1,100,000"; u10.propertyType = "House"; u10.beds = 2; u10.baths = 2; u10.sqft = "1,350 sqft"; u10.trustScore = 84; u10.latitude = 45.5152; u10.longitude = -122.6784;
    
    properties << k1 << k2 << k3 << k4 << k5 << k6 << k7 << k8 << k9 << k10;
    properties << u1 << u2 << u3 << u4 << u5 << u6 << u7 << u8 << u9 << u10;
    
    qDebug() << "샘플 데이터" << properties.size() << "개 생성됨";
    return properties;
}
