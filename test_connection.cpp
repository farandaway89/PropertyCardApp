#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>
#include <QSqlQuery>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "=== MySQL 연결 테스트 시작 ===";
    
    // 사용 가능한 드라이버 확인
    qDebug() << "사용 가능한 드라이버:" << QSqlDatabase::drivers();
    
    // MySQL 드라이버 확인
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qDebug() << "❌ MySQL 드라이버를 사용할 수 없습니다.";
        QMessageBox::critical(nullptr, "오류", "MySQL 드라이버를 사용할 수 없습니다.");
        return 1;
    }
    qDebug() << "✅ MySQL 드라이버 사용 가능";
    
    // 데이터베이스 연결
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", "test_connection");
    db.setHostName("localhost");
    db.setDatabaseName("property_db");
    db.setUserName("root");
    db.setPassword("1234");
    db.setPort(3306);
    
    qDebug() << "연결 설정:";
    qDebug() << "  Host:" << db.hostName();
    qDebug() << "  Database:" << db.databaseName();
    qDebug() << "  User:" << db.userName();
    qDebug() << "  Port:" << db.port();
    
    if (!db.open()) {
        qDebug() << "❌ 데이터베이스 연결 실패:";
        qDebug() << "  Error:" << db.lastError().text();
        qDebug() << "  Error Type:" << db.lastError().type();
        QMessageBox::critical(nullptr, "연결 실패", 
            QString("데이터베이스 연결에 실패했습니다.\n오류: %1").arg(db.lastError().text()));
        return 1;
    }
    
    qDebug() << "✅ 데이터베이스 연결 성공!";
    
    // 간단한 쿼리 테스트
    QSqlQuery query(db);
    if (query.exec("SELECT COUNT(*) FROM properties")) {
        if (query.next()) {
            int count = query.value(0).toInt();
            qDebug() << "✅ 쿼리 테스트 성공. properties 테이블 레코드 수:" << count;
            QMessageBox::information(nullptr, "연결 성공", 
                QString("데이터베이스 연결이 성공했습니다!\nproperties 테이블에 %1개의 레코드가 있습니다.").arg(count));
        }
    } else {
        qDebug() << "❌ 쿼리 테스트 실패:" << query.lastError().text();
        QMessageBox::warning(nullptr, "쿼리 실패", 
            QString("쿼리 실행에 실패했습니다.\n오류: %1").arg(query.lastError().text()));
    }
    
    // 테이블 구조 확인
    if (query.exec("DESCRIBE properties")) {
        qDebug() << "✅ 테이블 구조 확인 성공";
        while (query.next()) {
            qDebug() << "  컬럼:" << query.value(0).toString() 
                     << "타입:" << query.value(1).toString();
        }
    }
    
    db.close();
    qDebug() << "=== MySQL 연결 테스트 완료 ===";
    
    return 0;
}