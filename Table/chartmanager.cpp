#include "chartmanager.h"

// ВАЖНО: ИНКЛЮДЫ БЕЗ QtCharts::
#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QBarSeries>
#include <QBarSet>
#include <QPieSeries>
#include <QValueAxis>
#include <QBarCategoryAxis>
#include <QCategoryAxis>

#include <QMessageBox>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPainter>

ChartManager::ChartManager()
{
}

// СУЩЕСТВУЮЩИЕ ФУНКЦИИ
QList<double> ChartManager::getSelectedNumbers(QTableWidget *table)
{
    QList<double> numbers;
    auto ranges = table->selectedRanges();

    for (const auto &range : ranges) {
        for (int row = range.topRow(); row <= range.bottomRow(); ++row) {
            for (int col = range.leftColumn(); col <= range.rightColumn(); ++col) {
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
    }

    return numbers;
}

QStringList ChartManager::getSelectedLabels(QTableWidget *table)
{
    QStringList labels;
    auto ranges = table->selectedRanges();

    for (const auto &range : ranges) {
        for (int row = range.topRow(); row <= range.bottomRow(); ++row) {
            for (int col = range.leftColumn(); col <= range.rightColumn(); ++col) {
                QString label = QString("R%1C%2").arg(row + 1).arg(col + 1);
                labels.append(label);
            }
        }
    }

    return labels;
}

// НОВЫЕ ФУНКЦИИ ДЛЯ УМНЫХ ГРАФИКОВ
bool ChartManager::hasRowHeaders(QTableWidget *table)
{
    auto ranges = table->selectedRanges();
    if (ranges.isEmpty()) return false;

    int firstCol = ranges.first().leftColumn();

    for (int row = ranges.first().topRow(); row <= ranges.first().bottomRow(); ++row) {
        QTableWidgetItem *item = table->item(row, firstCol);
        if (!item || item->text().isEmpty()) {
            return false;
        }
    }
    return true;
}

bool ChartManager::hasColumnHeaders(QTableWidget *table)
{
    auto ranges = table->selectedRanges();
    if (ranges.isEmpty()) return false;

    int firstRow = ranges.first().topRow();

    for (int col = ranges.first().leftColumn(); col <= ranges.first().rightColumn(); ++col) {
        QTableWidgetItem *item = table->item(firstRow, col);
        if (!item || item->text().isEmpty()) {
            return false;
        }
    }
    return true;
}

ChartManager::ChartData ChartManager::parseTableSelection(QTableWidget *table)
{
    ChartData data;
    auto ranges = table->selectedRanges();
    if (ranges.isEmpty()) return data;

    auto range = ranges.first();

    bool useRowHeaders = hasRowHeaders(table);
    bool useColumnHeaders = hasColumnHeaders(table);

    int dataStartRow = useColumnHeaders ? range.topRow() + 1 : range.topRow();
    int dataStartCol = useRowHeaders ? range.leftColumn() + 1 : range.leftColumn();

    // Категории (ось X)
    if (useRowHeaders) {
        for (int row = dataStartRow; row <= range.bottomRow(); ++row) {
            QTableWidgetItem *item = table->item(row, range.leftColumn());
            if (item) {
                data.categories.append(item->text());
            }
        }
    } else {
        for (int row = dataStartRow; row <= range.bottomRow(); ++row) {
            data.categories.append(QString::number(row + 1));
        }
    }

    // Названия серий
    if (useColumnHeaders) {
        for (int col = dataStartCol; col <= range.rightColumn(); ++col) {
            QTableWidgetItem *item = table->item(range.topRow(), col);
            if (item) {
                data.seriesNames.append(item->text());
            }
        }
    } else {
        for (int col = dataStartCol; col <= range.rightColumn(); ++col) {
            data.seriesNames.append(QString(QChar('A' + col)));
        }
    }

    // Данные
    for (int col = dataStartCol; col <= range.rightColumn(); ++col) {
        QList<double> series;
        for (int row = dataStartRow; row <= range.bottomRow(); ++row) {
            QTableWidgetItem *item = table->item(row, col);
            if (item && !item->text().isEmpty()) {
                bool ok;
                double value = item->text().toDouble(&ok);
                if (ok) {
                    series.append(value);
                } else {
                    series.append(0);
                }
            } else {
                series.append(0);
            }
        }
        data.seriesData.append(series);
    }

    return data;
}

// ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ
void ChartManager::showChartDialog(QChart *chart, const QString &title)
{
    auto *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QDialog dialog;
    dialog.setWindowTitle(title);
    dialog.resize(800, 600);

    QVBoxLayout layout(&dialog);
    layout.addWidget(chartView);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok, &dialog);
    layout.addWidget(&buttonBox);

    QObject::connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

    dialog.exec();
}

// ОБНОВЛЕННЫЕ ФУНКЦИИ ГРАФИКОВ
void ChartManager::showLineChart(QTableWidget *table)
{
    auto ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(nullptr, "Информация", "Выделите данные для графика");
        return;
    }

    auto range = ranges.first();

    // ОПРЕДЕЛЯЕМ: работаем со СТОЛБЦАМИ или СТРОКАМИ?
    bool isColumnMode = (range.bottomRow() - range.topRow()) > (range.rightColumn() - range.leftColumn());

    if (isColumnMode) {
        // СЛУЧАЙ 1: РАБОТА СО СТОЛБЦАМИ (вертикальные данные)
        if (range.rightColumn() - range.leftColumn() < 1) {
            QMessageBox::information(nullptr, "Информация", "Выделите минимум 2 столбца");
            return;
        }

        int xCol = range.leftColumn();
        int yCol = range.leftColumn() + 1;

        // Названия осей из ЗАГОЛОВКОВ СТОЛБЦОВ
        QString xAxisName = table->horizontalHeaderItem(xCol) ?
                                table->horizontalHeaderItem(xCol)->text() : "Ось X";
        QString yAxisName = table->horizontalHeaderItem(yCol) ?
                                table->horizontalHeaderItem(yCol)->text() : "Ось Y";

        auto *series = new QLineSeries();
        series->setName(yAxisName);

        // Собираем данные из СТОЛБЦОВ
        bool hasValidData = false;
        for (int row = range.topRow(); row <= range.bottomRow(); ++row) {
            QTableWidgetItem *xItem = table->item(row, xCol);
            QTableWidgetItem *yItem = table->item(row, yCol);

            if (xItem && yItem && !xItem->text().isEmpty() && !yItem->text().isEmpty()) {
                bool xOk, yOk;
                double xValue = xItem->text().toDouble(&xOk);
                double yValue = yItem->text().toDouble(&yOk);

                if (xOk && yOk) {
                    series->append(xValue, yValue);
                    hasValidData = true;
                }
            }
        }

        if (!hasValidData) {
            QMessageBox::information(nullptr, "Информация", "Не найдено числовых данных");
            delete series;
            return;
        }

        auto *chart = new QChart();
        chart->addSeries(series);
        chart->setTitle(QString("Зависимость: %1 от %2").arg(yAxisName).arg(xAxisName));

        auto *axisX = new QValueAxis();
        axisX->setTitleText(xAxisName);
        chart->addAxis(axisX, Qt::AlignBottom);
        series->attachAxis(axisX);

        auto *axisY = new QValueAxis();
        axisY->setTitleText(yAxisName);
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisY);

        showChartDialog(chart, QString("График: %1 от %2").arg(yAxisName).arg(xAxisName));

    } else {
        // СЛУЧАЙ 2: РАБОТА СО СТРОКАМИ (горизонтальные данные)
        if (range.bottomRow() - range.topRow() < 1) {
            QMessageBox::information(nullptr, "Информация", "Выделите минимум 2 строки");
            return;
        }

        int headerRow = range.topRow();
        int dataStartRow = range.topRow() + 1;

        // Названия категорий (ось X) из ПЕРВОЙ СТРОКИ
        QStringList categories;
        for (int col = range.leftColumn() + 1; col <= range.rightColumn(); ++col) {
            QTableWidgetItem *item = table->item(headerRow, col);
            categories.append(item ? item->text() : QString("Кат %1").arg(col));
        }

        auto *chart = new QChart();
        chart->setTitle("График по строкам");

        // Создаем серии для каждой строки данных (кроме заголовочной)
        for (int row = dataStartRow; row <= range.bottomRow(); ++row) {
            // Название серии из ПЕРВОГО СТОЛБЦА строки
            QString seriesName = "Серия";
            QTableWidgetItem *nameItem = table->item(row, range.leftColumn());
            if (nameItem && !nameItem->text().isEmpty()) {
                seriesName = nameItem->text();
            } else {
                seriesName = QString("Строка %1").arg(row + 1);
            }

            auto *series = new QLineSeries();
            series->setName(seriesName);

            // Данные из остальных ячеек строки
            for (int col = range.leftColumn() + 1; col <= range.rightColumn(); ++col) {
                QTableWidgetItem *item = table->item(row, col);
                if (item && !item->text().isEmpty()) {
                    bool ok;
                    double value = item->text().toDouble(&ok);
                    if (ok) {
                        series->append(col - range.leftColumn() - 1, value);
                    }
                }
            }

            if (series->count() > 0) {
                chart->addSeries(series);
            } else {
                delete series;
            }
        }

        if (chart->series().count() == 0) {
            QMessageBox::information(nullptr, "Информация", "Не найдено данных для графика");
            delete chart;
            return;
        }

        // Настраиваем оси
        auto *axisX = new QCategoryAxis();
        axisX->setTitleText("Категории");
        for (int i = 0; i < categories.size(); ++i) {
            axisX->append(categories[i], i);
        }
        chart->addAxis(axisX, Qt::AlignBottom);

        auto *axisY = new QValueAxis();
        axisY->setTitleText("Значения");
        chart->addAxis(axisY, Qt::AlignLeft);

        // Прикрепляем оси ко всем сериям
        for (auto *series : chart->series()) {
            series->attachAxis(axisX);
            series->attachAxis(axisY);
        }

        showChartDialog(chart, "График по строкам");
    }
}
void ChartManager::showPieChart(QTableWidget *table)
{
    auto numbers = getSelectedNumbers(table);
    auto labels = getSelectedLabels(table);

    if (numbers.isEmpty()) {
        QMessageBox::information(nullptr, "Информация", "Выделите числовые данные");
        return;
    }

    auto *series = new QPieSeries();

    double sum = 0;
    for (double value : numbers) sum += value;

    for (int i = 0; i < numbers.size(); i++) {
        double percentage = (numbers[i] / sum) * 100;
        QString label = QString("%1 (%2%)").arg(labels[i]).arg(percentage, 0, 'f', 1);
        series->append(label, numbers[i]);
    }

    series->setLabelsVisible(true);

    auto *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Круговая диаграмма");
    chart->legend()->setVisible(true);

    showChartDialog(chart, "Круговая диаграмма");
}
void ChartManager::showBarChart(QTableWidget *table)
{
    auto ranges = table->selectedRanges();
    if (ranges.isEmpty()) {
        QMessageBox::information(nullptr, "Информация", "Выделите данные для диаграммы");
        return;
    }

    auto range = ranges.first();

    // Для столбчатой диаграммы: первый столбец - категории, второй - значения
    if (range.rightColumn() - range.leftColumn() < 1) {
        QMessageBox::information(nullptr, "Информация",
                                 "Выделите минимум 2 столбца: категории и значения");
        return;
    }

    int categoriesCol = range.leftColumn();
    int valuesCol = range.leftColumn() + 1;

    QString categoriesName = table->horizontalHeaderItem(categoriesCol) ?
                                 table->horizontalHeaderItem(categoriesCol)->text() : "Категории";
    QString valuesName = table->horizontalHeaderItem(valuesCol) ?
                             table->horizontalHeaderItem(valuesCol)->text() : "Значения";

    auto *series = new QBarSeries();
    auto *barSet = new QBarSet(valuesName);

    QStringList categories;

    // Собираем данные
    for (int row = range.topRow(); row <= range.bottomRow(); ++row) {
        QTableWidgetItem *categoryItem = table->item(row, categoriesCol);
        QTableWidgetItem *valueItem = table->item(row, valuesCol);

        if (categoryItem && valueItem) {
            // Категория может быть текстом
            QString category = categoryItem->text().isEmpty() ?
                                   QString::number(row + 1) : categoryItem->text();
            categories.append(category);

            // Значение должно быть числом
            bool valueOk;
            double value = valueItem->text().toDouble(&valueOk);
            *barSet << (valueOk ? value : 0);
        }
    }

    if (barSet->count() == 0) {
        QMessageBox::information(nullptr, "Информация", "Не найдено данных для диаграммы");
        delete barSet;
        delete series;
        return;
    }

    series->append(barSet);

    auto *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(QString("%1 по %2").arg(valuesName).arg(categoriesName));
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setVisible(true);

    // Настраиваем оси
    auto *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    axisX->setTitleText(categoriesName);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    auto *axisY = new QValueAxis();
    axisY->setTitleText(valuesName);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    showChartDialog(chart, "Столбчатая диаграмма");
}
