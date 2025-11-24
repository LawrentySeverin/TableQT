#ifndef MATHPROCESSOR_H
#define MATHPROCESSOR_H

#include <QTableWidget>
#include <QString>

class MathProcessor
{
public:
    MathProcessor();

    // Математические функции для выделенных ячеек
    double calculateSum(QTableWidget *table);
    double calculateAverage(QTableWidget *table);
    double calculateMin(QTableWidget *table);
    double calculateMax(QTableWidget *table);
    int countNumbers(QTableWidget *table);

    // Вспомогательные функции
    static bool isNumeric(const QString &str);

private:
    QList<double> getSelectedNumbers(QTableWidget *table);
};

#endif // MATHPROCESSOR_H
