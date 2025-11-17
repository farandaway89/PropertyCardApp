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

class DatabaseApp : public QWidget
{
    Q_OBJECT

public:
    DatabaseApp(QWidget *parent = nullptr);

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

DatabaseApp::DatabaseApp(QWidget *parent) : QWidget(parent), m_dbConnected(false)
{
    setupUI();
    connectToDatabase();
    loadProperties();
}

void DatabaseApp::setupUI()
{
    setWindowTitle("🏠 스마트 부동산 검색 - 데이터베이스 연동 버전");
    setMinimumSize(1200, 800);
    resize(1400, 900);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // 상단 네비게이션
    QFrame *navBar = new QFrame();
    navBar->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #667eea, stop:1 #764ba2); padding: 15px;");
    QHBoxLayout *navLayout = new QHBoxLayout(navBar);

    QLabel *titleLabel = new QLabel("🏠 스마트 부동산 검색 - DB 연동");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    navLayout->addWidget(titleLabel);

    navLayout->addStretch();

    QLabel *subtitleLabel = new QLabel("데이터베이스 연동 + 새로고침 기능");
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
    filterPanel->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px;");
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

    // 새로고침 버튼 추가
    m_refreshButton = new QPushButton("🔄 새로고침");
    m_refreshButton->setStyleSheet("QPushButton { background-color: #9f7aea; color: white; border: none; padding: 12px; font-size: 14px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #805ad5; }");
    m_refreshButton->setFixedHeight(45);
    connect(m_refreshButton, &QPushButton::clicked, this, &DatabaseApp::onRefreshClicked);
    filterLayout->addWidget(m_refreshButton);

    filterLayout->addSpacing(20);

    // 부동산 목록 테이블
    QLabel *listTitle = new QLabel("📋 부동산 목록");
    listTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748; margin-bottom: 15px;");
    filterLayout->addWidget(listTitle);

    m_propertyTable = new QTableWidget();
    m_propertyTable->setColumnCount(6);
    QStringList headers = {"이미지", "주소", "가격", "타입", "상세", "액션"};
    m_propertyTable->setHorizontalHeaderLabels(headers);
    m_propertyTable->setStyleSheet("QTableWidget { border: 1px solid #e2e8f0; border-radius: 8px; background-color: white; } QHeaderView::section { background-color: #f7fafc; padding: 10px; border: none; font-weight: bold; }");
    m_propertyTable->setAlternatingRowColors(true);
    m_propertyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_propertyTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_propertyTable->horizontalHeader()->setStretchLastSection(true);
    m_propertyTable->verticalHeader()->setVisible(false);
    m_propertyTable->setShowGrid(false);
    m_propertyTable->setMinimumHeight(400);
    
    filterLayout->addWidget(m_propertyTable);
    filterLayout->addStretch();

    searchLayout->addWidget(filterPanel);

    // 오른쪽 지도 패널
    QFrame *mapPanel = new QFrame();
    mapPanel->setStyleSheet("background-color: white; border-radius: 12px; padding: 20px;");
    QVBoxLayout *mapLayout = new QVBoxLayout(mapPanel);

    QLabel *mapTitle = new QLabel("🗺️ 지도");
    mapTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #2d3748; margin-bottom: 15px;");
    mapLayout->addWidget(mapTitle);

    m_webView = new QWebEngineView();
    m_webView->setMinimumHeight(500);
    m_webView->setHtml(R"(
    <!DOCTYPE html>
    <html>
    <head>
        <meta charset="utf-8">
        <title>부동산 지도</title>
        <link rel="stylesheet" href="https://unpkg.com/leaflet@1.7.1/dist/leaflet.css" />
        <script src="https://unpkg.com/leaflet@1.7.1/dist/leaflet.js"></script>
        <style>
            body { margin: 0; padding: 0; }
            #map { height: 100%; width: 100%; }
        </style>
    </head>
    <body>
        <div id="map"></div>
        <script>
            var map = L.map('map').setView([37.5665, 126.9780], 10);
            L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
                attribution: '© OpenStreetMap contributors'
            }).addTo(map);
        </script>
    </body>
    </html>
    )");
    mapLayout->addWidget(m_webView);

    searchLayout->addWidget(mapPanel);

    m_stackedWidget->addWidget(searchTab);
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

    bottomLayout->addStretch();

    QLabel *statusLabel = new QLabel("데이터베이스 연동 버전");
    statusLabel->setStyleSheet("color: #718096; font-size: 12px;");
    bottomLayout->addWidget(statusLabel);

    mainLayout->addWidget(bottomNav);
}


bool DatabaseApp::connectToDatabase()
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

QList<Property> DatabaseApp::loadPropertiesFromDatabase()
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

void DatabaseApp::loadProperties()
{
    // 데이터베이스에서 부동산 데이터 로드
    m_properties = loadPropertiesFromDatabase();
    
    // 데이터베이스에서 로드 실패 시 샘플 데이터 사용
    if (m_properties.isEmpty()) {
        qDebug() << "Using sample data as fallback";
        // 샘플 데이터 추가
        Property k1;
        k1.id = 1; k1.address = "강남구 역삼동 테헤란로 123"; k1.price = "15억 5천만원"; k1.propertyType = "아파트"; k1.beds = 3; k1.baths = 2; k1.sqft = "120㎡"; k1.trustScore = 85; k1.latitude = 37.5665; k1.longitude = 126.9780;
        m_properties << k1;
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
        actionLayout->setContentsMargins(5, 2, 5, 2);
        actionLayout->setSpacing(5);

        QPushButton *mapBtn = new QPushButton("지도");
        mapBtn->setStyleSheet("QPushButton { background-color: #48bb78; color: white; border: none; padding: 5px 12px; font-size: 11px; font-weight: bold; border-radius: 4px; } QPushButton:hover { background-color: #38a169; }");
        connect(mapBtn, &QPushButton::clicked, [this, i]() { showPropertyOnMap(i); });
        actionLayout->addWidget(mapBtn);

        m_propertyTable->setCellWidget(i, 5, actionWidget);
    }

    m_propertyTable->resizeColumnsToContents();
}

void DatabaseApp::onRefreshClicked()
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

void DatabaseApp::onMapClicked()
{
    m_stackedWidget->setCurrentIndex(1);
}

void DatabaseApp::onPropertyClicked()
{
    // 부동산 클릭 처리
}

void DatabaseApp::showPropertyOnMap(int propertyIndex)
{
    if (propertyIndex < 0 || propertyIndex >= m_properties.size()) return;
    
    const Property& property = m_properties[propertyIndex];
    
    QString mapHTML = QString(R"(
    <!DOCTYPE html>
    <html>
    <head>
        <meta charset="utf-8">
        <title>부동산 지도</title>
        <link rel="stylesheet" href="https://unpkg.com/leaflet@1.7.1/dist/leaflet.css" />
        <script src="https://unpkg.com/leaflet@1.7.1/dist/leaflet.js"></script>
        <style>
            body { margin: 0; padding: 0; }
            #map { height: 100%; width: 100%; }
        </style>
    </head>
    <body>
        <div id="map"></div>
        <script>
            var map = L.map('map').setView([%1, %2], 15);
            L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
                attribution: '© OpenStreetMap contributors'
            }).addTo(map);
            
            var marker = L.marker([%1, %2]).addTo(map);
            marker.bindPopup('<b>%3</b><br>%4<br>%5').openPopup();
        </script>
    </body>
    </html>
    )").arg(property.latitude).arg(property.longitude).arg(property.address).arg(property.price).arg(property.propertyType);
    
    m_webView->setHtml(mapHTML);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    DatabaseApp window;
    window.show();
    
    return app.exec();
}

// MOC 파일은 자동 생성됩니다