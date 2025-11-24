#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QTableWidget>
#include <QString>

class FileManager
{
public:
    FileManager();
    bool saveToCSV(QTableWidget *table, const QString &fileName);
    bool loadFromCSV(QTableWidget *table, const QString &fileName);

private:
    QStringList parseCSVLine(const QString &line);
};

#endif // FILEMANAGER_H
