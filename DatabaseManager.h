#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QList>
#include "ModernPropertyCard.h"

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    static DatabaseManager* instance();
    
    // 데이터베이스 연결 및 해제
    bool connectToDatabase();
    void disconnectFromDatabase();
    
    // CRUD 작업
    QList<Property> getAllProperties();
    Property getPropertyById(int id);
    bool insertProperty(const Property& property);
    bool updateProperty(int id, const Property& property);
    bool deleteProperty(int id);
    
    // 고급 검색 및 필터링
    QList<Property> searchProperties(const QString& searchTerm);
    QList<Property> getPropertiesByPriceRange(double minPrice, double maxPrice);
    QList<Property> getFilteredProperties(const SearchFilters& filters);
    QList<Property> getFavoriteProperties();
    QList<Property> getPropertiesByType(const QString& type);
    QList<Property> getPropertiesByStatus(const QString& status);
    
    // 즐겨찾기 관리
    bool addToFavorites(int propertyId);
    bool removeFromFavorites(int propertyId);
    bool toggleFavorite(int propertyId);
    bool isFavorite(int propertyId);
    
    // 통계 및 분석
    QMap<QString, int> getPropertyTypeStats();
    QMap<QString, int> getStatusStats();
    double getAveragePrice();
    double getAverageTrustScore();
    QList<Property> getRecentProperties(int limit = 10);
    
    // 데이터 관리
    bool createTables();
    bool insertSampleData();
    bool exportToCSV(const QString& filename);
    bool importFromCSV(const QString& filename);
    bool backupDatabase(const QString& filename);
    bool restoreDatabase(const QString& filename);

private:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();
    
    static DatabaseManager* m_instance;
    QSqlDatabase m_database;
    
    bool createConnection();
    Property queryToProperty(const QSqlQuery& query);
};

#endif // DATABASEMANAGER_H

