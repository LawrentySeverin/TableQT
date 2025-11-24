#include "mathprocessor.h"
#include <QTableWidgetSelectionRange>

MathProcessor::MathProcessor()
{
}

// Получить все числа из выделенных ячеек
QList<double> MathProcessor::getSelectedNumbers(QTableWidget *table)
{
    QList<double> numbers;

    // Получаем выделенные диапазоны
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();

    for (const QTableWidgetSelectionRange &range : ranges) {
        for (int row = range.topRow(); row <= range.bottomRow(); ++row) {
            for (int col = range.leftColumn(); col <= range.rightColumn(); ++col) {
                QTableWidgetItem *item = table->item(row, col);
                if (item && !item->text().isEmpty() && isNumeric(item->text())) {
                    numbers.append(item->text().toDouble());
                }
            }
        }
    }

    return numbers;
}

// Проверка, является ли строка числом
bool MathProcessor::isNumeric(const QString &str)
{
    bool ok;
    str.toDouble(&ok);
    return ok;
}

// СУММА выделенных чисел
double MathProcessor::calculateSum(QTableWidget *table)
{
    QList<double> numbers = getSelectedNumbers(table);
    double sum = 0.0;
    for (double num : numbers) {
        sum += num;
    }
    return sum;
}

// СРЕДНЕЕ ЗНАЧЕНИЕ
double MathProcessor::calculateAverage(QTableWidget *table)
{
    QList<double> numbers = getSelectedNumbers(table);
    if (numbers.isEmpty()) return 0.0;

    double sum = calculateSum(table);
    return sum / numbers.size();
}

// МИНИМАЛЬНОЕ ЗНАЧЕНИЕ
double MathProcessor::calculateMin(QTableWidget *table)
{
    QList<double> numbers = getSelectedNumbers(table);
    if (numbers.isEmpty()) return 0.0;

    double min = numbers.first();
    for (double num : numbers) {
        if (num < min) min = num;
    }
    return min;
}

// МАКСИМАЛЬНОЕ ЗНАЧЕНИЕ
double MathProcessor::calculateMax(QTableWidget *table)
{
    QList<double> numbers = getSelectedNumbers(table);
    if (numbers.isEmpty()) return 0.0;

    double max = numbers.first();
    for (double num : numbers) {
        if (num > max) max = num;
    }
    return max;
}

// КОЛИЧЕСТВО ЧИСЕЛ
int MathProcessor::countNumbers(QTableWidget *table)
{
    return getSelectedNumbers(table).size();
}
