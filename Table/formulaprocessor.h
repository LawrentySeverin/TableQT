#ifndef FORMULAPROCESSOR_H
#define FORMULAPROCESSOR_H

#include <QTableWidget>
#include <QString>
#include <QVector>
#include <QRegularExpression>

class FormulaProcessor
{
public:
    FormulaProcessor();

    QString calculateFormula(const QString &formula, QTableWidget *table);
    double evaluateExpression(const QString &expression, QTableWidget *table);

private:
    // Основные функции
    double calculateSum(const QString &range, QTableWidget *table);
    double calculateAverage(const QString &range, QTableWidget *table);
    double calculateMin(const QString &range, QTableWidget *table);
    double calculateMax(const QString &range, QTableWidget *table);
    double calculateCount(const QString &range, QTableWidget *table);

    // Вспомогательные функции
    QVector<double> parseRange(const QString &range, QTableWidget *table);
    QVector<QString> splitRanges(const QString &formula);
    int columnLetterToIndex(const QString &letter);
    QString columnIndexToLetter(int index);

    // Парсинг ячеек
    bool parseCellReference(const QString &ref, int &row, int &col);
    QVector<double> getCellsInRange(int startRow, int startCol, int endRow, int endCol, QTableWidget *table);
};

#endif // FORMULAPROCESSOR_H
