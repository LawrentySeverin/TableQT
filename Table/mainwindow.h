#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "mathprocessor.h"
#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QMenu>
#include <QContextMenuEvent>
#include <QStatusBar>
#include <QLabel>
#include "filemanager.h"
#include <QFileDialog>
#include "chartmanager.h"
#include "formulaprocessor.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void addRow();
    void addColumn();
    void removeRow();
    void removeColumn();
    void showContextMenu(const QPoint &pos);
    void calculateSum();
    void calculateAverage();
    void calculateMin();
    void calculateMax();
    void updateSelectionInfo();
    void saveToFile();
    void loadFromFile();
    void showLineChart();
    void showBarChart();
    void showPieChart();
    void onCellChanged(int row, int column);

private:
    QTableWidget *table;
    QPushButton *btnAddRow;
    QPushButton *btnAddCol;
    QPushButton *btnRemoveRow;
    QPushButton *btnRemoveCol;
    MathProcessor mathProcessor;
    QLabel *statusInfo;
    FileManager fileManager;
    ChartManager chartManager;
    FormulaProcessor formulaProcessor;

    void setupUI();
    void setupConnections();
    void setupTable();
    void askInitialSize();
    void setupMathButtons();
};

#endif // MAINWINDOW_H
