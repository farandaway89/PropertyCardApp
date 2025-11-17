#include "ModernPropertyCard.h"
#include "DatabaseManager.h"
#include "OpenStreetMapWidget.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QFrame>
#include <QPixmap>
#include <QPainter>
#include <QBrush>
#include <QLinearGradient>
#include <QDebug>

ModernPropertyCard::ModernPropertyCard(const Property& property, QWidget *parent)
    : QWidget(parent), m_property(property)
{
    setupModernLayout(property);
    setStyleSheet(getRedfindInspiredStyle() + 
        "ModernPropertyCard:hover { border: 2px solid #4299e1; }"
        "ModernPropertyCard { cursor: pointer; transition: all 0.3s ease; }");
    setFixedSize(350, 480); // 카드 크기 축소
    setupAnimations();
    
    // 마우스 클릭 이벤트 설정
    setMouseTracking(true);
}

void ModernPropertyCard::setupModernLayout(const Property& property)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // 이미지 영역
    m_imageLabel = new QLabel();
    m_imageLabel->setFixedHeight(220);
    m_imageLabel->setStyleSheet("background-color: #f0f0f0; border-radius: 12px;");
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setScaledContents(true);
    
    // 이미지 로딩
    if (!property.imageUrl.isEmpty()) {
        QPixmap pixmap;
        if (pixmap.load(property.imageUrl)) {
            m_imageLabel->setPixmap(pixmap.scaled(m_imageLabel->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        } else {
            m_imageLabel->setText("이미지를 불러올 수 없습니다");
            m_imageLabel->setStyleSheet("background-color: #f0f0f0; border-radius: 12px; color: #666; font-size: 14px;");
        }
    } else {
        m_imageLabel->setText("부동산 이미지");
        m_imageLabel->setStyleSheet("background-color: #f0f0f0; border-radius: 12px; color: #666; font-size: 14px;");
    }
    
    // 상태 라벨 (이미지 위에 오버레이)
    m_statusLabel = new QLabel(property.status);
    m_statusLabel->setParent(m_imageLabel);
    m_statusLabel->setGeometry(10, 10, 80, 25);
    QString statusColor = (property.status == "For Sale") ? "#48bb78" : 
                         (property.status == "Sold") ? "#e53e3e" : 
                         (property.status == "Pending") ? "#ed8936" : "#4299e1";
    m_statusLabel->setStyleSheet(QString("QLabel { background: %1; color: white; border-radius: 12px; font-size: 11px; font-weight: bold; }").arg(statusColor));
    m_statusLabel->setAlignment(Qt::AlignCenter);
    
    // 즐겨찾기 버튼 (이미지 위에 오버레이)
    m_favoriteBtn = new QPushButton(property.isFavorite ? "♥" : "♡");
    m_favoriteBtn->setParent(m_imageLabel);
    m_favoriteBtn->setGeometry(330, 10, 35, 35);
    m_favoriteBtn->setStyleSheet("QPushButton { background: rgba(255,255,255,0.9); border-radius: 17px; font-size: 18px; color: #e53e3e; } QPushButton:hover { background: rgba(255,255,255,1); }");
    connect(m_favoriteBtn, &QPushButton::clicked, this, &ModernPropertyCard::onFavoriteClicked);

    mainLayout->addWidget(m_imageLabel);

    // 컨텐츠 영역
    QFrame *contentFrame = new QFrame();
    contentFrame->setStyleSheet("background-color: white; border-radius: 0px 0px 12px 12px;");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentFrame);
    contentLayout->setContentsMargins(20, 15, 20, 20);
    contentLayout->setSpacing(12);

    // 타입 라벨
    m_typeLabel = new QLabel(property.propertyType);
    m_typeLabel->setStyleSheet("font-size: 11px; color: #4299e1; font-weight: 600; text-transform: uppercase; letter-spacing: 1px;");
    contentLayout->addWidget(m_typeLabel);

    // 가격
    m_priceLabel = new QLabel(property.price);
    m_priceLabel->setStyleSheet("font-size: 26px; font-weight: bold; color: #2d3748; margin: 5px 0;");

    // 주소
    m_addressLabel = new QLabel(property.address);
    m_addressLabel->setStyleSheet("font-size: 14px; color: #718096; margin-bottom: 8px; line-height: 1.4;");
    m_addressLabel->setWordWrap(true);

    // 상세 정보 (침실, 욕실, 면적)
    QHBoxLayout *detailsLayout = new QHBoxLayout();
    detailsLayout->setSpacing(12);
    
    QLabel *bedsLabel = new QLabel(QString("🛏 %1").arg(property.beds));
    bedsLabel->setStyleSheet("font-size: 13px; color: #4a5568; padding: 6px 10px; background-color: #f7fafc; border-radius: 6px; font-weight: 500;");
    
    QLabel *bathsLabel = new QLabel(QString("🚿 %1").arg(property.baths));
    bathsLabel->setStyleSheet("font-size: 13px; color: #4a5568; padding: 6px 10px; background-color: #f7fafc; border-radius: 6px; font-weight: 500;");
    
    QLabel *sqftLabel = new QLabel(QString("📐 %1").arg(property.sqft));
    sqftLabel->setStyleSheet("font-size: 13px; color: #4a5568; padding: 6px 10px; background-color: #f7fafc; border-radius: 6px; font-weight: 500;");

    detailsLayout->addWidget(bedsLabel);
    detailsLayout->addWidget(bathsLabel);
    detailsLayout->addWidget(sqftLabel);
    detailsLayout->addStretch();

    // 신뢰도 점수
    QHBoxLayout *trustLayout = new QHBoxLayout();
    m_trustScoreLabel = new QLabel("신뢰도 점수");
    m_trustScoreLabel->setStyleSheet("font-size: 12px; color: #4a5568; font-weight: 600;");
    
    m_trustScoreBar = new QProgressBar();
    m_trustScoreBar->setRange(0, 100);
    m_trustScoreBar->setValue(property.trustScore);
    m_trustScoreBar->setFixedHeight(10);
    m_trustScoreBar->setTextVisible(false);
    m_trustScoreBar->setStyleSheet(
        "QProgressBar { background-color: #e2e8f0; border-radius: 5px; }"
        "QProgressBar::chunk { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #48bb78, stop:1 #38a169); border-radius: 5px; }"
    );

    QLabel *scoreLabel = new QLabel(QString("%1%").arg(property.trustScore));
    scoreLabel->setStyleSheet("font-size: 12px; color: #38a169; font-weight: bold;");

    trustLayout->addWidget(m_trustScoreLabel);
    trustLayout->addStretch();
    trustLayout->addWidget(scoreLabel);

    // 버튼 영역
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(8);
    
    // 상세보기 버튼
    m_detailsBtn = new QPushButton("상세보기");
    m_detailsBtn->setFixedHeight(40);
    m_detailsBtn->setStyleSheet(
        "QPushButton {"
        " background-color: #4299e1;"
        " color: white;"
        " border: none;"
        " border-radius: 8px;"
        " font-weight: bold;"
        " font-size: 12px;"
        "}"
        "QPushButton:hover {"
        " background-color: #3182ce;"
        "}"
    );
    connect(m_detailsBtn, &QPushButton::clicked, this, &ModernPropertyCard::onDetailsClicked);
    
    // 지도보기 버튼
    m_mapBtn = new QPushButton("🗺️ 지도보기");
    m_mapBtn->setFixedHeight(40);
    m_mapBtn->setStyleSheet(
        "QPushButton {"
        " background-color: #ed8936;"
        " color: white;"
        " border: none;"
        " border-radius: 8px;"
        " font-weight: bold;"
        " font-size: 12px;"
        "}"
        "QPushButton:hover {"
        " background-color: #dd6b20;"
        "}"
    );
    connect(m_mapBtn, &QPushButton::clicked, this, &ModernPropertyCard::onMapClicked);

    // 대출계산 버튼
    QPushButton *mortgageBtn = new QPushButton("대출계산");
    mortgageBtn->setFixedHeight(40);
    mortgageBtn->setStyleSheet(
        "QPushButton {"
        " background-color: #48bb78;"
        " color: white;"
        " border: none;"
        " border-radius: 8px;"
        " font-weight: bold;"
        " font-size: 12px;"
        "}"
        "QPushButton:hover {"
        " background-color: #38a169;"
        "}"
    );
    connect(mortgageBtn, &QPushButton::clicked, [this]() {
        MortgageCalculator calculator(m_property, this);
        calculator.exec();
    });

    // 투어 버튼
    m_tourBtn = new QPushButton("투어 예약");
    m_tourBtn->setFixedHeight(40);
    m_tourBtn->setStyleSheet(
        "QPushButton {"
        " background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2);"
        " color: white;"
        " border: none;"
        " border-radius: 8px;"
        " font-weight: bold;"
        " font-size: 12px;"
        "}"
        "QPushButton:hover {"
        " background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #5a67d8, stop:1 #674191);"
        "}"
    );
    connect(m_tourBtn, &QPushButton::clicked, this, &ModernPropertyCard::onTourClicked);
    
    buttonLayout->addWidget(m_detailsBtn);
    buttonLayout->addWidget(mortgageBtn);
    buttonLayout->addWidget(m_tourBtn);
    buttonLayout->addWidget(m_mapBtn);

    // 전체 레이아웃 구성
    contentLayout->addWidget(m_priceLabel);
    contentLayout->addWidget(m_addressLabel);
    contentLayout->addLayout(detailsLayout);
    contentLayout->addLayout(trustLayout);
    contentLayout->addLayout(buttonLayout);

    mainLayout->addWidget(contentFrame);
    
    // 그림자 효과 추가
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(25);
    shadow->setColor(QColor(0, 0, 0, 30));
    shadow->setOffset(0, 8);
    setGraphicsEffect(shadow);
}

void ModernPropertyCard::updateProperty(const Property& property)
{
    m_property = property;
    setupModernLayout(property);
    updateFavoriteButton();
}

void ModernPropertyCard::updateFavoriteButton()
{
    m_favoriteBtn->setText(m_property.isFavorite ? "♥" : "♡");
    QString color = m_property.isFavorite ? "#e53e3e" : "#999";
    m_favoriteBtn->setStyleSheet(QString("QPushButton { background: rgba(255,255,255,0.9); border-radius: 17px; font-size: 18px; color: %1; } QPushButton:hover { background: rgba(255,255,255,1); }").arg(color));
}

void ModernPropertyCard::setupAnimations()
{
    // 호버 효과를 위한 애니메이션
    QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(opacityEffect);
    
    QPropertyAnimation *fadeIn = new QPropertyAnimation(opacityEffect, "opacity");
    fadeIn->setDuration(300);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start();
}

void ModernPropertyCard::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit cardClicked(m_property.id);
    }
    QWidget::mousePressEvent(event);
}

void ModernPropertyCard::onFavoriteClicked()
{
    m_property.isFavorite = !m_property.isFavorite;
    updateFavoriteButton();
    emit favoriteToggled(m_property.id, m_property.isFavorite);
    qDebug() << "즐겨찾기 토글:" << m_property.id << m_property.isFavorite;
}

void ModernPropertyCard::onTourClicked()
{
    emit tourRequested(m_property.id);
    qDebug() << "투어 예약 요청:" << m_property.id;
}

void ModernPropertyCard::onDetailsClicked()
{
    emit detailsRequested(m_property.id);
    qDebug() << "상세보기 요청:" << m_property.id;
}

void ModernPropertyCard::onMapClicked()
{
    emit mapRequested(m_property.id);
    qDebug() << "지도보기 요청:" << m_property.id;
}

QString ModernPropertyCard::getRedfindInspiredStyle()
{
    return "QWidget { background-color: #f7fafc; border-radius: 12px; }";
}

// PropertyDetailsDialog 구현
PropertyDetailsDialog::PropertyDetailsDialog(const Property& property, QWidget *parent)
    : QDialog(parent), m_property(property)
{
    setupUI(property);
    setWindowTitle(QString("부동산 상세정보 - %1").arg(property.address));
    setModal(true);
    resize(800, 600);
}

void PropertyDetailsDialog::setupUI(const Property& property)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 탭 위젯
    QTabWidget *tabWidget = new QTabWidget();
    
    // 기본 정보 탭
    QWidget *basicTab = new QWidget();
    QVBoxLayout *basicLayout = new QVBoxLayout(basicTab);
    
    // 이미지 영역
    QHBoxLayout *imageLayout = new QHBoxLayout();
    m_mainImageLabel = new QLabel();
    m_mainImageLabel->setFixedSize(400, 300);
    m_mainImageLabel->setStyleSheet("border: 2px solid #e2e8f0; border-radius: 8px;");
    m_mainImageLabel->setAlignment(Qt::AlignCenter);
    m_mainImageLabel->setScaledContents(true);
    
    if (!property.imageUrl.isEmpty()) {
        QPixmap pixmap(property.imageUrl);
        if (!pixmap.isNull()) {
            m_mainImageLabel->setPixmap(pixmap.scaled(400, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    } else {
        m_mainImageLabel->setText("이미지 없음");
    }
    
    // 이미지 리스트
    m_imageList = new QListWidget();
    m_imageList->setMaximumWidth(200);
    m_imageList->setStyleSheet("QListWidget { border: 1px solid #e2e8f0; border-radius: 4px; }");
    loadPropertyImages();
    connect(m_imageList, &QListWidget::itemClicked, this, &PropertyDetailsDialog::onImageClicked);
    
    imageLayout->addWidget(m_mainImageLabel);
    imageLayout->addWidget(m_imageList);
    basicLayout->addLayout(imageLayout);
    
    // 기본 정보
    QGroupBox *infoGroup = new QGroupBox("기본 정보");
    QGridLayout *infoLayout = new QGridLayout(infoGroup);
    
    infoLayout->addWidget(new QLabel("가격:"), 0, 0);
    infoLayout->addWidget(new QLabel(property.price), 0, 1);
    infoLayout->addWidget(new QLabel("주소:"), 1, 0);
    infoLayout->addWidget(new QLabel(property.address), 1, 1);
    infoLayout->addWidget(new QLabel("타입:"), 2, 0);
    infoLayout->addWidget(new QLabel(property.propertyType), 2, 1);
    infoLayout->addWidget(new QLabel("상태:"), 3, 0);
    infoLayout->addWidget(new QLabel(property.status), 3, 1);
    infoLayout->addWidget(new QLabel("침실:"), 4, 0);
    infoLayout->addWidget(new QLabel(QString::number(property.beds)), 4, 1);
    infoLayout->addWidget(new QLabel("욕실:"), 5, 0);
    infoLayout->addWidget(new QLabel(QString::number(property.baths)), 5, 1);
    infoLayout->addWidget(new QLabel("면적:"), 6, 0);
    infoLayout->addWidget(new QLabel(property.sqft), 6, 1);
    infoLayout->addWidget(new QLabel("신뢰도:"), 7, 0);
    infoLayout->addWidget(new QLabel(QString("%1%").arg(property.trustScore)), 7, 1);
    
    basicLayout->addWidget(infoGroup);
    
    // 설명
    QGroupBox *descGroup = new QGroupBox("상세 설명");
    QVBoxLayout *descLayout = new QVBoxLayout(descGroup);
    m_descriptionEdit = new QTextEdit();
    m_descriptionEdit->setPlainText(property.description);
    m_descriptionEdit->setReadOnly(true);
    descLayout->addWidget(m_descriptionEdit);
    basicLayout->addWidget(descGroup);
    
    tabWidget->addTab(basicTab, "기본 정보");
    
    // 편의시설 탭
    QWidget *amenitiesTab = new QWidget();
    QVBoxLayout *amenitiesLayout = new QVBoxLayout(amenitiesTab);
    
    m_amenitiesTable = new QTableWidget();
    m_amenitiesTable->setColumnCount(2);
    m_amenitiesTable->setHorizontalHeaderLabels(QStringList() << "편의시설" << "상태");
    m_amenitiesTable->horizontalHeader()->setStretchLastSection(true);
    
    // 편의시설 데이터 추가
    QStringList amenities = property.amenities;
    m_amenitiesTable->setRowCount(amenities.size());
    for (int i = 0; i < amenities.size(); ++i) {
        m_amenitiesTable->setItem(i, 0, new QTableWidgetItem(amenities[i]));
        m_amenitiesTable->setItem(i, 1, new QTableWidgetItem("✓"));
    }
    
    amenitiesLayout->addWidget(m_amenitiesTable);
    tabWidget->addTab(amenitiesTab, "편의시설");
    
    mainLayout->addWidget(tabWidget);
    
    // 버튼 영역
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_favoriteBtn = new QPushButton(property.isFavorite ? "♥ 즐겨찾기 해제" : "♡ 즐겨찾기 추가");
    m_favoriteBtn->setStyleSheet("QPushButton { padding: 8px 16px; font-weight: bold; }");
    connect(m_favoriteBtn, &QPushButton::clicked, this, &PropertyDetailsDialog::onFavoriteToggled);
    
    m_tourBtn = new QPushButton("투어 예약");
    m_tourBtn->setStyleSheet("QPushButton { padding: 8px 16px; font-weight: bold; background-color: #4299e1; color: white; border-radius: 4px; }");
    connect(m_tourBtn, &QPushButton::clicked, this, &PropertyDetailsDialog::onTourRequested);
    
    m_contactBtn = new QPushButton("문의하기");
    m_contactBtn->setStyleSheet("QPushButton { padding: 8px 16px; font-weight: bold; background-color: #48bb78; color: white; border-radius: 4px; }");
    connect(m_contactBtn, &QPushButton::clicked, this, &PropertyDetailsDialog::onContactRequested);
    
    QPushButton *closeBtn = new QPushButton("닫기");
    closeBtn->setStyleSheet("QPushButton { padding: 8px 16px; font-weight: bold; }");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    
    buttonLayout->addWidget(m_favoriteBtn);
    buttonLayout->addWidget(m_tourBtn);
    buttonLayout->addWidget(m_contactBtn);
    buttonLayout->addWidget(closeBtn);
    
    mainLayout->addLayout(buttonLayout);
}

void PropertyDetailsDialog::loadPropertyImages()
{
    // 이미지 리스트 로드 (실제 구현에서는 여러 이미지를 로드)
    if (!m_property.imageUrl.isEmpty()) {
        QListWidgetItem *item = new QListWidgetItem("메인 이미지");
        item->setData(Qt::UserRole, m_property.imageUrl);
        m_imageList->addItem(item);
    }
}

void PropertyDetailsDialog::onImageClicked(QListWidgetItem* item)
{
    QString imagePath = item->data(Qt::UserRole).toString();
    QPixmap pixmap(imagePath);
    if (!pixmap.isNull()) {
        m_mainImageLabel->setPixmap(pixmap.scaled(400, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void PropertyDetailsDialog::onFavoriteToggled()
{
    m_property.isFavorite = !m_property.isFavorite;
    m_favoriteBtn->setText(m_property.isFavorite ? "♥ 즐겨찾기 해제" : "♡ 즐겨찾기 추가");
    qDebug() << "즐겨찾기 토글:" << m_property.id << m_property.isFavorite;
}

void PropertyDetailsDialog::onTourRequested()
{
    QMessageBox::information(this, "투어 예약", QString("부동산 ID %1의 투어 예약이 요청되었습니다.").arg(m_property.id));
}

void PropertyDetailsDialog::onContactRequested()
{
    QMessageBox::information(this, "문의하기", QString("부동산 ID %1에 대한 문의가 요청되었습니다.\n연락처: 02-1234-5678").arg(m_property.id));
}

// SearchAndFilterWidget 구현
SearchAndFilterWidget::SearchAndFilterWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setMaximumHeight(400); // 전체 위젯 높이 제한 (더 늘림)
    setStyleSheet("QGroupBox { border: 1px solid #e2e8f0; border-radius: 6px; margin-top: 5px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px 0 5px; }");
}

void SearchAndFilterWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    
    // 검색 영역 (적절한 크기로 조정)
    QGroupBox *searchGroup = new QGroupBox("🔍 스마트 부동산검색");
    searchGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 13px; color: #2d3748; }");
    searchGroup->setMaximumHeight(80);
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    searchLayout->setContentsMargins(10, 8, 10, 8);
    
    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("주소, 설명으로 검색...");
    m_searchEdit->setStyleSheet("QLineEdit { padding: 8px; border: 1px solid #e2e8f0; border-radius: 4px; font-size: 13px; }");
    m_searchEdit->setMaximumHeight(35);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &SearchAndFilterWidget::applyFilters);
    
    searchLayout->addWidget(new QLabel("검색:"));
    searchLayout->addWidget(m_searchEdit);
    
    mainLayout->addWidget(searchGroup);
    
    // 필터 영역 (적절한 크기로 조정)
    QGroupBox *filterGroup = new QGroupBox("⚙️ 필터");
    filterGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 13px; color: #2d3748; }");
    filterGroup->setMaximumHeight(300);
    QGridLayout *filterLayout = new QGridLayout(filterGroup);
    filterLayout->setContentsMargins(10, 8, 10, 8);
    filterLayout->setSpacing(8);
    
    // 가격 범위 (한 줄에)
    filterLayout->addWidget(new QLabel("가격:"), 0, 0);
    m_minPriceSpin = new QSpinBox();
    m_minPriceSpin->setRange(0, 10000000);
    m_minPriceSpin->setSuffix("원");
    m_minPriceSpin->setValue(0);
    m_minPriceSpin->setStyleSheet("QSpinBox { padding: 4px; font-size: 12px; }");
    m_minPriceSpin->setMaximumHeight(30);
    connect(m_minPriceSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_minPriceSpin, 0, 1);
    
    filterLayout->addWidget(new QLabel("~"), 0, 2);
    m_maxPriceSpin = new QSpinBox();
    m_maxPriceSpin->setRange(0, 10000000);
    m_maxPriceSpin->setSuffix("원");
    m_maxPriceSpin->setValue(10000000);
    m_maxPriceSpin->setStyleSheet("QSpinBox { padding: 4px; font-size: 12px; }");
    m_maxPriceSpin->setMaximumHeight(30);
    connect(m_maxPriceSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_maxPriceSpin, 0, 3);
    
    // 침실/욕실 (한 줄에)
    filterLayout->addWidget(new QLabel("침실:"), 1, 0);
    m_minBedsSpin = new QSpinBox();
    m_minBedsSpin->setRange(0, 10);
    m_minBedsSpin->setValue(0);
    m_minBedsSpin->setStyleSheet("QSpinBox { padding: 4px; font-size: 12px; }");
    m_minBedsSpin->setMaximumHeight(30);
    connect(m_minBedsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_minBedsSpin, 1, 1);
    
    m_maxBedsSpin = new QSpinBox();
    m_maxBedsSpin->setRange(0, 10);
    m_maxBedsSpin->setValue(10);
    m_maxBedsSpin->setStyleSheet("QSpinBox { padding: 4px; font-size: 12px; }");
    m_maxBedsSpin->setMaximumHeight(30);
    connect(m_maxBedsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_maxBedsSpin, 1, 2);
    
    filterLayout->addWidget(new QLabel("욕실:"), 1, 3);
    m_minBathsSpin = new QSpinBox();
    m_minBathsSpin->setRange(0, 10);
    m_minBathsSpin->setValue(0);
    m_minBathsSpin->setStyleSheet("QSpinBox { padding: 4px; font-size: 12px; }");
    m_minBathsSpin->setMaximumHeight(30);
    connect(m_minBathsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_minBathsSpin, 1, 4);
    
    m_maxBathsSpin = new QSpinBox();
    m_maxBathsSpin->setRange(0, 10);
    m_maxBathsSpin->setValue(10);
    m_maxBathsSpin->setStyleSheet("QSpinBox { padding: 4px; font-size: 12px; }");
    m_maxBathsSpin->setMaximumHeight(30);
    connect(m_maxBathsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_maxBathsSpin, 1, 5);
    
    // 타입/상태 (한 줄에)
    filterLayout->addWidget(new QLabel("타입:"), 2, 0);
    m_typeCombo = new QComboBox();
    m_typeCombo->addItems(QStringList() << "전체" << "아파트" << "빌라" << "단독주택" << "오피스텔" << "상가");
    m_typeCombo->setStyleSheet("QComboBox { padding: 4px; font-size: 12px; }");
    m_typeCombo->setMaximumHeight(30);
    connect(m_typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_typeCombo, 2, 1);
    
    filterLayout->addWidget(new QLabel("상태:"), 2, 2);
    m_statusCombo = new QComboBox();
    m_statusCombo->addItems(QStringList() << "전체" << "매매" << "임대" << "계약완료" << "예약중");
    m_statusCombo->setStyleSheet("QComboBox { padding: 4px; font-size: 12px; }");
    m_statusCombo->setMaximumHeight(30);
    connect(m_statusCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_statusCombo, 2, 3);
    
    // 신뢰도/정렬 (한 줄에)
    filterLayout->addWidget(new QLabel("신뢰도:"), 3, 0);
    m_trustScoreSlider = new QSlider(Qt::Horizontal);
    m_trustScoreSlider->setRange(0, 100);
    m_trustScoreSlider->setValue(0);
    m_trustScoreSlider->setMaximumHeight(25);
    connect(m_trustScoreSlider, &QSlider::valueChanged, this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_trustScoreSlider, 3, 1, 1, 2);
    
    QLabel *trustLabel = new QLabel("0%");
    trustLabel->setStyleSheet("font-size: 12px;");
    connect(m_trustScoreSlider, &QSlider::valueChanged, [trustLabel](int value) {
        trustLabel->setText(QString("%1%").arg(value));
    });
    filterLayout->addWidget(trustLabel, 3, 3);
    
    filterLayout->addWidget(new QLabel("정렬:"), 3, 4);
    m_sortCombo = new QComboBox();
    m_sortCombo->addItems(QStringList() << "가격 낮은순" << "가격 높은순" << "최신순" << "신뢰도 높은순");
    m_sortCombo->setStyleSheet("QComboBox { padding: 4px; font-size: 12px; }");
    m_sortCombo->setMaximumHeight(30);
    connect(m_sortCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchAndFilterWidget::applyFilters);
    filterLayout->addWidget(m_sortCombo, 3, 5);
    
    mainLayout->addWidget(filterGroup);
    
    // 버튼 영역 (더 컴팩트하게)
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setContentsMargins(0, 5, 0, 0);
    buttonLayout->addStretch();
    
    m_resetBtn = new QPushButton("초기화");
    m_resetBtn->setStyleSheet("QPushButton { padding: 6px 16px; font-weight: bold; background-color: #e2e8f0; font-size: 12px; }");
    m_resetBtn->setMaximumHeight(30);
    connect(m_resetBtn, &QPushButton::clicked, this, &SearchAndFilterWidget::resetFilters);
    
    m_applyBtn = new QPushButton("적용");
    m_applyBtn->setStyleSheet("QPushButton { padding: 6px 16px; font-weight: bold; background-color: #4299e1; color: white; font-size: 12px; }");
    m_applyBtn->setMaximumHeight(30);
    connect(m_applyBtn, &QPushButton::clicked, this, &SearchAndFilterWidget::applyFilters);
    
    buttonLayout->addWidget(m_resetBtn);
    buttonLayout->addWidget(m_applyBtn);
    
    mainLayout->addLayout(buttonLayout);
}

SearchFilters SearchAndFilterWidget::getFilters() const
{
    SearchFilters filters;
    filters.searchTerm = m_searchEdit->text();
    filters.minPrice = m_minPriceSpin->value();
    filters.maxPrice = m_maxPriceSpin->value();
    filters.minBeds = m_minBedsSpin->value();
    filters.maxBeds = m_maxBedsSpin->value();
    filters.minBaths = m_minBathsSpin->value();
    filters.maxBaths = m_maxBathsSpin->value();
    filters.propertyType = m_typeCombo->currentText();
    filters.status = m_statusCombo->currentText();
    filters.minTrustScore = m_trustScoreSlider->value();
    filters.maxTrustScore = 100;
    
    switch (m_sortCombo->currentIndex()) {
        case 0: filters.sortBy = "price_asc"; break;
        case 1: filters.sortBy = "price_desc"; break;
        case 2: filters.sortBy = "date_desc"; break;
        case 3: filters.sortBy = "trust_desc"; break;
        default: filters.sortBy = "price_asc"; break;
    }
    
    return filters;
}

void SearchAndFilterWidget::resetFilters()
{
    m_searchEdit->clear();
    m_minPriceSpin->setValue(0);
    m_maxPriceSpin->setValue(10000000);
    m_minBedsSpin->setValue(0);
    m_maxBedsSpin->setValue(10);
    m_minBathsSpin->setValue(0);
    m_maxBathsSpin->setValue(10);
    m_typeCombo->setCurrentIndex(0);
    m_statusCombo->setCurrentIndex(0);
    m_trustScoreSlider->setValue(0);
    m_sortCombo->setCurrentIndex(0);
    
    applyFilters();
}

void SearchAndFilterWidget::applyFilters()
{
    emit filtersChanged(getFilters());
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_settings(new QSettings("PropertyCardApp", "Settings", this))
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    loadProperties();
    
    // 자동 새로고침 타이머
    m_refreshTimer = new QTimer(this);
    m_refreshTimer->setInterval(30000); // 30초마다
    connect(m_refreshTimer, &QTimer::timeout, this, &MainWindow::onAutoRefresh);
    m_refreshTimer->start();
}

void MainWindow::setupUI()
{
    m_centralWidget = new QWidget(this);
    m_mainLayout = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setSpacing(0);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);

    // 헤더 영역 (더 컴팩트하게)
    QFrame *headerFrame = new QFrame();
    headerFrame->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2); padding: 12px; color: white;");
    headerFrame->setMaximumHeight(60);
    QHBoxLayout *headerLayout = new QHBoxLayout(headerFrame);
    headerLayout->setContentsMargins(15, 8, 15, 8);
    
    QLabel *titleLabel = new QLabel("🏠 스마트 부동산 검색");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    
    QLabel *subtitleLabel = new QLabel("최신 AI 기술로 찾는 완벽한 집");
    subtitleLabel->setStyleSheet("font-size: 12px; color: rgba(255,255,255,0.8);");
    headerLayout->addWidget(subtitleLabel);
    
    m_mainLayout->addWidget(headerFrame);

    // 검색 및 필터 위젯
    m_searchWidget = new SearchAndFilterWidget();
    connect(m_searchWidget, &SearchAndFilterWidget::filtersChanged, this, &MainWindow::onFiltersChanged);
    m_mainLayout->addWidget(m_searchWidget);

    // 탭 위젯 (개선된 스타일)
    m_tabWidget = new QTabWidget();
    m_tabWidget->setStyleSheet("QTabWidget::pane { border: 1px solid #e2e8f0; background-color: white; } QTabBar::tab { padding: 12px 24px; font-weight: bold; background-color: #f7fafc; border: 1px solid #e2e8f0; font-size: 14px; } QTabBar::tab:selected { background-color: white; border-bottom: 3px solid #4299e1; color: #4299e1; } QTabBar::tab:hover { background-color: #edf2f7; }");
    
    // 목록 보기 탭
    QWidget *listTab = new QWidget();
    QVBoxLayout *listTabLayout = new QVBoxLayout(listTab);
    listTabLayout->setContentsMargins(0, 0, 0, 0);
    
    // 목록 보기 헤더
    QFrame *listHeader = new QFrame();
    listHeader->setStyleSheet("background-color: #f8fafc; border-bottom: 1px solid #e2e8f0; padding: 10px;");
    listHeader->setMaximumHeight(50);
    QHBoxLayout *listHeaderLayout = new QHBoxLayout(listHeader);
    
    QLabel *listTitle = new QLabel("🏠 부동산 목록");
    listTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    listHeaderLayout->addWidget(listTitle);
    
    QLabel *listSubtitle = new QLabel("총 0개의 부동산이 검색되었습니다");
    listSubtitle->setStyleSheet("font-size: 12px; color: #718096;");
    listHeaderLayout->addStretch();
    listHeaderLayout->addWidget(listSubtitle);
    
    listTabLayout->addWidget(listHeader);
    
    // 스크롤 영역
    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #f7fafc; }");
    
    m_cardsWidget = new QWidget();
    m_cardsWidget->setStyleSheet("background-color: #f7fafc;");
    m_cardsLayout = new QGridLayout(m_cardsWidget);
    m_cardsLayout->setSpacing(20);
    m_cardsLayout->setContentsMargins(20, 20, 20, 20);
    
    m_scrollArea->setWidget(m_cardsWidget);
    listTabLayout->addWidget(m_scrollArea);
    
    m_tabWidget->addTab(listTab, "🏠 목록 보기");
    
    // 지도 보기 탭
    QWidget *mapTab = new QWidget();
    QVBoxLayout *mapTabLayout = new QVBoxLayout(mapTab);
    mapTabLayout->setContentsMargins(0, 0, 0, 0);
    
    // 지도 보기 헤더
    QFrame *mapHeader = new QFrame();
    mapHeader->setStyleSheet("background-color: #f8fafc; border-bottom: 1px solid #e2e8f0; padding: 10px;");
    mapHeader->setMaximumHeight(50);
    QHBoxLayout *mapHeaderLayout = new QHBoxLayout(mapHeader);
    
    QLabel *mapTitle = new QLabel("🗺️ 지도 보기");
    mapTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748;");
    mapHeaderLayout->addWidget(mapTitle);
    
    QLabel *mapSubtitle = new QLabel("지도에서 부동산 위치를 확인하세요");
    mapSubtitle->setStyleSheet("font-size: 12px; color: #718096;");
    mapHeaderLayout->addStretch();
    mapHeaderLayout->addWidget(mapSubtitle);
    
    mapTabLayout->addWidget(mapHeader);
    
    // 지도 위젯
    m_mapWidget = new OpenStreetMapWidget();
    connect(m_mapWidget, &OpenStreetMapWidget::propertyClicked, this, &MainWindow::onMapPropertyClicked);
    connect(m_mapWidget, &OpenStreetMapWidget::propertyHovered, this, &MainWindow::onMapPropertyHovered);
    connect(m_mapWidget, &OpenStreetMapWidget::mapBoundsChanged, this, &MainWindow::onMapBoundsChanged);
    
    // 지도에 부동산 데이터 추가
    m_mapWidget->addProperties(m_allProperties);
    
    mapTabLayout->addWidget(m_mapWidget);
    
    m_tabWidget->addTab(mapTab, "🗺️ 지도 보기");
    
    m_mainLayout->addWidget(m_tabWidget);
    
    // 윈도우 설정 (더 큰 기본 크기)
    setCentralWidget(m_centralWidget);
    setWindowTitle("스마트 부동산 검색 - Modern Property App");
    setMinimumSize(1600, 1000);
    resize(1800, 1200);
    
    // 윈도우 배경색 설정
    m_centralWidget->setStyleSheet("background-color: #f7fafc;");
}

void MainWindow::setupMenuBar()
{
    m_menuBar = menuBar();
    
    // 파일 메뉴
    QMenu *fileMenu = m_menuBar->addMenu("파일(&F)");
    
    m_refreshAction = new QAction("새로고침(&R)", this);
    m_refreshAction->setShortcut(QKeySequence::Refresh);
    m_refreshAction->setIcon(QIcon(":/icons/refresh.png"));
    connect(m_refreshAction, &QAction::triggered, this, &MainWindow::onRefreshTriggered);
    fileMenu->addAction(m_refreshAction);
    
    fileMenu->addSeparator();
    
    m_exportAction = new QAction("내보내기(&E)", this);
    m_exportAction->setShortcut(QKeySequence("Ctrl+E"));
    connect(m_exportAction, &QAction::triggered, this, &MainWindow::onExportTriggered);
    fileMenu->addAction(m_exportAction);
    
    m_importAction = new QAction("가져오기(&I)", this);
    m_importAction->setShortcut(QKeySequence("Ctrl+I"));
    connect(m_importAction, &QAction::triggered, this, &MainWindow::onImportTriggered);
    fileMenu->addAction(m_importAction);
    
    fileMenu->addSeparator();
    
    m_exitAction = new QAction("종료(&X)", this);
    m_exitAction->setShortcut(QKeySequence::Quit);
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(m_exitAction);
    
    // 도구 메뉴
    QMenu *toolsMenu = m_menuBar->addMenu("도구(&T)");
    
    m_settingsAction = new QAction("설정(&S)", this);
    m_settingsAction->setShortcut(QKeySequence("Ctrl+,"));
    connect(m_settingsAction, &QAction::triggered, this, &MainWindow::onSettingsTriggered);
    toolsMenu->addAction(m_settingsAction);
    
    // 도움말 메뉴
    QMenu *helpMenu = m_menuBar->addMenu("도움말(&H)");
    
    m_aboutAction = new QAction("정보(&A)", this);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::onAboutTriggered);
    helpMenu->addAction(m_aboutAction);
}

void MainWindow::setupToolBar()
{
    m_toolBar = addToolBar("주요 도구");
    m_toolBar->setMovable(false);
    m_toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    
    m_toolBar->addAction(m_refreshAction);
    m_toolBar->addSeparator();
    m_toolBar->addAction(m_exportAction);
    m_toolBar->addAction(m_importAction);
    m_toolBar->addSeparator();
    m_toolBar->addAction(m_settingsAction);
}

void MainWindow::setupStatusBar()
{
    m_statusBar = statusBar();
    m_statusBar->showMessage("준비됨");
    
    QLabel *statusLabel = new QLabel("부동산 데이터 로딩 중...");
    m_statusBar->addPermanentWidget(statusLabel);
}

void MainWindow::loadProperties()
{
    DatabaseManager *dbManager = DatabaseManager::instance();
    m_allProperties = dbManager->getAllProperties();
    
    // 데이터베이스에서 데이터를 가져오지 못한 경우 폴백 데이터 사용
    if (m_allProperties.isEmpty()) {
        qDebug() << "데이터베이스에서 데이터를 가져올 수 없습니다. 폴백 데이터를 사용합니다.";
        m_allProperties = getFallbackProperties();
    }
    
    m_filteredProperties = m_allProperties;
    
    refreshPropertyCards();
    
    statusBar()->showMessage(QString("총 %1개의 부동산을 찾았습니다.").arg(m_allProperties.size()));
}

QList<Property> MainWindow::getFallbackProperties()
{
    QList<Property> fallbackProperties = {
        {1, "", "12억 5천만원", "강남구 역삼동 테헤란로 123", "최고급 아파트", 95, 3, 2, "120", "아파트", "For Sale", "2020", "150", "지하주차장", "지역난방", "중앙냉방", "강남 중심가의 프리미엄 아파트입니다. 최신 인테리어와 고급 시설을 갖추고 있습니다.", {"주차장", "엘리베이터", "보안시스템", "체육관", "수영장"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5665, 126.9780, false},
        {2, "", "9억 8천만원", "서초구 서초동 서초대로 456", "모던 빌라", 88, 4, 3, "180", "빌라", "For Sale", "2018", "200", "개별주차", "개별난방", "개별냉방", "조용한 주거지역의 모던한 빌라입니다.", {"정원", "주차장", "베란다", "보안시스템"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.4947, 127.0276, false},
        {3, "", "18억원", "송파구 잠실동 올림픽로 789", "단독주택", 92, 5, 4, "250", "단독주택", "For Sale", "2019", "300", "2대 주차", "지역난방", "중앙냉방", "잠실 중심가의 고급 단독주택입니다.", {"정원", "주차장", "지하실", "옥상", "보안시스템"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5133, 127.1028, false},
        {4, "", "6억 5천만원", "마포구 홍대입구역 와우산로 321", "오피스텔", 75, 2, 1, "80", "오피스텔", "For Rent", "2021", "100", "공용주차", "개별난방", "개별냉방", "홍대 상권의 투자용 오피스텔입니다.", {"주차장", "엘리베이터", "보안시스템", "편의점"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5563, 126.9226, false},
        {5, "", "35억원", "중구 명동 명동길 654", "상가", 85, 0, 2, "500", "상가", "For Sale", "2017", "600", "지하주차", "개별난방", "개별냉방", "명동 상권의 프리미엄 상가입니다.", {"주차장", "엘리베이터", "보안시스템", "CCTV"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5636, 126.9826, false},
        {6, "", "15억 2천만원", "용산구 이태원동 이태원로 100", "럭셔리 아파트", 90, 4, 3, "140", "아파트", "For Sale", "2021", "180", "지하주차장", "지역난방", "중앙냉방", "이태원의 럭셔리 아파트입니다.", {"주차장", "엘리베이터", "보안시스템", "헬스장", "라운지"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5347, 126.9944, false},
        {7, "", "22억원", "종로구 청계천 청계천로 200", "한옥 스타일 주택", 88, 3, 2, "200", "단독주택", "For Sale", "2016", "250", "개별주차", "개별난방", "개별냉방", "청계천 근처의 한옥 스타일 주택입니다.", {"정원", "주차장", "한옥마당", "보안시스템"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5663, 126.9780, false},
        {8, "", "8억 5천만원", "영등포구 여의도 여의대로 300", "오피스텔", 80, 3, 2, "90", "오피스텔", "For Rent", "2020", "120", "공용주차", "개별난방", "개별냉방", "여의도 금융가의 오피스텔입니다.", {"주차장", "엘리베이터", "보안시스템", "편의시설"}, {""}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5219, 126.9242, false}
    };
    
    return fallbackProperties;
}

void MainWindow::refreshPropertyCards()
{
    // 기존 카드들 제거
    qDeleteAll(m_propertyCards);
    m_propertyCards.clear();
    
    // 레이아웃 초기화
    QLayoutItem *item;
    while ((item = m_cardsLayout->takeAt(0)) != nullptr) {
        delete item;
    }
    
    if (m_filteredProperties.isEmpty()) {
        QLabel *noDataLabel = new QLabel("검색 결과가 없습니다.\n다른 조건으로 검색해보세요.");
        noDataLabel->setStyleSheet("font-size: 18px; color: #a0aec0; text-align: center; padding: 50px;");
        noDataLabel->setAlignment(Qt::AlignCenter);
        m_cardsLayout->addWidget(noDataLabel, 0, 0, 1, 3);
        return;
    }
    
    // 새로운 카드들 생성
    int row = 0, col = 0;
    const int maxCols = 3; // 한 행에 최대 3개
    
    for (const Property& property : m_filteredProperties) {
        ModernPropertyCard *card = new ModernPropertyCard(property);
        connect(card, &ModernPropertyCard::favoriteToggled, this, &MainWindow::onPropertyFavoriteToggled);
        connect(card, &ModernPropertyCard::tourRequested, this, &MainWindow::onPropertyTourRequested);
        connect(card, &ModernPropertyCard::detailsRequested, this, &MainWindow::onPropertyDetailsRequested);
        connect(card, &ModernPropertyCard::cardClicked, this, &MainWindow::onPropertyCardClicked);
        connect(card, &ModernPropertyCard::mapRequested, this, &MainWindow::onPropertyMapRequested);
        
        m_cardsLayout->addWidget(card, row, col);
        m_propertyCards.append(card);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    // 지도에 마커 업데이트
    m_mapWidget->clearProperties();
    m_mapWidget->addProperties(m_filteredProperties);
}

void MainWindow::applyFilters(const SearchFilters& filters)
{
    m_filteredProperties.clear();
    
    for (const Property& property : m_allProperties) {
        // 검색어 필터
        if (!filters.searchTerm.isEmpty()) {
            if (!property.address.contains(filters.searchTerm, Qt::CaseInsensitive) &&
                !property.details.contains(filters.searchTerm, Qt::CaseInsensitive)) {
                continue;
            }
        }
        
        // 가격 필터
        QString priceStr = property.price;
        priceStr.remove("$").remove(",").remove("원");
        double price = priceStr.toDouble();
        if (price < filters.minPrice || price > filters.maxPrice) {
            continue;
        }
        
        // 침실 수 필터
        if (property.beds < filters.minBeds || property.beds > filters.maxBeds) {
            continue;
        }
        
        // 욕실 수 필터
        if (property.baths < filters.minBaths || property.baths > filters.maxBaths) {
            continue;
        }
        
        // 타입 필터
        if (filters.propertyType != "전체" && property.propertyType != filters.propertyType) {
            continue;
        }
        
        // 상태 필터
        if (filters.status != "전체" && property.status != filters.status) {
            continue;
        }
        
        // 신뢰도 필터
        if (property.trustScore < filters.minTrustScore) {
            continue;
        }
        
        m_filteredProperties.append(property);
    }
    
    // 정렬
    if (filters.sortBy == "price_asc") {
        std::sort(m_filteredProperties.begin(), m_filteredProperties.end(), [](const Property& a, const Property& b) {
            QString priceA = a.price; priceA.remove("$").remove(",").remove("원");
            QString priceB = b.price; priceB.remove("$").remove(",").remove("원");
            return priceA.toDouble() < priceB.toDouble();
        });
    } else if (filters.sortBy == "price_desc") {
        std::sort(m_filteredProperties.begin(), m_filteredProperties.end(), [](const Property& a, const Property& b) {
            QString priceA = a.price; priceA.remove("$").remove(",").remove("원");
            QString priceB = b.price; priceB.remove("$").remove(",").remove("원");
            return priceA.toDouble() > priceB.toDouble();
        });
    } else if (filters.sortBy == "trust_desc") {
        std::sort(m_filteredProperties.begin(), m_filteredProperties.end(), [](const Property& a, const Property& b) {
            return a.trustScore > b.trustScore;
        });
    }
    
    refreshPropertyCards();
    statusBar()->showMessage(QString("검색 결과: %1개").arg(m_filteredProperties.size()));
}

void MainWindow::showPropertyDetails(int propertyId)
{
    DatabaseManager *dbManager = DatabaseManager::instance();
    Property property = dbManager->getPropertyById(propertyId);
    
    if (property.id != -1) {
        PropertyDetailsDialog dialog(property, this);
        dialog.exec();
    }
}

void MainWindow::exportToCSV()
{
    QString filename = QFileDialog::getSaveFileName(this, "CSV 파일로 내보내기", "properties.csv", "CSV Files (*.csv)");
    if (!filename.isEmpty()) {
        DatabaseManager *dbManager = DatabaseManager::instance();
        if (dbManager->exportToCSV(filename)) {
            QMessageBox::information(this, "내보내기 완료", "데이터가 성공적으로 내보내졌습니다.");
        } else {
            QMessageBox::warning(this, "내보내기 실패", "데이터 내보내기에 실패했습니다.");
        }
    }
}

void MainWindow::importFromCSV()
{
    QString filename = QFileDialog::getOpenFileName(this, "CSV 파일에서 가져오기", "", "CSV Files (*.csv)");
    if (!filename.isEmpty()) {
        DatabaseManager *dbManager = DatabaseManager::instance();
        if (dbManager->importFromCSV(filename)) {
            QMessageBox::information(this, "가져오기 완료", "데이터가 성공적으로 가져와졌습니다.");
            loadProperties();
        } else {
            QMessageBox::warning(this, "가져오기 실패", "데이터 가져오기에 실패했습니다.");
        }
    }
}

void MainWindow::showSettings()
{
    QMessageBox::information(this, "설정", "설정 기능은 추후 구현될 예정입니다.");
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, "정보", 
        "스마트 부동산 검색 v2.0\n\n"
        "최신 AI 기술을 활용한 부동산 검색 애플리케이션입니다.\n"
        "고급 필터링, 상세 정보 보기, 즐겨찾기 등의 기능을 제공합니다.\n\n"
        "개발: AI Assistant\n"
        "버전: 2.0.0");
}

// 슬롯 구현
void MainWindow::onFiltersChanged(const SearchFilters& filters)
{
    applyFilters(filters);
}

void MainWindow::onPropertyFavoriteToggled(int propertyId, bool isFavorite)
{
    DatabaseManager *dbManager = DatabaseManager::instance();
    if (isFavorite) {
        dbManager->addToFavorites(propertyId);
    } else {
        dbManager->removeFromFavorites(propertyId);
    }
    statusBar()->showMessage(QString("부동산 ID %1이 즐겨찾기에 %2되었습니다.").arg(propertyId).arg(isFavorite ? "추가" : "제거"));
}

void MainWindow::onPropertyTourRequested(int propertyId)
{
    QMessageBox::information(this, "투어 예약", 
        QString("부동산 ID %1의 투어 예약이 요청되었습니다.\n\n연락처: 02-1234-5678\n이메일: tour@property.com").arg(propertyId));
}

void MainWindow::onPropertyDetailsRequested(int propertyId)
{
    showPropertyDetails(propertyId);
}

void MainWindow::onPropertyCardClicked(int propertyId)
{
    // 지도 탭으로 전환
    m_tabWidget->setCurrentIndex(1);
    
    // 해당 부동산을 지도에서 표시
    DatabaseManager *dbManager = DatabaseManager::instance();
    Property property = dbManager->getPropertyById(propertyId);
    if (property.id != -1) {
        m_mapWidget->showProperty(propertyId);
        m_mapWidget->setCenter(property.latitude, property.longitude);
        m_mapWidget->setZoom(16);
    }
}

void MainWindow::onPropertyMapRequested(int propertyId)
{
    // 지도 탭으로 전환
    m_tabWidget->setCurrentIndex(1);
    
    // 해당 부동산을 지도에서 표시
    DatabaseManager *dbManager = DatabaseManager::instance();
    Property property = dbManager->getPropertyById(propertyId);
    if (property.id != -1) {
        m_mapWidget->showProperty(propertyId);
        m_mapWidget->setCenter(property.latitude, property.longitude);
        m_mapWidget->setZoom(16);
    }
}

void MainWindow::onRefreshTriggered()
{
    loadProperties();
    statusBar()->showMessage("데이터가 새로고침되었습니다.");
}

void MainWindow::onExportTriggered()
{
    exportToCSV();
}

void MainWindow::onImportTriggered()
{
    importFromCSV();
}

void MainWindow::onSettingsTriggered()
{
    showSettings();
}

void MainWindow::onAboutTriggered()
{
    showAbout();
}

void MainWindow::onMapPropertyClicked(int propertyId)
{
    showPropertyDetails(propertyId);
}

void MainWindow::onMapPropertyHovered(int propertyId)
{
    // 마우스 호버 시 상태바에 정보 표시
    DatabaseManager *dbManager = DatabaseManager::instance();
    Property property = dbManager->getPropertyById(propertyId);
    if (property.id != -1) {
        statusBar()->showMessage(QString("부동산: %1 - %2").arg(property.address).arg(property.price));
    }
}

void MainWindow::onMapBoundsChanged(double north, double south, double east, double west)
{
    // 지도 경계가 변경될 때 해당 영역의 부동산만 표시
    QList<Property> propertiesInBounds = m_mapWidget->getPropertiesInBounds(north, south, east, west);
    statusBar()->showMessage(QString("현재 지도 영역에 %1개의 부동산이 있습니다.").arg(propertiesInBounds.size()));
}

void MainWindow::onAutoRefresh()
{
    // 자동 새로고침 (백그라운드에서)
    DatabaseManager *dbManager = DatabaseManager::instance();
    QList<Property> newProperties = dbManager->getAllProperties();
    if (newProperties.size() != m_allProperties.size()) {
        loadProperties();
        statusBar()->showMessage("새로운 데이터가 발견되어 자동으로 새로고침되었습니다.");
    }
}

