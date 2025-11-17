#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

DatabaseManager* DatabaseManager::m_instance = nullptr;

DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent)
{
    createConnection();
}

DatabaseManager::~DatabaseManager()
{
    disconnectFromDatabase();
}

DatabaseManager* DatabaseManager::instance()
{
    if (!m_instance) {
        m_instance = new DatabaseManager();
    }
    return m_instance;
}

bool DatabaseManager::createConnection()
{
    m_database = QSqlDatabase::addDatabase("QMYSQL");
    m_database.setHostName("localhost");
    m_database.setDatabaseName("property_db");
    m_database.setUserName("root");
    m_database.setPassword("1234");
    m_database.setPort(3306);

    if (!m_database.open()) {
        qDebug() << "데이터베이스 연결 실패:" << m_database.lastError().text();
        return false;
    }
    
    // 테이블 생성
    createTables();
    
    qDebug() << "데이터베이스 연결 성공!";
    return true;
}

bool DatabaseManager::connectToDatabase()
{
    if (m_database.isOpen()) {
        return true;
    }
    
    qDebug() << "MySQL 연결 시도 중...";
    if (m_database.open()) {
        qDebug() << "✅ MySQL 연결 성공!";
        return true;
    } else {
        qDebug() << "❌ MySQL 연결 실패:" << m_database.lastError().text();
        return false;
    }
}

void DatabaseManager::disconnectFromDatabase()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

QList<Property> DatabaseManager::getAllProperties()
{
    QList<Property> properties;
    
    if (!connectToDatabase()) {
        qDebug() << "데이터베이스 연결 실패 - getAllProperties()";
        return properties;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM properties ORDER BY created_at DESC");
    
    if (query.exec()) {
        while (query.next()) {
            properties.append(queryToProperty(query));
        }
        qDebug() << "프로퍼티" << properties.size() << "개를 가져왔습니다.";
    } else {
        qDebug() << "쿼리 실행 실패:" << query.lastError().text();
    }
    
    return properties;
}

Property DatabaseManager::getPropertyById(int id)
{
    Property property;
    
    if (!connectToDatabase()) {
        return property;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM properties WHERE id = ?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        property = queryToProperty(query);
    } else {
        qDebug() << "쿼리 실행 실패 또는 데이터 없음:" << query.lastError().text();
    }
    
    return property;
}

bool DatabaseManager::insertProperty(const Property& property)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO properties (image_url, price, address, details, trust_score, beds, baths, sqft) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
    
    QString priceStr = property.price;
    priceStr.remove("$").remove(",");
    double priceValue = priceStr.toDouble();
    
    query.addBindValue(property.imageUrl);
    query.addBindValue(priceValue);
    query.addBindValue(property.address);
    query.addBindValue(property.details);
    query.addBindValue(property.trustScore);
    query.addBindValue(property.beds);
    query.addBindValue(property.baths);
    query.addBindValue(property.sqft);
    
    if (!query.exec()) {
        qDebug() << "삽입 실패:" << query.lastError().text();
        return false;
    }
    
    qDebug() << "프로퍼티 삽입 성공!";
    return true;
}

bool DatabaseManager::updateProperty(int id, const Property& property)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE properties SET image_url=?, price=?, address=?, details=?, trust_score=?, beds=?, baths=?, sqft=? WHERE id=?");
    
    QString priceStr = property.price;
    priceStr.remove("$").remove(",");
    double priceValue = priceStr.toDouble();
    
    query.addBindValue(property.imageUrl);
    query.addBindValue(priceValue);
    query.addBindValue(property.address);
    query.addBindValue(property.details);
    query.addBindValue(property.trustScore);
    query.addBindValue(property.beds);
    query.addBindValue(property.baths);
    query.addBindValue(property.sqft);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qDebug() << "업데이트 실패:" << query.lastError().text();
        return false;
    }
    
    return query.numRowsAffected() > 0;
}

bool DatabaseManager::deleteProperty(int id)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM properties WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qDebug() << "삭제 실패:" << query.lastError().text();
        return false;
    }
    
    return query.numRowsAffected() > 0;
}

Property DatabaseManager::queryToProperty(const QSqlQuery& query)
{
    Property property;
    property.id = query.value("id").toInt();
    property.imageUrl = query.value("image_url").toString();
    
    // 가격 포맷팅 (한국 원화)
    double price = query.value("price").toDouble();
    if (price >= 10000) {
        property.price = QString("₩%1억").arg(price / 100000000, 0, 'f', 1);
    } else {
        property.price = QString("₩%1").arg(price, 0, 'f', 0);
    }
    
    property.address = query.value("address").toString();
    property.details = query.value("details").toString();
    property.trustScore = query.value("trust_score").toInt();
    property.beds = query.value("beds").toInt();
    property.baths = query.value("baths").toInt();
    property.sqft = query.value("sqft").toString();
    property.propertyType = query.value("property_type").toString();
    property.status = query.value("status").toString();
    property.yearBuilt = query.value("year_built").toString();
    property.lotSize = query.value("lot_size").toString();
    property.parking = query.value("parking").toString();
    property.heating = query.value("heating").toString();
    property.cooling = query.value("cooling").toString();
    property.description = query.value("description").toString();
    property.latitude = query.value("latitude").toDouble();
    property.longitude = query.value("longitude").toDouble();
    property.isFavorite = query.value("is_favorite").toBool();
    property.createdAt = query.value("created_at").toDateTime();
    property.updatedAt = query.value("updated_at").toDateTime();
    
    // 편의시설 파싱
    QString amenitiesStr = query.value("amenities").toString();
    if (!amenitiesStr.isEmpty()) {
        property.amenities = amenitiesStr.split(',', Qt::SkipEmptyParts);
    }
    
    // 이미지 URLs 파싱
    QString imageUrlsStr = query.value("image_urls").toString();
    if (!imageUrlsStr.isEmpty()) {
        property.imageUrls = imageUrlsStr.split(',', Qt::SkipEmptyParts);
    }
    
    return property;
}

QList<Property> DatabaseManager::searchProperties(const QString& searchTerm)
{
    QList<Property> properties;
    
    if (!connectToDatabase()) {
        return properties;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM properties WHERE address LIKE ? OR details LIKE ?");
    QString searchPattern = QString("%%1%").arg(searchTerm);
    query.addBindValue(searchPattern);
    query.addBindValue(searchPattern);
    
    if (query.exec()) {
        while (query.next()) {
            properties.append(queryToProperty(query));
        }
    } else {
        qDebug() << "쿼리 실행 실패:" << query.lastError().text();
    }
    
    return properties;
}

QList<Property> DatabaseManager::getPropertiesByPriceRange(double minPrice, double maxPrice)
{
    QList<Property> properties;
    
    if (!connectToDatabase()) {
        return properties;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM properties WHERE price BETWEEN ? AND ? ORDER BY price ASC");
    query.addBindValue(minPrice);
    query.addBindValue(maxPrice);
    
    if (query.exec()) {
        while (query.next()) {
            properties.append(queryToProperty(query));
        }
    } else {
        qDebug() << "쿼리 실행 실패:" << query.lastError().text();
    }
    
    return properties;
}

bool DatabaseManager::createTables()
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    
    // properties 테이블 생성 (기존 테이블이 있다면 무시)
    QString createPropertiesTable = R"(
        CREATE TABLE IF NOT EXISTS properties (
            id INT AUTO_INCREMENT PRIMARY KEY,
            image_url VARCHAR(500),
            price DECIMAL(15,2),
            address VARCHAR(500),
            details TEXT,
            trust_score INT DEFAULT 0,
            beds INT DEFAULT 0,
            baths INT DEFAULT 0,
            sqft VARCHAR(50),
            property_type VARCHAR(100) DEFAULT '아파트',
            status VARCHAR(50) DEFAULT 'For Sale',
            year_built VARCHAR(10),
            lot_size VARCHAR(50),
            parking VARCHAR(100),
            heating VARCHAR(100),
            cooling VARCHAR(100),
            description TEXT,
            amenities TEXT,
            image_urls TEXT,
            latitude DECIMAL(10,8),
            longitude DECIMAL(11,8),
            is_favorite BOOLEAN DEFAULT FALSE,
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
        )
    )";
    
    if (!query.exec(createPropertiesTable)) {
        qDebug() << "properties 테이블 생성 실패:" << query.lastError().text();
        return false;
    }
    
    // favorites 테이블 생성
    QString createFavoritesTable = R"(
        CREATE TABLE IF NOT EXISTS favorites (
            id INT AUTO_INCREMENT PRIMARY KEY,
            property_id INT,
            user_id VARCHAR(100) DEFAULT 'default',
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (property_id) REFERENCES properties(id) ON DELETE CASCADE
        )
    )";
    
    if (!query.exec(createFavoritesTable)) {
        qDebug() << "favorites 테이블 생성 실패:" << query.lastError().text();
        return false;
    }
    
    // 샘플 데이터 삽입
    insertSampleData();
    
    return true;
}

bool DatabaseManager::insertSampleData()
{
    if (!connectToDatabase()) {
        return false;
    }
    
    // 기존 데이터 확인
    QSqlQuery checkQuery(m_database);
    checkQuery.prepare("SELECT COUNT(*) FROM properties");
    if (checkQuery.exec() && checkQuery.next()) {
        if (checkQuery.value(0).toInt() > 0) {
            qDebug() << "샘플 데이터가 이미 존재합니다.";
            return true;
        }
    }
    
    // 샘플 데이터 삽입 (실제 서울 지역 좌표 사용)
    QList<Property> sampleProperties = {
        {1, ":/images/apartment1.jpg", "12억 5천만원", "강남구 역삼동 테헤란로 123", "최고급 아파트", 95, 3, 2, "120", "아파트", "For Sale", "2020", "150", "지하주차장", "지역난방", "중앙냉방", "강남 중심가의 프리미엄 아파트입니다. 최신 인테리어와 고급 시설을 갖추고 있습니다.", {"주차장", "엘리베이터", "보안시스템", "체육관", "수영장"}, {":/images/apartment1.jpg", ":/images/apartment1_2.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5665, 126.9780, false},
        {2, ":/images/villa1.jpg", "9억 8천만원", "서초구 서초동 서초대로 456", "모던 빌라", 88, 4, 3, "180", "빌라", "For Sale", "2018", "200", "개별주차", "개별난방", "개별냉방", "조용한 주거지역의 모던한 빌라입니다.", {"정원", "주차장", "베란다", "보안시스템"}, {":/images/villa1.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.4947, 127.0276, false},
        {3, ":/images/house1.jpg", "18억원", "송파구 잠실동 올림픽로 789", "단독주택", 92, 5, 4, "250", "단독주택", "For Sale", "2019", "300", "2대 주차", "지역난방", "중앙냉방", "잠실 중심가의 고급 단독주택입니다.", {"정원", "주차장", "지하실", "옥상", "보안시스템"}, {":/images/house1.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5133, 127.1028, false},
        {4, ":/images/office1.jpg", "6억 5천만원", "마포구 홍대입구역 와우산로 321", "오피스텔", 75, 2, 1, "80", "오피스텔", "For Rent", "2021", "100", "공용주차", "개별난방", "개별냉방", "홍대 상권의 투자용 오피스텔입니다.", {"주차장", "엘리베이터", "보안시스템", "편의점"}, {":/images/office1.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5563, 126.9226, false},
        {5, ":/images/commercial1.jpg", "35억원", "중구 명동 명동길 654", "상가", 85, 0, 2, "500", "상가", "For Sale", "2017", "600", "지하주차", "개별난방", "개별냉방", "명동 상권의 프리미엄 상가입니다.", {"주차장", "엘리베이터", "보안시스템", "CCTV"}, {":/images/commercial1.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5636, 126.9826, false},
        {6, ":/images/apartment2.jpg", "15억 2천만원", "용산구 이태원동 이태원로 100", "럭셔리 아파트", 90, 4, 3, "140", "아파트", "For Sale", "2021", "180", "지하주차장", "지역난방", "중앙냉방", "이태원의 럭셔리 아파트입니다.", {"주차장", "엘리베이터", "보안시스템", "헬스장", "라운지"}, {":/images/apartment2.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5347, 126.9944, false},
        {7, ":/images/house2.jpg", "22억원", "종로구 청계천 청계천로 200", "한옥 스타일 주택", 88, 3, 2, "200", "단독주택", "For Sale", "2016", "250", "개별주차", "개별난방", "개별냉방", "청계천 근처의 한옥 스타일 주택입니다.", {"정원", "주차장", "한옥마당", "보안시스템"}, {":/images/house2.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5663, 126.9780, false},
        {8, ":/images/office2.jpg", "8억 5천만원", "영등포구 여의도 여의대로 300", "오피스텔", 80, 3, 2, "90", "오피스텔", "For Rent", "2020", "120", "공용주차", "개별난방", "개별냉방", "여의도 금융가의 오피스텔입니다.", {"주차장", "엘리베이터", "보안시스템", "편의시설"}, {":/images/office2.jpg"}, QDateTime::currentDateTime(), QDateTime::currentDateTime(), 37.5219, 126.9242, false}
    };
    
    for (const Property& property : sampleProperties) {
        insertProperty(property);
    }
    
    qDebug() << "샘플 데이터가 성공적으로 삽입되었습니다.";
    return true;
}

QList<Property> DatabaseManager::getFilteredProperties(const SearchFilters& filters)
{
    QList<Property> properties;
    
    if (!connectToDatabase()) {
        return properties;
    }
    
    QString queryStr = "SELECT * FROM properties WHERE 1=1";
    QVariantList bindValues;
    
    // 검색어 필터
    if (!filters.searchTerm.isEmpty()) {
        queryStr += " AND (address LIKE ? OR details LIKE ? OR description LIKE ?)";
        QString searchPattern = QString("%%1%").arg(filters.searchTerm);
        bindValues << searchPattern << searchPattern << searchPattern;
    }
    
    // 가격 필터
    if (filters.minPrice > 0) {
        queryStr += " AND price >= ?";
        bindValues << filters.minPrice;
    }
    if (filters.maxPrice < 10000000) {
        queryStr += " AND price <= ?";
        bindValues << filters.maxPrice;
    }
    
    // 침실 수 필터
    if (filters.minBeds > 0) {
        queryStr += " AND beds >= ?";
        bindValues << filters.minBeds;
    }
    if (filters.maxBeds < 10) {
        queryStr += " AND beds <= ?";
        bindValues << filters.maxBeds;
    }
    
    // 욕실 수 필터
    if (filters.minBaths > 0) {
        queryStr += " AND baths >= ?";
        bindValues << filters.minBaths;
    }
    if (filters.maxBaths < 10) {
        queryStr += " AND baths <= ?";
        bindValues << filters.maxBaths;
    }
    
    // 타입 필터
    if (filters.propertyType != "All" && filters.propertyType != "전체") {
        queryStr += " AND property_type = ?";
        bindValues << filters.propertyType;
    }
    
    // 상태 필터
    if (filters.status != "All" && filters.status != "전체") {
        queryStr += " AND status = ?";
        bindValues << filters.status;
    }
    
    // 신뢰도 필터
    if (filters.minTrustScore > 0) {
        queryStr += " AND trust_score >= ?";
        bindValues << filters.minTrustScore;
    }
    
    // 정렬
    if (filters.sortBy == "price_asc") {
        queryStr += " ORDER BY price ASC";
    } else if (filters.sortBy == "price_desc") {
        queryStr += " ORDER BY price DESC";
    } else if (filters.sortBy == "date_desc") {
        queryStr += " ORDER BY created_at DESC";
    } else if (filters.sortBy == "trust_desc") {
        queryStr += " ORDER BY trust_score DESC";
    } else {
        queryStr += " ORDER BY created_at DESC";
    }
    
    QSqlQuery query(m_database);
    query.prepare(queryStr);
    
    for (const QVariant& value : bindValues) {
        query.addBindValue(value);
    }
    
    if (query.exec()) {
        while (query.next()) {
            properties.append(queryToProperty(query));
        }
    } else {
        qDebug() << "필터 쿼리 실행 실패:" << query.lastError().text();
    }
    
    return properties;
}

QList<Property> DatabaseManager::getFavoriteProperties()
{
    QList<Property> properties;
    
    if (!connectToDatabase()) {
        return properties;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT p.* FROM properties p INNER JOIN favorites f ON p.id = f.property_id ORDER BY f.created_at DESC");
    
    if (query.exec()) {
        while (query.next()) {
            properties.append(queryToProperty(query));
        }
    } else {
        qDebug() << "즐겨찾기 쿼리 실행 실패:" << query.lastError().text();
    }
    
    return properties;
}

bool DatabaseManager::addToFavorites(int propertyId)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO favorites (property_id) VALUES (?)");
    query.addBindValue(propertyId);
    
    if (!query.exec()) {
        qDebug() << "즐겨찾기 추가 실패:" << query.lastError().text();
        return false;
    }
    
    // properties 테이블의 is_favorite도 업데이트
    QSqlQuery updateQuery(m_database);
    updateQuery.prepare("UPDATE properties SET is_favorite = TRUE WHERE id = ?");
    updateQuery.addBindValue(propertyId);
    updateQuery.exec();
    
    return true;
}

bool DatabaseManager::removeFromFavorites(int propertyId)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM favorites WHERE property_id = ?");
    query.addBindValue(propertyId);
    
    if (!query.exec()) {
        qDebug() << "즐겨찾기 제거 실패:" << query.lastError().text();
        return false;
    }
    
    // properties 테이블의 is_favorite도 업데이트
    QSqlQuery updateQuery(m_database);
    updateQuery.prepare("UPDATE properties SET is_favorite = FALSE WHERE id = ?");
    updateQuery.addBindValue(propertyId);
    updateQuery.exec();
    
    return true;
}

bool DatabaseManager::toggleFavorite(int propertyId)
{
    if (isFavorite(propertyId)) {
        return removeFromFavorites(propertyId);
    } else {
        return addToFavorites(propertyId);
    }
}

bool DatabaseManager::isFavorite(int propertyId)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT COUNT(*) FROM favorites WHERE property_id = ?");
    query.addBindValue(propertyId);
    
    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    
    return false;
}

QMap<QString, int> DatabaseManager::getPropertyTypeStats()
{
    QMap<QString, int> stats;
    
    if (!connectToDatabase()) {
        return stats;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT property_type, COUNT(*) FROM properties GROUP BY property_type");
    
    if (query.exec()) {
        while (query.next()) {
            stats[query.value(0).toString()] = query.value(1).toInt();
        }
    }
    
    return stats;
}

QMap<QString, int> DatabaseManager::getStatusStats()
{
    QMap<QString, int> stats;
    
    if (!connectToDatabase()) {
        return stats;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT status, COUNT(*) FROM properties GROUP BY status");
    
    if (query.exec()) {
        while (query.next()) {
            stats[query.value(0).toString()] = query.value(1).toInt();
        }
    }
    
    return stats;
}

double DatabaseManager::getAveragePrice()
{
    if (!connectToDatabase()) {
        return 0.0;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT AVG(price) FROM properties");
    
    if (query.exec() && query.next()) {
        return query.value(0).toDouble();
    }
    
    return 0.0;
}

double DatabaseManager::getAverageTrustScore()
{
    if (!connectToDatabase()) {
        return 0.0;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT AVG(trust_score) FROM properties");
    
    if (query.exec() && query.next()) {
        return query.value(0).toDouble();
    }
    
    return 0.0;
}

QList<Property> DatabaseManager::getRecentProperties(int limit)
{
    QList<Property> properties;
    
    if (!connectToDatabase()) {
        return properties;
    }
    
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM properties ORDER BY created_at DESC LIMIT ?");
    query.addBindValue(limit);
    
    if (query.exec()) {
        while (query.next()) {
            properties.append(queryToProperty(query));
        }
    }
    
    return properties;
}

bool DatabaseManager::exportToCSV(const QString& filename)
{
    if (!connectToDatabase()) {
        return false;
    }
    
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "CSV 파일 열기 실패:" << filename;
        return false;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    
    // 헤더 작성
    out << "ID,이미지URL,가격,주소,상세정보,신뢰도,침실,욕실,면적,타입,상태,건축년도,대지면적,주차,난방,냉방,설명,편의시설,위도,경도,즐겨찾기,생성일,수정일\n";
    
    // 데이터 작성
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM properties ORDER BY created_at DESC");
    
    if (query.exec()) {
        while (query.next()) {
            out << query.value("id").toString() << ","
                << query.value("image_url").toString() << ","
                << query.value("price").toString() << ","
                << query.value("address").toString() << ","
                << query.value("details").toString() << ","
                << query.value("trust_score").toString() << ","
                << query.value("beds").toString() << ","
                << query.value("baths").toString() << ","
                << query.value("sqft").toString() << ","
                << query.value("property_type").toString() << ","
                << query.value("status").toString() << ","
                << query.value("year_built").toString() << ","
                << query.value("lot_size").toString() << ","
                << query.value("parking").toString() << ","
                << query.value("heating").toString() << ","
                << query.value("cooling").toString() << ","
                << query.value("description").toString() << ","
                << query.value("amenities").toString() << ","
                << query.value("latitude").toString() << ","
                << query.value("longitude").toString() << ","
                << query.value("is_favorite").toString() << ","
                << query.value("created_at").toString() << ","
                << query.value("updated_at").toString() << "\n";
        }
    }
    
    file.close();
    return true;
}

bool DatabaseManager::importFromCSV(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "CSV 파일 열기 실패:" << filename;
        return false;
    }
    
    QTextStream in(&file);
    in.setCodec("UTF-8");
    
    // 헤더 스킵
    if (!in.atEnd()) {
        in.readLine();
    }
    
    int importedCount = 0;
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList fields = line.split(',');
        
        if (fields.size() >= 10) {
            Property property;
            property.imageUrl = fields[1];
            property.price = fields[2];
            property.address = fields[3];
            property.details = fields[4];
            property.trustScore = fields[5].toInt();
            property.beds = fields[6].toInt();
            property.baths = fields[7].toInt();
            property.sqft = fields[8];
            property.propertyType = fields[9];
            property.status = fields.size() > 10 ? fields[10] : "For Sale";
            
            if (insertProperty(property)) {
                importedCount++;
            }
        }
    }
    
    file.close();
    qDebug() << QString("%1개의 레코드가 가져와졌습니다.").arg(importedCount);
    return importedCount > 0;
}


