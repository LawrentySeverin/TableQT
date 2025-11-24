#include "mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    askInitialSize();  // Спрашиваем размер при запуске
    setupConnections();
    setupMathButtons();

    connect(table, &QTableWidget::cellChanged, this, &MainWindow::onCellChanged);
}

void MainWindow::setupMathButtons()
{
    // Создаем панель для математических кнопок
    QWidget *mathWidget = new QWidget(this);
    QHBoxLayout *mathLayout = new QHBoxLayout(mathWidget);

    QWidget *fileWidget = new QWidget(this);
    QHBoxLayout *fileLayout = new QHBoxLayout(fileWidget);

    QWidget *chartWidget = new QWidget(this);
    QHBoxLayout *chartLayout = new QHBoxLayout(chartWidget);

    // Создаем кнопки для математических операций
    QPushButton *btnSum = new QPushButton("Σ Сумма", this);
    QPushButton *btnAvg = new QPushButton("x̄ Среднее", this);
    QPushButton *btnMin = new QPushButton("↓ Мин", this);
    QPushButton *btnMax = new QPushButton("↑ Макс", this);

    QPushButton *btnSave = new QPushButton("💾 Сохранить", this);
    QPushButton *btnLoad = new QPushButton("📂 Загрузить", this);

    QPushButton *btnLineChart = new QPushButton("📈 Линейный", this);
    QPushButton *btnBarChart = new QPushButton("📊 Столбчатая", this);
    QPushButton *btnPieChart = new QPushButton("🥧 Круговая", this);

    // Добавляем кнопки в layout
    mathLayout->addWidget(btnSum);
    mathLayout->addWidget(btnAvg);
    mathLayout->addWidget(btnMin);
    mathLayout->addWidget(btnMax);

    fileLayout->addWidget(btnSave);
    fileLayout->addWidget(btnLoad);

    chartLayout->addWidget(btnLineChart);
    chartLayout->addWidget(btnBarChart);
    chartLayout->addWidget(btnPieChart);

    // Добавляем математическую панель в главный layout
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(centralWidget()->layout());
    if (mainLayout) {
        mainLayout->insertWidget(1, mathWidget); // Вставляем после кнопок управления
        mainLayout->insertWidget(2, fileWidget);
        mainLayout->insertWidget(3, chartWidget);         // После математических кнопок
    }






    // Подключаем кнопки к слотам
    connect(btnSum, &QPushButton::clicked, this, &MainWindow::calculateSum);
    connect(btnAvg, &QPushButton::clicked, this, &MainWindow::calculateAverage);
    connect(btnMin, &QPushButton::clicked, this, &MainWindow::calculateMin);
    connect(btnMax, &QPushButton::clicked, this, &MainWindow::calculateMax);

    connect(btnSave, &QPushButton::clicked, this, &MainWindow::saveToFile);
    connect(btnLoad, &QPushButton::clicked, this, &MainWindow::loadFromFile);

    connect(btnLineChart, &QPushButton::clicked, this, &MainWindow::showLineChart);
    connect(btnBarChart, &QPushButton::clicked, this, &MainWindow::showBarChart);
    connect(btnPieChart, &QPushButton::clicked, this, &MainWindow::showPieChart);


    // Создаем статус бар для информации
    statusInfo = new QLabel(this);
    statusBar()->addWidget(statusInfo);

    // Обновляем информацию при изменении выделения
    connect(table, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::updateSelectionInfo);
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Создаем виджеты
    table = new QTableWidget(this);
    btnAddRow = new QPushButton("➕ Добавить строку", this);
    btnAddCol = new QPushButton("➕ Добавить столбец", this);
    btnRemoveRow = new QPushButton("➖ Удалить строку", this);
    btnRemoveCol = new QPushButton("➖ Удалить столбец", this);

    // Создаем компоновки
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    // Располагаем кнопки в две строки
    buttonLayout->addWidget(btnAddRow);
    buttonLayout->addWidget(btnRemoveRow);
    buttonLayout->addWidget(btnAddCol);
    buttonLayout->addWidget(btnRemoveCol);

    // Располагаем всё вертикально
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(table);

    // Включаем контекстное меню для таблицы
    table->setContextMenuPolicy(Qt::CustomContextMenu);
}

void MainWindow::askInitialSize()
{
    // Диалог для ввода количества строк
    bool ok;
    int rows = QInputDialog::getInt(this, "Начальный размер таблицы",
                                    "Введите количество строк:",
                                    5, 1, 100, 1, &ok);
    if (!ok) rows = 5;  // Значение по умолчанию

    // Диалог для ввода количества столбцов
    int columns = QInputDialog::getInt(this, "Начальный размер таблицы",
                                       "Введите количество столбцов:",
                                       5, 1, 100, 1, &ok);
    if (!ok) columns = 5;  // Значение по умолчанию

    // Устанавливаем размер таблицы
    table->setRowCount(rows);
    table->setColumnCount(columns);

    // Устанавливаем заголовки столбцов (A, B, C, ...)
    QStringList headers;
    for (int i = 0; i < columns; i++) {
        headers << QString(QChar('A' + i));
    }
    table->setHorizontalHeaderLabels(headers);

    // Настройка внешнего вида
    table->setAlternatingRowColors(true);
    table->setEditTriggers(QAbstractItemView::DoubleClicked |
                           QAbstractItemView::EditKeyPressed);
}

void MainWindow::setupConnections()
{
    // Подключаем кнопки
    connect(btnAddRow, &QPushButton::clicked, this, &MainWindow::addRow);
    connect(btnAddCol, &QPushButton::clicked, this, &MainWindow::addColumn);
    connect(btnRemoveRow, &QPushButton::clicked, this, &MainWindow::removeRow);
    connect(btnRemoveCol, &QPushButton::clicked, this, &MainWindow::removeColumn);

    // Подключаем контекстное меню
    connect(table, &QTableWidget::customContextMenuRequested,
            this, &MainWindow::showContextMenu);
}

// ДОБАВЛЕНИЕ СТРОКИ - теперь БЕЗ автоматического заполнения
void MainWindow::addRow()
{
    int currentRowCount = table->rowCount();
    table->insertRow(currentRowCount);

    // ЯЧЕЙКИ ОСТАЮТСЯ ПУСТЫМИ - пользователь сам заполнит что нужно
}

// ДОБАВЛЕНИЕ СТОЛБЦА - теперь БЕЗ автоматического заполнения
void MainWindow::addColumn()
{
    int currentColCount = table->columnCount();
    table->insertColumn(currentColCount);

    // Обновляем только заголовок
    QString newHeader = QString(QChar('A' + currentColCount));
    table->setHorizontalHeaderItem(currentColCount, new QTableWidgetItem(newHeader));

    // ЯЧЕЙКИ ОСТАЮТСЯ ПУСТЫМИ
}

// УДАЛЕНИЕ СТРОКИ
void MainWindow::removeRow()
{
    int currentRow = table->currentRow();
    if (currentRow >= 0) {
        table->removeRow(currentRow);
    } else {
        QMessageBox::information(this, "Информация",
                                 "Выберите строку для удаления");
    }
}

// УДАЛЕНИЕ СТОЛБЦА
void MainWindow::removeColumn()
{
    int currentCol = table->currentColumn();
    if (currentCol >= 0) {
        table->removeColumn(currentCol);

        // Обновляем заголовки после удаления
        QStringList headers;
        for (int i = 0; i < table->columnCount(); i++) {
            headers << QString(QChar('A' + i));
        }
        table->setHorizontalHeaderLabels(headers);
    } else {
        QMessageBox::information(this, "Информация",
                                 "Выберите столбец для удаления");
    }
}

// КОНТЕКСТНОЕ МЕНЮ (дополнительный способ управления)
void MainWindow::showContextMenu(const QPoint &pos)
{
    QMenu contextMenu(this);

    // Определяем, где был клик
    QTableWidgetItem *item = table->itemAt(pos);
    int row = table->rowAt(pos.y());
    int col = table->columnAt(pos.x());

    // Выбираем строку/столбец по которому кликнули
    if (row >= 0) {
        table->setCurrentCell(row, col);
    }

    // Добавляем действия в меню
    QAction *addRowAction = contextMenu.addAction("Добавить строку");
    QAction *removeRowAction = contextMenu.addAction("Удалить строку");
    QAction *addColAction = contextMenu.addAction("Добавить столбец");
    QAction *removeColAction = contextMenu.addAction("Удалить столбец");

    // Показываем меню и обрабатываем выбор
    QAction *selectedAction = contextMenu.exec(table->viewport()->mapToGlobal(pos));

    if (selectedAction == addRowAction) {
        addRow();
    } else if (selectedAction == removeRowAction) {
        removeRow();
    } else if (selectedAction == addColAction) {
        addColumn();
    } else if (selectedAction == removeColAction) {
        removeColumn();
    }
}
// МАТЕМАТИЧЕСКИЕ ФУНКЦИИ

void MainWindow::calculateSum()
{
    double result = mathProcessor.calculateSum(table);
    QMessageBox::information(this, "Сумма",
                             QString("Сумма выделенных чисел: %1").arg(result));
}

void MainWindow::calculateAverage()
{
    double result = mathProcessor.calculateAverage(table);
    QMessageBox::information(this, "Среднее значение",
                             QString("Среднее значение: %1").arg(result));
}

void MainWindow::calculateMin()
{
    double result = mathProcessor.calculateMin(table);
    QMessageBox::information(this, "Минимальное значение",
                             QString("Минимальное значение: %1").arg(result));
}

void MainWindow::calculateMax()
{
    double result = mathProcessor.calculateMax(table);
    QMessageBox::information(this, "Максимальное значение",
                             QString("Максимальное значение: %1").arg(result));
}

void MainWindow::updateSelectionInfo()
{
    int count = mathProcessor.countNumbers(table);
    statusInfo->setText(QString("Выделено чисел: %1").arg(count));
}
// ИМПОРТ/ЭКСПОРТ ФАЙЛОВ

void MainWindow::saveToFile()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Сохранить таблицу", "", "CSV Files (*.csv)");

    if (!fileName.isEmpty()) {
        if (fileManager.saveToCSV(table, fileName)) {
            statusInfo->setText("Файл сохранен: " + fileName);
        } else {
            statusInfo->setText("Ошибка сохранения файла");
        }
    }
}

void MainWindow::loadFromFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Загрузить таблицу", "", "CSV Files (*.csv)");

    if (!fileName.isEmpty()) {
        if (fileManager.loadFromCSV(table, fileName)) {
            statusInfo->setText("Файл загружен: " + fileName);
        } else {
            statusInfo->setText("Ошибка загрузки файла");
        }
    }
}

void MainWindow::showLineChart()
{
    chartManager.showLineChart(table);
}

void MainWindow::showBarChart()
{
    chartManager.showBarChart(table);
}

void MainWindow::showPieChart()
{
    chartManager.showPieChart(table);
}
// ОБРАБОТКА ФОРМУЛ
void MainWindow::onCellChanged(int row, int column)
{
    QTableWidgetItem *item = table->item(row, column);
    if (item && item->text().startsWith('=')) {
        QString result = formulaProcessor.calculateFormula(item->text(), table);

        // Блокируем сигналы чтобы избежать рекурсии
        table->blockSignals(true);
        item->setText(result);
        table->blockSignals(false);
    }
}
