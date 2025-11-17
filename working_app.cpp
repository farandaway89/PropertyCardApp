#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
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

class WorkingApp : public QWidget
{
    Q_OBJECT

public:
    WorkingApp(QWidget *parent = nullptr);

private slots:
    void onRefreshClicked();

private:
    void setupUI();
    QList<Property> loadPropertiesFromDatabase();
    void loadProperties();
    bool connectToDatabase();
    
    QTableWidget *m_propertyTable;
    QPushButton *m_refreshButton;
    QSqlDatabase m_db;
    bool m_dbConnected;
    QList<Property> m_properties;
};

WorkingApp::WorkingApp(QWidget *parent) : QWidget(parent), m_dbConnected(false)
{
    setupUI();
    connectToDatabase();
    loadProperties();
}

void WorkingApp::setupUI()
{
    setWindowTitle("🏠 스마트 부동산 검색 - 작동하는 버전");
    setMinimumSize(1000, 600);
    resize(1200, 700);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // 상단 제목
    QLabel *titleLabel = new QLabel("🏠 스마트 부동산 검색 - 데이터베이스 연동 버전");
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #2d3748; margin-bottom: 20px;");
    mainLayout->addWidget(titleLabel);

    // 새로고침 버튼
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_refreshButton = new QPushButton("🔄 새로고침 (데이터베이스에서 로드)");
    m_refreshButton->setStyleSheet("QPushButton { background-color: #9f7aea; color: white; border: none; padding: 15px 30px; font-size: 16px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background-color: #805ad5; }");
    m_refreshButton->setFixedHeight(50);
    connect(m_refreshButton, &QPushButton::clicked, this, &WorkingApp::onRefreshClicked);
    buttonLayout->addWidget(m_refreshButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    // 부동산 목록 테이블
    m_propertyTable = new QTableWidget();
    m_propertyTable->setColumnCount(6);
    QStringList headers = {"ID", "주소", "가격", "타입", "상세", "신뢰도"};
    m_propertyTable->setHorizontalHeaderLabels(headers);
    m_propertyTable->setStyleSheet("QTableWidget { border: 1px solid #e2e8f0; border-radius: 8px; background-color: white; } QHeaderView::section { background-color: #f7fafc; padding: 10px; border: none; font-weight: bold; }");
    m_propertyTable->setAlternatingRowColors(true);
    m_propertyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_propertyTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_propertyTable->horizontalHeader()->setStretchLastSection(true);
    m_propertyTable->verticalHeader()->setVisible(false);
    m_propertyTable->setShowGrid(false);
    m_propertyTable->setMinimumHeight(400);
    
    mainLayout->addWidget(m_propertyTable);

    // 상태 표시
    QLabel *statusLabel = new QLabel("데이터베이스 연결 상태: 확인 중...");
    statusLabel->setStyleSheet("color: #718096; font-size: 14px; margin-top: 10px;");
    mainLayout->addWidget(statusLabel);
}

bool WorkingApp::connectToDatabase()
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

QList<Property> WorkingApp::loadPropertiesFromDatabase()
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

void WorkingApp::loadProperties()
{
    // 데이터베이스에서 부동산 데이터 로드
    m_properties = loadPropertiesFromDatabase();
    
    // 데이터베이스에서 로드 실패 시 샘플 데이터 사용
    if (m_properties.isEmpty()) {
        qDebug() << "Using sample data as fallback";
        Property k1;
        k1.id = 1; k1.address = "강남구 역삼동 테헤란로 123"; k1.price = "15억 5천만원"; k1.propertyType = "아파트"; k1.beds = 3; k1.baths = 2; k1.sqft = "120㎡"; k1.trustScore = 85; k1.latitude = 37.5665; k1.longitude = 126.9780;
        m_properties << k1;
    }

    qDebug() << "총" << m_properties.size() << "개의 부동산 데이터를 로드했습니다.";

    // 테이블 행 수 설정
    m_propertyTable->setRowCount(m_properties.size());

    for (int i = 0; i < m_properties.size(); ++i) {
        const Property& property = m_properties[i];

        // ID
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(property.id));
        idItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 0, idItem);

        // 주소
        QTableWidgetItem *addressItem = new QTableWidgetItem(property.address);
        addressItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        addressItem->setFont(QFont("Arial", 12, QFont::Bold));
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

        // 신뢰도
        QTableWidgetItem *trustItem = new QTableWidgetItem(QString::number(property.trustScore) + "%");
        trustItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 5, trustItem);
    }

    m_propertyTable->resizeColumnsToContents();
}

void WorkingApp::onRefreshClicked()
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
        
        // ID
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(property.id));
        idItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 0, idItem);
        
        // 주소
        QTableWidgetItem *addressItem = new QTableWidgetItem(property.address);
        addressItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_propertyTable->setItem(i, 1, addressItem);
        
        // 가격
        QTableWidgetItem *priceItem = new QTableWidgetItem(property.price);
        priceItem->setTextAlignment(Qt::AlignCenter);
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

        // 신뢰도
        QTableWidgetItem *trustItem = new QTableWidgetItem(QString::number(property.trustScore) + "%");
        trustItem->setTextAlignment(Qt::AlignCenter);
        m_propertyTable->setItem(i, 5, trustItem);
    }
    
    m_propertyTable->resizeColumnsToContents();
    
    QMessageBox::information(this, "새로고침", QString("부동산 목록이 새로고침되었습니다. (총 %1개)").arg(properties.size()));
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    WorkingApp window;
    window.show();
    
    return app.exec();
}

// MOC 파일은 자동 생성됩니다