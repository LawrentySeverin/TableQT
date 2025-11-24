#include "formulaprocessor.h"
#include <QRegularExpression>
#include <QDebug>
#include <cmath>

FormulaProcessor::FormulaProcessor()
{
}

QString FormulaProcessor::calculateFormula(const QString &formula, QTableWidget *table)
{
    if (formula.isEmpty() || !formula.startsWith('=')) {
        return formula; // Не формула, возвращаем как есть
    }

    QString cleanFormula = formula.mid(1).toUpper().trimmed(); // Убираем '='

    try {
        double result = evaluateExpression(cleanFormula, table);
        return QString::number(result, 'f', 6).replace(QRegularExpression("\\.?0+$"), "");
    } catch (const std::exception &e) {
        return "ОШИБКА";
    }
}

double FormulaProcessor::evaluateExpression(const QString &expression, QTableWidget *table)
{
    QString expr = expression.trimmed();

    // Обработка функций
    if (expr.startsWith("СУММ(") || expr.startsWith("SUM(")) {
        QString range = expr.mid(expr.indexOf('(') + 1);
        range = range.left(range.lastIndexOf(')'));
        return calculateSum(range, table);
    }
    else if (expr.startsWith("СРЗНАЧ(") || expr.startsWith("AVERAGE(")) {
        QString range = expr.mid(expr.indexOf('(') + 1);
        range = range.left(range.lastIndexOf(')'));
        return calculateAverage(range, table);
    }
    else if (expr.startsWith("МИН(") || expr.startsWith("MIN(")) {
        QString range = expr.mid(expr.indexOf('(') + 1);
        range = range.left(range.lastIndexOf(')'));
        return calculateMin(range, table);
    }
    else if (expr.startsWith("МАКС(") || expr.startsWith("MAX(")) {
        QString range = expr.mid(expr.indexOf('(') + 1);
        range = range.left(range.lastIndexOf(')'));
        return calculateMax(range, table);
    }
    else if (expr.startsWith("СЧЁТ(") || expr.startsWith("COUNT(")) {
        QString range = expr.mid(expr.indexOf('(') + 1);
        range = range.left(range.lastIndexOf(')'));
        return calculateCount(range, table);
    }

    // Простые арифметические операции
    QRegularExpression cellRefRegex("[A-Z]+[0-9]+");
    auto matches = cellRefRegex.globalMatch(expr);

    QString processedExpr = expr;
    while (matches.hasNext()) {
        auto match = matches.next();
        QString cellRef = match.captured();

        int row, col;
        if (parseCellReference(cellRef, row, col)) {
            QTableWidgetItem *item = table->item(row - 1, col);
            if (item && !item->text().isEmpty()) {
                bool ok;
                double value = item->text().toDouble(&ok);
                if (ok) {
                    processedExpr.replace(cellRef, QString::number(value));
                } else {
                    processedExpr.replace(cellRef, "0");
                }
            } else {
                processedExpr.replace(cellRef, "0");
            }
        }
    }

    // Простая оценка арифметического выражения
    // В реальном приложении здесь нужен полноценный парсер выражений
    processedExpr = processedExpr.replace(",", ".");

    // Простые операции (можно расширить)
    if (processedExpr.contains("+")) {
        auto parts = processedExpr.split("+");
        double sum = 0;
        for (const QString &part : parts) {
            sum += part.trimmed().toDouble();
        }
        return sum;
    }
    else if (processedExpr.contains("-")) {
        auto parts = processedExpr.split("-");
        if (parts.size() == 2) {
            return parts[0].trimmed().toDouble() - parts[1].trimmed().toDouble();
        }
    }
    else if (processedExpr.contains("*")) {
        auto parts = processedExpr.split("*");
        double product = 1;
        for (const QString &part : parts) {
            product *= part.trimmed().toDouble();
        }
        return product;
    }
    else if (processedExpr.contains("/")) {
        auto parts = processedExpr.split("/");
        if (parts.size() == 2) {
            double divisor = parts[1].trimmed().toDouble();
            if (divisor != 0) {
                return parts[0].trimmed().toDouble() / divisor;
            }
        }
    }

    return processedExpr.toDouble();
}

double FormulaProcessor::calculateSum(const QString &range, QTableWidget *table)
{
    QVector<double> numbers = parseRange(range, table);
    double sum = 0;
    for (double num : numbers) {
        sum += num;
    }
    return sum;
}

double FormulaProcessor::calculateAverage(const QString &range, QTableWidget *table)
{
    QVector<double> numbers = parseRange(range, table);
    if (numbers.isEmpty()) return 0;

    double sum = 0;
    for (double num : numbers) {
        sum += num;
    }
    return sum / numbers.size();
}

double FormulaProcessor::calculateMin(const QString &range, QTableWidget *table)
{
    QVector<double> numbers = parseRange(range, table);
    if (numbers.isEmpty()) return 0;

    double min = numbers[0];
    for (double num : numbers) {
        if (num < min) min = num;
    }
    return min;
}

double FormulaProcessor::calculateMax(const QString &range, QTableWidget *table)
{
    QVector<double> numbers = parseRange(range, table);
    if (numbers.isEmpty()) return 0;

    double max = numbers[0];
    for (double num : numbers) {
        if (num > max) max = num;
    }
    return max;
}

double FormulaProcessor::calculateCount(const QString &range, QTableWidget *table)
{
    QVector<double> numbers = parseRange(range, table);
    return numbers.size();
}

QVector<double> FormulaProcessor::parseRange(const QString &range, QTableWidget *table)
{
    QVector<double> numbers;

    // Поддержка диапазонов типа A1:B5
    if (range.contains(':')) {
        QStringList parts = range.split(':');
        if (parts.size() == 2) {
            int startRow, startCol, endRow, endCol;
            if (parseCellReference(parts[0], startRow, startCol) &&
                parseCellReference(parts[1], endRow, endCol)) {
                numbers = getCellsInRange(startRow - 1, startCol, endRow - 1, endCol, table);
            }
        }
    }
    // Одиночная ячейка
    else {
        int row, col;
        if (parseCellReference(range, row, col)) {
            QTableWidgetItem *item = table->item(row - 1, col);
            if (item && !item->text().isEmpty()) {
                bool ok;
                double value = item->text().toDouble(&ok);
                if (ok) {
                    numbers.append(value);
                }
            }
        }
    }

    return numbers;
}

bool FormulaProcessor::parseCellReference(const QString &ref, int &row, int &col)
{
    QRegularExpression regex("([A-Z]+)([0-9]+)");
    auto match = regex.match(ref);

    if (match.hasMatch()) {
        QString colLetters = match.captured(1);
        QString rowStr = match.captured(2);

        col = columnLetterToIndex(colLetters);
        row = rowStr.toInt();

        return (col >= 0 && row >= 1);
    }

    return false;
}

int FormulaProcessor::columnLetterToIndex(const QString &letter)
{
    int index = 0;
    for (int i = 0; i < letter.length(); ++i) {
        index = index * 26 + (letter[i].toLatin1() - 'A' + 1);
    }
    return index - 1;
}

QString FormulaProcessor::columnIndexToLetter(int index)
{
    QString result;
    while (index >= 0) {
        result.prepend(QChar('A' + (index % 26)));
        index = index / 26 - 1;
    }
    return result;
}

QVector<double> FormulaProcessor::getCellsInRange(int startRow, int startCol, int endRow, int endCol, QTableWidget *table)
{
    QVector<double> numbers;

    for (int row = qMin(startRow, endRow); row <= qMax(startRow, endRow); ++row) {
        for (int col = qMin(startCol, endCol); col <= qMax(startCol, endCol); ++col) {
            QTableWidgetItem *item = table->item(row, col);
            if (item && !item->text().isEmpty()) {
                bool ok;
                double value = item->text().toDouble(&ok);
                if (ok) {
                    numbers.append(value);
                }
            }
        }
    }

    return numbers;
}
