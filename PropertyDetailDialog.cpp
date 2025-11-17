#include "PropertyDetailDialog.h"
#include <QApplication>
#include <QScrollArea>
#include <QMessageBox>

PropertyDetailDialog::PropertyDetailDialog(const Property& property, QWidget *parent)
    : QDialog(parent), m_property(property)
{
    setWindowTitle("부동산 상세정보");
    setModal(true);
    setMinimumSize(800, 600);
    setMaximumSize(1000, 800);
    
    setupUI();
    setupPropertyInfo();
    setupAmenities();
    setupLocationInfo();
}

void PropertyDetailDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 스크롤 영역
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    QWidget *scrollWidget = new QWidget();
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollWidget);
    
    // 이미지 영역
    m_imageLabel = new QLabel();
    m_imageLabel->setFixedHeight(200);
    m_imageLabel->setStyleSheet("QLabel { border: 1px solid #e2e8f0; border-radius: 8px; background-color: #f7fafc; }");
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setText("이미지 없음");
    scrollLayout->addWidget(m_imageLabel);
    
    // 제목과 가격
    QFrame *titleFrame = new QFrame();
    titleFrame->setStyleSheet("QFrame { background-color: #f7fafc; border-radius: 8px; padding: 15px; }");
    QVBoxLayout *titleLayout = new QVBoxLayout(titleFrame);
    
    m_titleLabel = new QLabel();
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748; margin-bottom: 10px;");
    titleLayout->addWidget(m_titleLabel);
    
    m_priceLabel = new QLabel();
    m_priceLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #e53e3e; margin-bottom: 5px;");
    titleLayout->addWidget(m_priceLabel);
    
    m_addressLabel = new QLabel();
    m_addressLabel->setStyleSheet("font-size: 16px; color: #4a5568;");
    titleLayout->addWidget(m_addressLabel);
    
    scrollLayout->addWidget(titleFrame);
    
    // 설명
    QGroupBox *descGroup = new QGroupBox("상세 설명");
    descGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #2d3748; }");
    QVBoxLayout *descLayout = new QVBoxLayout(descGroup);
    
    m_descriptionEdit = new QTextEdit();
    m_descriptionEdit->setReadOnly(true);
    m_descriptionEdit->setStyleSheet("QTextEdit { border: 1px solid #e2e8f0; border-radius: 6px; padding: 10px; font-size: 14px; }");
    descLayout->addWidget(m_descriptionEdit);
    
    scrollLayout->addWidget(descGroup);
    
    // 기본 정보
    m_basicInfoGroup = new QGroupBox("기본 정보");
    m_basicInfoGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #2d3748; }");
    scrollLayout->addWidget(m_basicInfoGroup);
    
    // 편의시설
    m_amenitiesGroup = new QGroupBox("편의시설");
    m_amenitiesGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #2d3748; }");
    scrollLayout->addWidget(m_amenitiesGroup);
    
    // 위치 정보
    m_locationGroup = new QGroupBox("위치 정보");
    m_locationGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #2d3748; }");
    scrollLayout->addWidget(m_locationGroup);
    
    scrollArea->setWidget(scrollWidget);
    mainLayout->addWidget(scrollArea);
    
    // 버튼들
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_favoriteButton = new QPushButton("♡ 즐겨찾기");
    m_favoriteButton->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #c53030; }");
    m_favoriteButton->setFixedHeight(40);
    connect(m_favoriteButton, &QPushButton::clicked, [this]() {
        QMessageBox::information(this, "즐겨찾기", "즐겨찾기에 추가되었습니다!");
    });
    buttonLayout->addWidget(m_favoriteButton);
    
    m_mapButton = new QPushButton("🗺️ 지도보기");
    m_mapButton->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #3182ce; }");
    m_mapButton->setFixedHeight(40);
    connect(m_mapButton, &QPushButton::clicked, [this]() {
        QMessageBox::information(this, "지도보기", "지도에서 위치를 확인하세요!");
    });
    buttonLayout->addWidget(m_mapButton);
    
    m_closeButton = new QPushButton("닫기");
    m_closeButton->setStyleSheet("QPushButton { background-color: #e2e8f0; color: #4a5568; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #cbd5e0; }");
    m_closeButton->setFixedHeight(40);
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::accept);
    buttonLayout->addWidget(m_closeButton);
    
    mainLayout->addLayout(buttonLayout);
}

void PropertyDetailDialog::setupPropertyInfo()
{
    m_titleLabel->setText(m_property.address);
    m_priceLabel->setText(QString("₩%1").arg(m_property.price));
    m_addressLabel->setText(m_property.address);
    
    QString description = QString("이 부동산은 %1에 위치한 %2입니다.\n\n")
                        .arg(m_property.address)
                        .arg(m_property.propertyType);
    
    if (m_property.beds > 0) {
        description += QString("침실 %1개, ").arg(m_property.beds);
    }
    if (m_property.baths > 0) {
        description += QString("욕실 %1개, ").arg(m_property.baths);
    }
    description += QString("면적 %1의 ").arg(m_property.sqft);
    description += QString("신뢰도 %1%의 우수한 부동산입니다.").arg(m_property.trustScore);
    
    m_descriptionEdit->setText(description);
}

void PropertyDetailDialog::setupAmenities()
{
    QGridLayout *amenitiesLayout = new QGridLayout(m_amenitiesGroup);
    
    QStringList amenities = {
        "주차장", "엘리베이터", "관리사무소", "CCTV",
        "보안시스템", "공용라운지", "피트니스", "수영장",
        "놀이터", "편의점", "세탁실", "옥상정원"
    };
    
    int row = 0, col = 0;
    for (const QString &amenity : amenities) {
        QLabel *amenityLabel = new QLabel(QString("✓ %1").arg(amenity));
        amenityLabel->setStyleSheet("font-size: 14px; color: #4a5568; padding: 5px;");
        amenitiesLayout->addWidget(amenityLabel, row, col);
        
        col++;
        if (col >= 3) {
            col = 0;
            row++;
        }
    }
}

void PropertyDetailDialog::setupLocationInfo()
{
    QGridLayout *locationLayout = new QGridLayout(m_locationGroup);
    
    // 기본 위치 정보
    QLabel *addressLabel = new QLabel("주소:");
    addressLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #2d3748;");
    locationLayout->addWidget(addressLabel, 0, 0);
    
    QLabel *addressValue = new QLabel(m_property.address);
    addressValue->setStyleSheet("font-size: 14px; color: #4a5568;");
    locationLayout->addWidget(addressValue, 0, 1);
    
    // 좌표 정보
    QLabel *coordLabel = new QLabel("좌표:");
    coordLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #2d3748;");
    locationLayout->addWidget(coordLabel, 1, 0);
    
    QLabel *coordValue = new QLabel(QString("위도: %1, 경도: %2")
                                   .arg(m_property.latitude, 0, 'f', 6)
                                   .arg(m_property.longitude, 0, 'f', 6));
    coordValue->setStyleSheet("font-size: 14px; color: #4a5568;");
    locationLayout->addWidget(coordValue, 1, 1);
    
    // 주변 시설
    QLabel *nearbyLabel = new QLabel("주변 시설:");
    nearbyLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #2d3748;");
    locationLayout->addWidget(nearbyLabel, 2, 0);
    
    QLabel *nearbyValue = new QLabel("지하철역 5분, 학교 10분, 병원 15분, 쇼핑센터 20분");
    nearbyValue->setStyleSheet("font-size: 14px; color: #4a5568;");
    locationLayout->addWidget(nearbyValue, 2, 1);
}
