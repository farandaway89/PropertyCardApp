#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QSlider>
#include <QGroupBox>
#include <QStackedWidget>
#include <QWebEngineView>
#include <QMessageBox>
#include <QHeaderView>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

struct Property {
    int id;
    QString address;
    QString price;
    QString propertyType;
    int beds;
    int baths;
    QString sqft;
    int trustScore;
    double latitude;
    double longitude;
};

class SimpleApp : public QWidget
{
    Q_OBJECT

public:
    SimpleApp(QWidget *parent = nullptr);

private slots:
    void onMapClicked();
    void onPropertyClicked();
    void onRefreshClicked();

private:
    void setupUI();
    QList<Property> loadPropertiesFromDatabase();
    void loadProperties();
    void showPropertyOnMap(int propertyIndex);
    bool connectToDatabase();
    
    QStackedWidget *m_stackedWidget;
    QTableWidget *m_propertyTable;
    QWebEngineView *m_webView;
    QPushButton *m_refreshButton;
    QSqlDatabase m_db;
    bool m_dbConnected;
    QList<Property> m_properties;
};

SimpleApp::SimpleApp(QWidget *parent) : QWidget(parent), m_dbConnected(false)
{
    setupUI();
    connectToDatabase();
    loadProperties();
}

void SimpleApp::setupUI()
{
    setWindowTitle("🏠 스마트 부동산 검색 - 간단 버전");
    setMinimumSize(1200, 800);
    resize(1400, 900);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // 상단 네비게이션
    QFrame *navBar = new QFrame();
    navBar->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2); padding: 15px;");
    QHBoxLayout *navLayout = new QHBoxLayout(navBar);

    QLabel *titleLabel = new QLabel("🏠 스마트 부동산 검색");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    navLayout->addWidget(titleLabel);

    navLayout->addStretch();

    QLabel *subtitleLabel = new QLabel("한국 & 미국 부동산 통합 검색");
    subtitleLabel->setStyleSheet("font-size: 16px; color: white;");
    navLayout->addWidget(subtitleLabel);

    mainLayout->addWidget(navBar);

    // 메인 컨텐츠
    m_stackedWidget = new QStackedWidget();
    
    // 검색 탭
    QWidget *searchTab = new QWidget();
    QHBoxLayout *searchLayout = new QHBoxLayout(searchTab);
    searchLayout->setContentsMargins(20, 20, 20, 20);
    searchLayout->setSpacing(20);

    // 왼쪽 필터 패널
    QFrame *filterPanel = new QFrame();
    filterPanel->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    filterPanel->setFixedWidth(300);
    QVBoxLayout *filterLayout = new QVBoxLayout(filterPanel);

    QLabel *searchTitle = new QLabel("🔍 검색");
    searchTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748; margin-bottom: 15px;");
    filterLayout->addWidget(searchTitle);

    QLineEdit *searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("주소, 지역명으로 검색...");
    searchEdit->setStyleSheet("QLineEdit { padding: 12px; border: 2px solid #e2e8f0; border-radius: 8px; font-size: 14px; }");
    searchEdit->setFixedHeight(45);
    filterLayout->addWidget(searchEdit);

    QPushButton *searchBtn = new QPushButton("검색하기");
    searchBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #3182ce; }");
    searchBtn->setFixedHeight(45);
    filterLayout->addWidget(searchBtn);

    m_refreshButton = new QPushButton("🔄 새로고침");
    m_refreshButton->setStyleSheet("QPushButton { background-color: #9f7aea; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #805ad5; }");
    m_refreshButton->setFixedHeight(45);
    connect(m_refreshButton, &QPushButton::clicked, this, &SimpleApp::onRefreshClicked);
    filterLayout->addWidget(m_refreshButton);

    filterLayout->addSpacing(20);

    QLabel *priceTitle = new QLabel("💰 가격 범위");
    priceTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #2d3748; margin-bottom: 10px;");
    filterLayout->addWidget(priceTitle);

    QHBoxLayout *priceLayout = new QHBoxLayout();
    QSpinBox *minPriceSpin = new QSpinBox();
    minPriceSpin->setRange(0, 100000);
    minPriceSpin->setSuffix("만원");
    minPriceSpin->setValue(0);
    minPriceSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    minPriceSpin->setFixedHeight(35);
    priceLayout->addWidget(minPriceSpin);

    QLabel *priceLabel = new QLabel("~");
    priceLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #4a5568;");
    priceLayout->addWidget(priceLabel);

    QSpinBox *maxPriceSpin = new QSpinBox();
    maxPriceSpin->setRange(0, 100000);
    maxPriceSpin->setSuffix("만원");
    maxPriceSpin->setValue(100000);
    maxPriceSpin->setStyleSheet("QSpinBox { padding: 8px; font-size: 12px; border: 1px solid #e2e8f0; border-radius: 6px; }");
    maxPriceSpin->setFixedHeight(35);
    priceLayout->addWidget(maxPriceSpin);

    filterLayout->addLayout(priceLayout);
    filterLayout->addStretch();

    searchLayout->addWidget(filterPanel);

    // 오른쪽 결과 패널
    QFrame *resultPanel = new QFrame();
    resultPanel->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px; border: 1px solid #e2e8f0;");
    QVBoxLayout *resultLayout = new QVBoxLayout(resultPanel);

    QLabel *resultTitle = new QLabel("📋 부동산 목록");
    resultTitle->setStyleSheet("font-size: 18px; font-weight: bold; color: #2d3748; margin-bottom: 15px;");
    resultLayout->addWidget(resultTitle);

    m_propertyTable = new QTableWidget();
    m_propertyTable->setColumnCount(6);
    QStringList headers;
    headers << "이미지" << "주소" << "가격" << "타입" << "상세정보" << "액션";
    m_propertyTable->setHorizontalHeaderLabels(headers);
    m_propertyTable->setStyleSheet("QTableWidget { border: 1px solid #e2e8f0; border-radius: 8px; } QHeaderView::section { background-color: #f7fafc; padding: 10px; border: none; font-weight: bold; }");
    m_propertyTable->horizontalHeader()->setStretchLastSection(true);
    m_propertyTable->setAlternatingRowColors(true);
    m_propertyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_propertyTable->verticalHeader()->setDefaultSectionSize(60);

    resultLayout->addWidget(m_propertyTable);

    searchLayout->addWidget(resultPanel);
    m_stackedWidget->addWidget(searchTab);

    // 지도 탭
    QWidget *mapTab = new QWidget();
    QVBoxLayout *mapLayout = new QVBoxLayout(mapTab);
    mapLayout->setContentsMargins(0, 0, 0, 0);

    QFrame *mapHeader = new QFrame();
    mapHeader->setStyleSheet("background-color: white; padding: 20px; border-bottom: 1px solid #e2e8f0;");
    mapHeader->setFixedHeight(80);
    QHBoxLayout *headerLayout = new QHBoxLayout(mapHeader);

    QLabel *mapTitleLabel = new QLabel("🗺️ 부동산 지도");
    mapTitleLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #2d3748; margin-right: 15px;");
    mapTitleLabel->setMinimumWidth(150);
    headerLayout->addWidget(mapTitleLabel);

    headerLayout->addStretch();

    QLabel *mapSubtitleLabel = new QLabel("지도에서 부동산 위치를 확인하세요");
    mapSubtitleLabel->setStyleSheet("font-size: 12px; color: #718096;");
    headerLayout->addWidget(mapSubtitleLabel);

    mapLayout->addWidget(mapHeader);

    m_webView = new QWebEngineView();
    m_webView->setMinimumSize(800, 600);
    mapLayout->addWidget(m_webView);

    m_stackedWidget->addWidget(mapTab);

    mainLayout->addWidget(m_stackedWidget);

    // 하단 네비게이션
    QFrame *bottomNav = new QFrame();
    bottomNav->setStyleSheet("background-color: #f7fafc; padding: 15px; border-top: 1px solid #e2e8f0;");
    QHBoxLayout *bottomLayout = new QHBoxLayout(bottomNav);

    QPushButton *searchNavBtn = new QPushButton("🔍 검색");
    searchNavBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #3182ce; }");
    searchNavBtn->setFixedHeight(40);
    connect(searchNavBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(0); });
    bottomLayout->addWidget(searchNavBtn);

    QPushButton *mapNavBtn = new QPushButton("🗺️ 지도");
    mapNavBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; padding: 10px 20px; font-size: 14px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #dd6b20; }");
    mapNavBtn->setFixedHeight(40);
    connect(mapNavBtn, &QPushButton::clicked, [this]() { m_stackedWidget->setCurrentIndex(1); });
    bottomLayout->addWidget(mapNavBtn);

    bottomLayout->addStretch();

    mainLayout->addWidget(bottomNav);
}

void SimpleApp::loadProperties()
{
    // 데이터베이스에서 부동산 데이터 로드
    m_properties = loadPropertiesFromDatabase();
    
    // 데이터베이스에서 로드 실패 시 샘플 데이터 사용
    if (m_properties.isEmpty()) {
        qDebug() << "Using sample data as fallback";
        // 한국 부동산 데이터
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

        // 미국 부동산 데이터
        Property u1, u2, u3, u4, u5;
        u1.id = 11; u1.address = "123 Main St, New York, NY 10001"; u1.price = "$1,250,000"; u1.propertyType = "Condo"; u1.beds = 2; u1.baths = 2; u1.sqft = "1,200 sqft"; u1.trustScore = 88; u1.latitude = 40.7589; u1.longitude = -73.9851;
        u2.id = 12; u2.address = "456 Oak Ave, Los Angeles, CA 90210"; u2.price = "$2,100,000"; u2.propertyType = "House"; u2.beds = 4; u2.baths = 3; u2.sqft = "2,500 sqft"; u2.trustScore = 92; u2.latitude = 34.0736; u2.longitude = -118.4004;
        u3.id = 13; u3.address = "789 Pine St, San Francisco, CA 94102"; u3.price = "$3,500,000"; u3.propertyType = "Townhouse"; u3.beds = 3; u3.baths = 2; u3.sqft = "1,800 sqft"; u3.trustScore = 95; u3.latitude = 37.7749; u3.longitude = -122.4194;
        u4.id = 14; u4.address = "321 Elm St, Chicago, IL 60601"; u4.price = "$850,000"; u4.propertyType = "Apartment"; u4.beds = 2; u4.baths = 1; u4.sqft = "1,000 sqft"; u4.trustScore = 82; u4.latitude = 41.8781; u4.longitude = -87.6298;
        u5.id = 15; u5.address = "654 Maple Dr, Miami, FL 33101"; u5.price = "$1,800,000"; u5.propertyType = "Penthouse"; u5.beds = 3; u5.baths = 3; u5.sqft = "2,200 sqft"; u5.trustScore = 90; u5.latitude = 25.7617; u5.longitude = -80.1918;

        m_properties << k1 << k2 << k3 << k4 << k5 << k6 << k7 << k8 << k9 << k10;
        m_properties << u1 << u2 << u3 << u4 << u5;
    }

    qDebug() << "총" << m_properties.size() << "개의 부동산 데이터를 로드했습니다.";

    // 테이블 행 수 설정
    m_propertyTable->setRowCount(m_properties.size());

    for (int i = 0; i < m_properties.size(); ++i) {
        const Property& property = m_properties[i];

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
        actionLayout->setContentsMargins(3, 3, 3, 3);
        actionLayout->setSpacing(3);

        QPushButton *detailBtn = new QPushButton("상세");
        detailBtn->setStyleSheet("QPushButton { background-color: #4299e1; color: white; border: none; padding: 3px 8px; font-size: 10px; font-weight: bold; border-radius: 3px; } QPushButton:hover { background-color: #3182ce; }");
        detailBtn->setFixedSize(40, 22);
        connect(detailBtn, &QPushButton::clicked, this, &SimpleApp::onPropertyClicked);
        actionLayout->addWidget(detailBtn);

        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #ed8936; color: white; border: none; padding: 3px 8px; font-size: 10px; font-weight: bold; border-radius: 3px; } QPushButton:hover { background-color: #dd6b20; }");
        mapBtn->setFixedSize(40, 22);
        connect(mapBtn, &QPushButton::clicked, this, &SimpleApp::onMapClicked);
        actionLayout->addWidget(mapBtn);

        QPushButton *favBtn = new QPushButton("♡");
        favBtn->setStyleSheet("QPushButton { background-color: #e53e3e; color: white; border: none; padding: 3px 8px; font-size: 10px; font-weight: bold; border-radius: 3px; } QPushButton:hover { background-color: #c53030; }");
        favBtn->setFixedSize(30, 22);
        actionLayout->addWidget(favBtn);

        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }

    m_propertyTable->resizeColumnsToContents();
}

void SimpleApp::onMapClicked()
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

    // 지도 탭으로 전환
    m_stackedWidget->setCurrentIndex(1);
    
    // 해당 부동산 위치 표시
    showPropertyOnMap(row);
}

void SimpleApp::onPropertyClicked()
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

    const Property& property = m_properties[row];
    QMessageBox::information(this, "상세보기", 
        QString("주소: %1\n가격: %2\n타입: %3\n침실: %4개\n욕실: %5개\n면적: %6\n신뢰도: %7%")
        .arg(property.address)
        .arg(property.price)
        .arg(property.propertyType)
        .arg(property.beds)
        .arg(property.baths)
        .arg(property.sqft)
        .arg(property.trustScore));
}

void SimpleApp::showPropertyOnMap(int propertyIndex)
{
    if (propertyIndex >= 0 && propertyIndex < m_properties.size()) {
        const Property& property = m_properties[propertyIndex];
        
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
            border: 1px solid #e2e8f0;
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
        )").arg(property.latitude).arg(property.longitude).arg(property.address).arg(property.price).arg(property.propertyType);
        
        m_webView->setHtml(mapHTML);
    }
}

bool SimpleApp::connectToDatabase()
{
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qDebug() << "MySQL driver not available";
        return false;
    }

    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName("localhost");
    m_db.setDatabaseName("property_db");
    m_db.setUserName("root");
    m_db.setPassword("1234");

    if (!m_db.open()) {
        qDebug() << "Database connection failed:" << m_db.lastError().text();
        return false;
    }

    m_dbConnected = true;
    qDebug() << "Database connected successfully";
    return true;
}

QList<Property> SimpleApp::loadPropertiesFromDatabase()
{
    QList<Property> properties;
    
    if (!m_dbConnected) {
        qDebug() << "Database not connected, using sample data";
        return properties;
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
        prop.latitude = query.value("latitude").toDouble();
        prop.longitude = query.value("longitude").toDouble();
        prop.beds = query.value("bedrooms").toInt();
        prop.baths = query.value("bathrooms").toInt();
        prop.sqft = QString::number(query.value("area").toDouble()) + "㎡";
        prop.trustScore = query.value("trust_score").toInt();
        
        properties.append(prop);
    }
    
    qDebug() << "Loaded" << properties.size() << "properties from database";
    return properties;
}

void SimpleApp::onRefreshClicked()
{
    qDebug() << "Refreshing property list from database...";
    
    // 데이터베이스에서 최신 데이터 로드
    QList<Property> properties = loadPropertiesFromDatabase();
    
    if (properties.isEmpty()) {
        QMessageBox::warning(this, "새로고침", "데이터베이스에서 부동산 데이터를 로드할 수 없습니다.");
        return;
    }
    
    m_properties = properties;
    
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
        m_propertyTable->setItem(i, 1, addressItem);
        
        // 가격
        QTableWidgetItem *priceItem = new QTableWidgetItem(property.price);
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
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
        actionLayout->setContentsMargins(5, 2, 5, 2);
        actionLayout->setSpacing(5);
        
        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #48bb78; color: white; border: none; padding: 5px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #38a169; }");
        connect(mapBtn, &QPushButton::clicked, [this, i]() { showPropertyOnMap(i); });
        actionLayout->addWidget(mapBtn);
        
        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }
    
    m_propertyTable->resizeColumnsToContents();
    
    QMessageBox::information(this, "새로고침", QString("부동산 목록이 새로고침되었습니다. (총 %1개)").arg(properties.size()));
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    SimpleApp window;
    window.show();
    
    return app.exec();
}

#include "simple_app.moc"