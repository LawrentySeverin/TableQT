#ifndef CHARTMANAGER_H
#define CHARTMANAGER_H

#include <QTableWidget>
#include <QDialog>

class QChart;
class QChartView;
class QLineSeries;
class QBarSeries;
class QBarSet;
class QPieSeries;
class QValueAxis;
class QBarCategoryAxis;
class QCategoryAxis;

class ChartManager
{
public:
    ChartManager();

    void showLineChart(QTableWidget *table);
    void showBarChart(QTableWidget *table);
    void showPieChart(QTableWidget *table);

private:
    QList<double> getSelectedNumbers(QTableWidget *table);
    QStringList getSelectedLabels(QTableWidget *table);

    // НОВЫЕ ФУНКЦИИ ДЛЯ УМНЫХ ГРАФИКОВ:
    struct ChartData {
        QStringList categories;    // Подписи для оси X
        QList<QString> seriesNames; // Названия серий
        QList<QList<double>> seriesData; // Данные для каждой серии
    };

    ChartData parseTableSelection(QTableWidget *table);
    bool hasRowHeaders(QTableWidget *table);
    bool hasColumnHeaders(QTableWidget *table);
    void showChartDialog(QChart *chart, const QString &title);
};

#endif // CHARTMANAGER_H
