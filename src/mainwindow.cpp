#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "taskdialog.h"
#include <QDir>
#include <algorithm>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->sortComboBox->blockSignals(true);
    ui->sortComboBox->addItems({"No Sort", "Priority", "Due Date", "Completion"});
    ui->sortComboBox->blockSignals(false);

    loadTasks();
    updateCategories();
    updateTaskList();
}

MainWindow::~MainWindow()
{
    saveTasks();
    delete ui;
}

void MainWindow::on_addTaskButton_clicked()
{
    TaskDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        m_tasks.append(dlg.task());
        updateCategories();
        updateTaskList();
        saveTasks();
    }
}

void MainWindow::on_editTaskButton_clicked()
{
    QListWidgetItem *item = ui->taskListWidget->currentItem();
    if (!item)
        return;

    int taskIndex = item->data(Qt::UserRole).toInt();

    TaskDialog dlg(this);
    dlg.setTask(m_tasks.at(taskIndex));

    if (dlg.exec() == QDialog::Accepted) {
        m_tasks[taskIndex] = dlg.task();
        updateCategories();
        updateTaskList();
        saveTasks();
    }
}

void MainWindow::on_deleteTaskButton_clicked()
{
    QListWidgetItem *item = ui->taskListWidget->currentItem();
    if (!item)
        return;

    int taskIndex = item->data(Qt::UserRole).toInt();
    m_tasks.removeAt(taskIndex);
    updateCategories();
    updateTaskList();
    saveTasks();
}

void MainWindow::on_taskListWidget_itemChanged(QListWidgetItem *item)
{
    int taskIndex = item->data(Qt::UserRole).toInt();
    if (taskIndex < 0 || taskIndex >= m_tasks.size())
        return;

    m_tasks[taskIndex].setCompleted(item->checkState() == Qt::Checked);
    saveTasks();
}

void MainWindow::on_searchLineEdit_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    updateTaskList();
}

void MainWindow::on_categoryFilterComboBox_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    updateTaskList();
}

void MainWindow::on_sortComboBox_currentIndexChanged(int index)
{
    Q_UNUSED(index);
    updateTaskList();
}

void MainWindow::on_actionImport_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Import Tasks"), "", tr("JSON Files (*.json);;All Files (*)"));
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Import Error"), tr("Could not open file for reading."));
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isArray()) {
        QMessageBox::warning(this, tr("Import Error"), tr("Invalid JSON format."));
        return;
    }

    QJsonArray array = doc.array();
    m_tasks.clear();
    for (int i = 0; i < array.size(); ++i) {
        QJsonObject obj = array[i].toObject();
        Task task;
        task.setTitle(obj["title"].toString());
        task.setDescription(obj["description"].toString());
        task.setCompleted(obj["completed"].toBool());
        task.setPriority(static_cast<Task::Priority>(obj["priority"].toInt()));
        if (obj.contains("dueDate") && !obj["dueDate"].toString().isEmpty()) {
            task.setDueDate(QDateTime::fromString(obj["dueDate"].toString(), Qt::ISODate));
        } else {
            task.setDueDate(QDateTime());
        }
        task.setCategory(obj["category"].toString());
        m_tasks.append(task);
    }
    updateCategories();
    updateTaskList();
    saveTasks();
}

void MainWindow::on_actionExport_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Export Tasks"), "tasks.json", tr("JSON Files (*.json)"));
    if (fileName.isEmpty())
        return;

    // Enforce .json extension
    if (!fileName.endsWith(".json", Qt::CaseInsensitive)) {
        fileName += ".json";
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, tr("Export Error"), tr("Could not open file for writing."));
        return;
    }

    QJsonArray array;
    for (const auto &task : m_tasks) {
        QJsonObject obj;
        obj["title"] = task.title();
        obj["description"] = task.description();
        obj["completed"] = task.isCompleted();
        obj["priority"] = static_cast<int>(task.priority());
        if (task.dueDate().isValid()) {
            obj["dueDate"] = task.dueDate().toString(Qt::ISODate);
        } else {
            obj["dueDate"] = "";
        }
        obj["category"] = task.category();
        array.append(obj);
    }

    QJsonDocument doc(array);
    file.write(doc.toJson());
}

void MainWindow::updateTaskList()
{
    ui->taskListWidget->blockSignals(true);
    ui->taskListWidget->clear();

    struct IndexedTask {
        Task task;
        int originalIndex;
    };

    QList<IndexedTask> filteredTasks;
    for (int i = 0; i < m_tasks.size(); ++i) {
        const auto &task = m_tasks.at(i);
        bool searchMatch = ui->searchLineEdit->text().isEmpty() || task.title().contains(ui->searchLineEdit->text(), Qt::CaseInsensitive);
        bool categoryMatch = ui->categoryFilterComboBox->currentIndex() <= 0 || task.category() == ui->categoryFilterComboBox->currentText();

        if (searchMatch && categoryMatch) {
            filteredTasks.append({task, i});
        }
    }

    // Sort the filtered list
    int sortType = ui->sortComboBox->currentIndex();
    if (sortType == 1) { // Priority
        std::sort(filteredTasks.begin(), filteredTasks.end(), [](const IndexedTask &a, const IndexedTask &b) {
            return a.task.priority() < b.task.priority();
        });
    } else if (sortType == 2) { // Due Date
        std::sort(filteredTasks.begin(), filteredTasks.end(), [](const IndexedTask &a, const IndexedTask &b) {
            if (!a.task.dueDate().isValid()) return false;
            if (!b.task.dueDate().isValid()) return true;
            return a.task.dueDate() < b.task.dueDate();
        });
    } else if (sortType == 3) { // Completion
        std::sort(filteredTasks.begin(), filteredTasks.end(), [](const IndexedTask &a, const IndexedTask &b) {
            return a.task.isCompleted() < b.task.isCompleted();
        });
    }

    for (const auto &itask : filteredTasks) {
        QString displayText = itask.task.title();
        if (itask.task.dueDate().isValid()) {
            displayText += " (Due: " + itask.task.dueDate().toString("yyyy-MM-dd HH:mm") + ")";
        }
        QListWidgetItem *item = new QListWidgetItem(displayText, ui->taskListWidget);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(itask.task.isCompleted() ? Qt::Checked : Qt::Unchecked);
        item->setData(Qt::UserRole, itask.originalIndex);
    }
    ui->taskListWidget->blockSignals(false);
}

void MainWindow::updateCategories()
{
    ui->categoryFilterComboBox->blockSignals(true);
    QString currentCategory = ui->categoryFilterComboBox->currentText();
    QStringList categories;
    categories.append("All");

    for (const auto &task : m_tasks) {
        if (!task.category().isEmpty() && !categories.contains(task.category())) {
            categories.append(task.category());
        }
    }

    ui->categoryFilterComboBox->clear();
    ui->categoryFilterComboBox->addItems(categories);
    int index = categories.indexOf(currentCategory);
    if (index >= 0) {
        ui->categoryFilterComboBox->setCurrentIndex(index);
    }
    ui->categoryFilterComboBox->blockSignals(false);
}

void MainWindow::loadTasks()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/tasks.json";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isArray()) return;

    QJsonArray array = doc.array();

    for (int i = 0; i < array.size(); ++i) {
        QJsonObject obj = array[i].toObject();
        Task task;
        task.setTitle(obj["title"].toString());
        task.setDescription(obj["description"].toString());
        task.setCompleted(obj["completed"].toBool());
        task.setPriority(static_cast<Task::Priority>(obj["priority"].toInt()));
        if (obj.contains("dueDate") && !obj["dueDate"].toString().isEmpty()) {
            task.setDueDate(QDateTime::fromString(obj["dueDate"].toString(), Qt::ISODate));
        } else {
            task.setDueDate(QDateTime());
        }
        task.setCategory(obj["category"].toString());
        m_tasks.append(task);
    }
}

void MainWindow::saveTasks()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QFile file(path + "/tasks.json");
    if (!file.open(QIODevice::WriteOnly)) {
        return;
    }

    QJsonArray array;
    for (const auto &task : m_tasks) {
        QJsonObject obj;
        obj["title"] = task.title();
        obj["description"] = task.description();
        obj["completed"] = task.isCompleted();
        obj["priority"] = static_cast<int>(task.priority());
        if (task.dueDate().isValid()) {
            obj["dueDate"] = task.dueDate().toString(Qt::ISODate);
        } else {
            obj["dueDate"] = "";
        }
        obj["category"] = task.category();
        array.append(obj);
    }

    QJsonDocument doc(array);
    file.write(doc.toJson());
}
