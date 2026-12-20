//ref: http://www.java2s.com/Code/Cpp/Qt/ConnecttoSqliteanddoinsertdeleteupdateandselect.htm

#include "databasemanager.h"

DatabaseManager::DatabaseManager(QObject *parent) :
    QObject(parent)
{
}

void DatabaseManager::addUserData(QString name,QString age,QString birthday)
{
    qDebug() << "addUserData";
    qDebug() << name << age << birthday;

    // Name is the primary key: ignore surrounding spaces and never store an empty name
    name = name.trimmed();
    if( name.isEmpty() )
    {
        qDebug( "Name is empty, nothing saved." );
        return;
    }

    QSqlDatabase db = QSqlDatabase::addDatabase( "QSQLITE" );

    #ifdef Q_OS_LINUX
    // NOTE: We have to store database file into user home folder in Linux
    QString path(QDir::home().path());
    path.append(QDir::separator()).append("userinfo.db");
    path = QDir::toNativeSeparators(path);
    db.setDatabaseName(path);
    #else
    // NOTE: File exists in the application private folder, in Symbian Qt implementation
    db.setDatabaseName( "userinfo.db" );
    #endif

    if( !db.open() )
    {
        qDebug() << db.lastError();
        qFatal( "Failed to connect." );
    }
    else
    {
        qDebug( "Connected!" );
        QSqlQuery qry;
        qry.prepare( "CREATE TABLE IF NOT EXISTS userinfo (name VARCHAR(20) UNIQUE PRIMARY KEY, age int, birthday DATE)" );
        if( !qry.exec() )
        {
            qDebug() << qry.lastError();
        }
        else
        {
            qDebug() << "Table created!";
        }

        // INSERT OR REPLACE so that saving an existing user (opened from View Data) updates it
        qry.prepare( "INSERT OR REPLACE INTO userinfo (name, age, birthday) VALUES (:name, :age, :birthday)" );
        qry.bindValue(":name", name);
        qry.bindValue(":age", age);
        qry.bindValue(":birthday", birthday);

        if( !qry.exec() )
        {
            qDebug() << qry.lastError();
        }
        else
        {
            qDebug( "Inserted!" );
        }
        qry.finish();
    }
    db.close();
}
QStringList DatabaseManager::dataModel()
{
    QStringList list;

    QSqlDatabase db = QSqlDatabase::addDatabase( "QSQLITE" );

    #ifdef Q_OS_LINUX
    // NOTE: We have to store database file into user home folder in Linux
    QString path(QDir::home().path());
    path.append(QDir::separator()).append("userinfo.db");
    path = QDir::toNativeSeparators(path);
    db.setDatabaseName(path);
    #else
    // NOTE: File exists in the application private folder, in Symbian Qt implementation
    db.setDatabaseName( "userinfo.db" );
    #endif

    if( !db.open() )
    {
        qDebug() << db.lastError();
        qFatal( "Failed to connect." );
    }
    else
    {
        qDebug( "Connected!" );
        QSqlQuery qry;
        qry.prepare( "CREATE TABLE IF NOT EXISTS userinfo (name VARCHAR(20) UNIQUE PRIMARY KEY, age int, birthday DATE)" );
        if( !qry.exec() )
        {
            qDebug() << qry.lastError();
        }
        else
        {
            qDebug() << "Table created!";
        }

        qry.prepare( "SELECT * FROM userinfo" );
        if( !qry.exec() )
        {
            qDebug() << qry.lastError();
        }
        else
        {
            qDebug( "Selected!" );
            QSqlRecord rec = qry.record();
            int cols = rec.count();

            for( int r=0; qry.next(); r++ )
            {
                for( int c=0; c<cols; c++ )
                {
                    qDebug() << QString( "Row %1, %2: %3" ).arg( r ).arg( rec.fieldName(c) ).arg( qry.value(c).toString() );
                }

                list.append(qry.value(0).toString());
            }
        }
        qry.finish();
    }
    db.close();

    return list;
}

void DatabaseManager::findUserData(QString name)
{
    QString age;
    QString birthday;

    QSqlDatabase db = QSqlDatabase::addDatabase( "QSQLITE" );

    #ifdef Q_OS_LINUX
    // NOTE: We have to store database file into user home folder in Linux
    QString path(QDir::home().path());
    path.append(QDir::separator()).append("userinfo.db");
    path = QDir::toNativeSeparators(path);
    db.setDatabaseName(path);
    #else
    // NOTE: File exists in the application private folder, in Symbian Qt implementation
    db.setDatabaseName( "userinfo.db" );
    #endif

    if( !db.open() )
    {
        qDebug() << db.lastError();
        qFatal( "Failed to connect." );
    }
    else
    {
        qDebug( "Connected!" );
        // Bind the name instead of concatenating it, so names with quotes (e.g. O'Brien) work
        QSqlQuery qry;
        qry.prepare( "SELECT * FROM userinfo where name = :name" );
        qry.bindValue(":name", name);
        if( !qry.exec() )
        {
            qDebug() << qry.lastError();
        }
        else
        {
            qDebug( "Selected!" );
            QSqlRecord rec = qry.record();
            int cols = rec.count();

            for( int r=0; qry.next(); r++ )
            {
                for( int c=0; c<cols; c++ )
                {
                    qDebug() << QString( "Row %1, %2: %3" ).arg( r ).arg( rec.fieldName(c) ).arg( qry.value(c).toString() );
                }
                age = qry.value(1).toString();
                birthday = qry.value(2).toString();
            }
        }
        qry.finish();
    }
    db.close();

    qDebug() << "loadAddPage";
    qDebug() << name << age << birthday;

    QDeclarativeView *qmlView = new QDeclarativeView;
    // To stop this warning from printing every time,
    // you must set the context properties before loading the source file of your QML
    // (ie. Move the setContextProperty methods before setMainQmlFile method).
    qmlView->rootContext()->setContextProperty("DatabaseManager", this);
    qmlView->rootContext()->setContextProperty("showName", name);
    qmlView->rootContext()->setContextProperty("showAge", age);
    qmlView->rootContext()->setContextProperty("showBirthday", birthday);
    qmlView->setSource(QUrl(QLatin1String("qrc:///add.qml")));
    qmlView->connect(qmlView->engine(), SIGNAL(quit()), SLOT(close()));
    qmlView->show();
}

void DatabaseManager::deleteUserData(QString name)
{
    QSqlDatabase db = QSqlDatabase::addDatabase( "QSQLITE" );

    #ifdef Q_OS_LINUX
    // NOTE: We have to store database file into user home folder in Linux
    QString path(QDir::home().path());
    path.append(QDir::separator()).append("userinfo.db");
    path = QDir::toNativeSeparators(path);
    db.setDatabaseName(path);
    #else
    // NOTE: File exists in the application private folder, in Symbian Qt implementation
    db.setDatabaseName( "userinfo.db" );
    #endif

    if( !db.open() )
    {
        qDebug() << db.lastError();
        qFatal( "Failed to connect." );
    }
    else
    {
        qDebug( "Connected!" );
        // Bind the name instead of concatenating it, so names with quotes (e.g. O'Brien) work
        QSqlQuery qry;
        qry.prepare( "delete FROM userinfo where name = :name" );
        qry.bindValue(":name", name);
        if( !qry.exec() )
        {
            qDebug() << qry.lastError();
        }
        else
        {
            qDebug( "Deleted!" );
        }
        qry.finish();
    }
    db.close();
}
