#include "filemanager.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

FileManager::FileManager()
{
}

bool FileManager::saveToCSV(QTableWidget *table, const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось создать файл");
        return false;
    }

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);  // Просто используем UTF-8

    // Записываем заголовки с разделителем ;
    for (int col = 0; col < table->columnCount(); col++) {
        QString header = table->horizontalHeaderItem(col) ?
                             table->horizontalHeaderItem(col)->text() :
                             QString("Column %1").arg(col + 1);

        stream << header;
        if (col < table->columnCount() - 1) {
            stream << ";";  // Используем ; для Excel
        }
    }
    stream << "\n";

    // Записываем данные
    for (int row = 0; row < table->rowCount(); row++) {
        for (int col = 0; col < table->columnCount(); col++) {
            QTableWidgetItem *item = table->item(row, col);
            QString text = item ? item->text() : "";

            stream << text;

            if (col < table->columnCount() - 1) {
                stream << ";";  // Используем ; для Excel
            }
        }
        stream << "\n";
    }

    file.close();
    return true;
}

bool FileManager::loadFromCSV(QTableWidget *table, const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось открыть файл");
        return false;
    }

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);

    // Читаем заголовки
    if (stream.atEnd()) {
        QMessageBox::warning(nullptr, "Ошибка", "Файл пустой");
        return false;
    }

    QString headerLine = stream.readLine();
    QStringList headers = headerLine.split(";");  // Разделитель ;

    // Очищаем и настраиваем таблицу
    table->clear();
    table->setRowCount(0);
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);

    // Читаем данные
    int row = 0;
    while (!stream.atEnd()) {
        QString dataLine = stream.readLine();
        QStringList fields = dataLine.split(";");  // Разделитель ;

        table->insertRow(row);
        for (int col = 0; col < fields.size() && col < headers.size(); col++) {
            QTableWidgetItem *item = new QTableWidgetItem(fields[col]);
            table->setItem(row, col, item);
        }
        row++;
    }

    file.close();
    return true;
}

// Упрощенная функция парсинга (пока не используем)
QStringList FileManager::parseCSVLine(const QString &line)
{
    return line.split(";");
}
